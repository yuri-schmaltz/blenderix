/* SPDX-FileCopyrightText: 2001-2002 NaN Holding BV. All rights reserved.
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup bke
 */

#include <cstring>
#include <numeric>

#include "MEM_guardedalloc.h"

#include "BLI_array.hh"
#include "BLI_delaunay_2d.hh"
#include "BLI_index_range.hh"
#include "BLI_listbase.hh"
#include "BLI_map.hh"
#include "BLI_math_vector.hh"
#include "BLI_math_vector_c.hh"
#include "BLI_memarena.hh"
#include "BLI_scanfill.hh"
#include "BLI_span.hh"
#include "BLI_task.hh"
#include "BLI_utildefines.hh"
#include "BLI_vector.hh"

#include "BKE_displist.h"

namespace blender {

static void displist_elem_free(DispList *dl)
{
  if (dl) {
    if (dl->verts) {
      MEM_delete(dl->verts);
    }
    if (dl->nors) {
      MEM_delete(dl->nors);
    }
    if (dl->index) {
      MEM_delete(dl->index);
    }
    MEM_delete(dl);
  }
}

void BKE_displist_free(ListBaseT<DispList> *lb)
{
  while (DispList *dl = static_cast<DispList *>(BLI_pophead(lb))) {
    displist_elem_free(dl);
  }
}

DispList *BKE_displist_find(ListBaseT<DispList> *lb, int type)
{
  for (DispList &dl : *lb) {
    if (dl.type == type) {
      return &dl;
    }
  }

  return nullptr;
}

/**
 * Helper structure to track polygon ranges in the combined vertex array.
 */
struct PolyRange {
  /** Start index in combined vertex array. */
  int start;
  /** Number of vertices. */
  int count;
  /** Source #DispList. */
  const DispList *dl;
};

/**
 * Compute Z coordinate for an intersection vertex by interpolating along
 * the original edge it lies on.
 */
static float isect_vert_calc_z(int vert_index,
                               int edge_index,
                               const meshintersect::CDT_result<double> &result,
                               Span<PolyRange> poly_ranges,
                               Span<double2> input_verts_2d)
{
  /* -1 if this intersection vertex only appears on Delaunay edges
   * (edges created by triangulation) rather than edges deriving from
   * input polygon edges. Fall back to Z=0. */
  if (edge_index == -1) [[unlikely]] {
    return 0.0f;
  }

  const double2 &vert_co = result.vert[vert_index];

  /* Find a face edge in the original edge info. */
  for (const uint32_t orig_id : result.edge_orig[edge_index]) {
    if (orig_id < result.face_edge_offset) {
      /* Standalone edge - skip. */
      continue;
    }
    /* Decode face index and edge position. */
    const int face_index = (orig_id / result.face_edge_offset) - 1;
    const int edge_in_face = orig_id % result.face_edge_offset;

    if (face_index == -1 || face_index >= int(poly_ranges.size())) [[unlikely]] {
      continue;
    }

    const PolyRange &poly = poly_ranges[face_index];
    if (edge_in_face >= poly.count) [[unlikely]] {
      continue;
    }

    /* Get the two endpoints of the original edge. */
    const int v0_local = edge_in_face;
    const int v1_local = (edge_in_face + 1) % poly.count;

    const int v0_global = poly.start + v0_local;
    const int v1_global = poly.start + v1_local;

    const double2 &p0 = input_verts_2d[v0_global];
    const double2 &p1 = input_verts_2d[v1_global];

    /* Project the intersection vertex onto this edge to find parameter t. */
    const double2 edge_vec = p1 - p0;
    const double edge_len_sq = math::length_squared(edge_vec);

    double t;
    if (edge_len_sq < 1e-16) [[unlikely]] {
      t = 0.5;
    }
    else {
      const double2 to_point = vert_co - p0;
      t = math::dot(to_point, edge_vec) / edge_len_sq;
      t = math::clamp(t, 0.0, 1.0);
    }

    /* Get the Z coordinates of the original edge endpoints. */
    const float z0 = poly.dl->verts[(3 * v0_local) + 2];
    const float z1 = poly.dl->verts[(3 * v1_local) + 2];

    /* Interpolate Z. */
    return z0 + (float(t) * (z1 - z0));
  }

  /* Fallback: return 0 if no edge found. */
  return 0.0f;
}

/**
 * Scan-fill based triangulation (original algorithm).
 */
static void displist_fill_scanfill(const ListBaseT<DispList> *dispbase,
                                   ListBaseT<DispList> *to,
                                   const float normal_proj[3],
                                   const bool flip_normal)
{
  if (dispbase == nullptr) {
    return;
  }
  if (BLI_listbase_is_empty(dispbase)) {
    return;
  }

  const int scanfill_flag = BLI_SCANFILL_CALC_REMOVE_DOUBLES | BLI_SCANFILL_CALC_POLYS |
                            BLI_SCANFILL_CALC_HOLES;

  MemArena *sf_arena = BLI_memarena_new(BLI_SCANFILL_ARENA_SIZE, __func__);

  short colnr = 0;
  int charidx = 0;
  bool should_continue = true;
  while (should_continue) {
    should_continue = false;
    bool nextcol = false;

    ScanFillContext sf_ctx;
    BLI_scanfill_begin_arena(&sf_ctx, sf_arena);

    int totvert = 0;
    short dl_flag_accum = 0;
    short dl_rt_accum = 0;
    for (const DispList &dl : *dispbase) {
      if (dl.type == DL_POLY) {
        if (charidx < dl.charidx) {
          should_continue = true;
        }
        else if (charidx == dl.charidx) { /* character with needed index */
          if (colnr == dl.col) {

            sf_ctx.poly_nr++;

            /* Make verts and edges. */
            ScanFillVert *sf_vert = nullptr;
            ScanFillVert *sf_vert_last = nullptr;
            ScanFillVert *sf_vert_new = nullptr;
            for (int i = 0; i < dl.nr; i++) {
              sf_vert_last = sf_vert;
              sf_vert = BLI_scanfill_vert_add(&sf_ctx, &dl.verts[3 * i]);
              totvert++;
              if (sf_vert_last == nullptr) {
                sf_vert_new = sf_vert;
              }
              else {
                BLI_scanfill_edge_add(&sf_ctx, sf_vert_last, sf_vert);
              }
            }

            if (sf_vert != nullptr && sf_vert_new != nullptr) {
              BLI_scanfill_edge_add(&sf_ctx, sf_vert, sf_vert_new);
            }

            dl_flag_accum |= dl.flag;
            dl_rt_accum |= dl.rt;
          }
          else if (colnr < dl.col) {
            /* got poly with next material at current char */
            should_continue = true;
            nextcol = true;
          }
        }
      }
    }

    const int triangles_len = BLI_scanfill_calc_ex(&sf_ctx, scanfill_flag, normal_proj);
    if (totvert != 0 && triangles_len != 0) {
      DispList *dlnew = MEM_new_zeroed<DispList>(__func__);
      dlnew->type = DL_INDEX3;
      dlnew->flag = (dl_flag_accum & (DL_BACK_CURVE | DL_FRONT_CURVE));
      dlnew->rt = (dl_rt_accum & CU_SMOOTH);
      dlnew->col = colnr;
      dlnew->nr = totvert;
      dlnew->parts = triangles_len;

      dlnew->index = MEM_new_array_uninitialized<int>(3 * size_t(triangles_len), __func__);
      dlnew->verts = MEM_new_array_uninitialized<float>(3 * size_t(totvert), __func__);

      /* vert data */

      for (const auto [i, sf_vert] : sf_ctx.fillvertbase.enumerate()) {
        copy_v3_v3(&dlnew->verts[3 * i], sf_vert.co);
        sf_vert.tmp.i = i; /* Index number. */
      }

      /* index data */
      int *index = dlnew->index;
      for (const ScanFillFace &sf_tri : sf_ctx.fillfacebase) {
        index[0] = sf_tri.v1->tmp.i;
        index[1] = flip_normal ? sf_tri.v3->tmp.i : sf_tri.v2->tmp.i;
        index[2] = flip_normal ? sf_tri.v2->tmp.i : sf_tri.v3->tmp.i;
        index += 3;
      }

      BLI_addhead(to, dlnew);
    }
    BLI_scanfill_end_arena(&sf_ctx, sf_arena);

    if (nextcol) {
      /* stay at current char but fill polys with next material */
      colnr++;
    }
    else {
      /* switch to next char and start filling from first material */
      charidx++;
      colnr = 0;
    }
  }

  BLI_memarena_free(sf_arena);
  /* do not free polys, needed for wireframe display */
}

/** Group of polygons to be filled together by CDT. */
struct CDTFillGroup {
  Vector<PolyRange> poly_ranges;
  int total_verts = 0;
  short dl_flag_accum = 0;
  short dl_rt_accum = 0;
  short colnr = 0;
};

/**
 * Process a single CDT fill group.
 * \return The resulting DispList, or nullptr if no triangles were generated.
 */
static DispList *displist_fill_cdt_process_group(const CDTFillGroup &group,
                                                 const bool flip_normal,
                                                 const CDT_output_type cdt_output_type)
{
  /* Build CDT input, tracking if all Z coordinates are uniform.
   * Also build vert_to_poly map for O(1) polygon lookup. */
  Array<double2, 64> verts_2d(group.total_verts);
  Array<int, 64> vert_to_poly(group.total_verts);

  const float first_z = group.poly_ranges[0].dl->verts[2];
  bool uniform_z = true;

  Array<int, 8> face_offset_data(group.poly_ranges.size() + 1);
  for (const int64_t p : group.poly_ranges.index_range()) {
    face_offset_data[p] = group.poly_ranges[p].count;
  }
  const OffsetIndices<int> face_offsets = offset_indices::accumulate_counts_to_offsets(
      face_offset_data);
  BLI_assert(face_offsets.total_size() == group.total_verts);

  Array<int, 64> face_vert_indices_data(face_offsets.total_size());
  for (const int64_t p : group.poly_ranges.index_range()) {
    const PolyRange &poly = group.poly_ranges[p];

    /* Build face indices: sequential vertex indices for this polygon. Hole contours have
     * reversed winding (done during bevel list generation for correct surface normals).
     *
     * Fill indices in reverse order to restore consistent winding
     * so the CDT winding number calculation produces correct results.
     * Needed for correct non-zero filling but harmless for odd/even, see: #155733. */
    MutableSpan<int> indices = face_vert_indices_data.as_mutable_span().slice(face_offsets[p]);
    if (poly.dl->flag & DL_REVERSED) {
      std::iota(indices.rbegin(), indices.rend(), poly.start);
    }
    else {
      std::iota(indices.begin(), indices.end(), poly.start);
    }

    /* Build vertex data. */
    for (int i = 0; i < poly.count; i++) {
      const float *v = &poly.dl->verts[3 * i];
      const int vert_index = poly.start + i;
      verts_2d[vert_index] = double2(v[0], v[1]);
      vert_to_poly[vert_index] = int(p);
      if (uniform_z && v[2] != first_z) {
        uniform_z = false;
      }
    }
  }

  meshintersect::CDT_input<double> input;
  input.vert = verts_2d;
  input.face_offsets = face_offsets;
  input.face_vert_indices = face_vert_indices_data;
  input.epsilon = 1e-8;
  input.needed_ids = CDT_ORIG_VERTS | CDT_ORIG_EDGES;

  meshintersect::CDT_result<double> result = meshintersect::delaunay_2d_calc(input,
                                                                             cdt_output_type);

  if (result.face.is_empty()) [[unlikely]] {
    return nullptr;
  }

  /* Build output DispList. */
  const int out_verts = int(result.vert.size());
  const int out_tris = int(result.face.size());

  DispList *dlnew = MEM_new_zeroed<DispList>(__func__);
  dlnew->type = DL_INDEX3;
  dlnew->flag = (group.dl_flag_accum & (DL_BACK_CURVE | DL_FRONT_CURVE));
  dlnew->rt = (group.dl_rt_accum & CU_SMOOTH);
  dlnew->col = group.colnr;
  dlnew->nr = out_verts;
  dlnew->parts = out_tris;
  dlnew->verts = MEM_new_array_uninitialized<float>(3 * size_t(out_verts), __func__);
  dlnew->index = MEM_new_array_uninitialized<int>(3 * size_t(out_tris), __func__);

  /* Build map from intersection vertex to an edge with original edge info.
   * Only needed when Z coordinates vary and interpolation is required. */
  Array<int> isect_vert_to_edge;
  if (!uniform_z) {
    isect_vert_to_edge.reinitialize(out_verts);
    isect_vert_to_edge.fill(-1);
    for (int e = 0; e < int(result.edge.size()); e++) {
      if (result.edge_orig[e].is_empty()) {
        continue;
      }
      const int v0 = result.edge[e][0];
      const int v1 = result.edge[e][1];
      if (result.vert_orig[v0].is_empty()) {
        isect_vert_to_edge[v0] = e;
      }
      if (result.vert_orig[v1].is_empty()) {
        isect_vert_to_edge[v1] = e;
      }
    }
  }

  /* Map output vertices to 3D. */
  for (int i = 0; i < out_verts; i++) {
    float *out = &dlnew->verts[3 * i];
    if (!result.vert_orig[i].is_empty()) {
      /* Original vertex - copy from input using direct lookup. */
      const int orig_index = result.vert_orig[i][0];
      const PolyRange &poly = group.poly_ranges[vert_to_poly[orig_index]];
      const int local_index = orig_index - poly.start;
      copy_v3_v3(out, &poly.dl->verts[3 * local_index]);
    }
    else {
      /* Intersection vertex. */
      out[0] = float(result.vert[i].x);
      out[1] = float(result.vert[i].y);
      out[2] = uniform_z ? first_z :
                           isect_vert_calc_z(
                               i, isect_vert_to_edge[i], result, group.poly_ranges, input.vert);
    }
  }

  /* Build triangle indices. */
  int *index = dlnew->index;
  for (const Vector<int> &face : result.face) {
    BLI_assert(face.size() == 3);
    index[0] = face[0];
    index[1] = flip_normal ? face[1] : face[2];
    index[2] = flip_normal ? face[2] : face[1];
    index += 3;
  }

  return dlnew;
}

/**
 * CDT-based triangulation with parallel processing.
 */
static void displist_fill_cdt(const ListBaseT<DispList> *dispbase,
                              ListBaseT<DispList> *to,
                              const bool flip_normal,
                              const CDT_output_type cdt_output_type)
{
  if (dispbase == nullptr || BLI_listbase_is_empty(dispbase)) {
    return;
  }

  /* Collect groups in a single pass over dispbase.
   * Polygons are grouped by (charidx, colnr) key. */
  Map<std::pair<int, short>, CDTFillGroup> group_map;

  for (const DispList &dl : *dispbase) {
    if (dl.type != DL_POLY) {
      continue;
    }
    const std::pair<int, short> key(dl.charidx, dl.col);
    CDTFillGroup &group = group_map.lookup_or_add_default(key);
    if (group.poly_ranges.is_empty()) {
      /* First polygon for this key - set colnr. */
      group.colnr = dl.col;
    }
    group.poly_ranges.append({group.total_verts, dl.nr, &dl});
    group.total_verts += dl.nr;
    group.dl_flag_accum |= dl.flag;
    group.dl_rt_accum |= dl.rt;
  }

  /* Move groups from map to vector for processing. */
  Vector<CDTFillGroup> groups;
  groups.reserve(group_map.size());
  for (CDTFillGroup &group : group_map.values()) {
    groups.append_unchecked(std::move(group));
  }

  if (groups.is_empty()) [[unlikely]] {
    return;
  }

  /* Process groups in parallel. */
  Array<DispList *, 32> results(groups.size(), nullptr);

  threading::parallel_for(groups.index_range(), 1, [&](const IndexRange range) {
    for (const int i : range) {
      results[i] = displist_fill_cdt_process_group(groups[i], flip_normal, cdt_output_type);
    }
  });

  /* Add results to output list (serial). */
  for (DispList *dl : results) {
    if (dl != nullptr) {
      BLI_addhead(to, dl);
    }
  }
}

void BKE_displist_fill(const ListBaseT<DispList> *dispbase,
                       ListBaseT<DispList> *to,
                       const float normal_proj[3],
                       const bool flip_normal,
                       const CurveFillSolverType fill_solver,
                       const CurveFillRuleType fill_rule)
{
  switch (fill_solver) {
    case CU_FILL_SOLVER_CDT: {
      CDT_output_type output_type = CDT_INSIDE_WITH_HOLES;
      switch (fill_rule) {
        case CU_FILL_RULE_NONZERO: {
          output_type = CDT_INSIDE_WITH_HOLES_NONZERO;
          break;
        }
        case CU_FILL_RULE_EVEN_ODD: {
          /* Default, already set. */
          break;
        }
      }
      displist_fill_cdt(dispbase, to, flip_normal, output_type);
      return;
    }
    case CU_FILL_SOLVER_SWEEP_LINE: {
      /* Use the fallback, below. */
      break;
    }
  }
  /* Fallback for SWEEP_LINE and any unknown values. */
  displist_fill_scanfill(dispbase, to, normal_proj, flip_normal);
}

void BKE_displist_minmax(const ListBaseT<DispList> *dispbase, float min[3], float max[3])
{
  bool empty = true;

  for (const DispList &dl : *dispbase) {
    const int tot = dl.type == DL_INDEX3 ? dl.nr : dl.nr * dl.parts;
    for (const int i : IndexRange(tot)) {
      minmax_v3v3_v3(min, max, &dl.verts[i * 3]);
    }
    if (tot != 0) {
      empty = false;
    }
  }

  if (empty) {
    zero_v3(min);
    zero_v3(max);
  }
}

}  // namespace blender
