/* SPDX-FileCopyrightText: 2001-2002 NaN Holding BV. All rights reserved.
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

#pragma once

/** \file
 * \ingroup bke
 * \brief display list (or rather multi purpose list) stuff.
 */

#include "DNA_curve_enums.h"
#include "DNA_listBase.h"

namespace blender {

/** #DispList.type */
enum {
  /** A closed polygon (that can be filled). */
  DL_POLY = 0,
  /** An open polygon. */
  DL_SEGM = 1,
  /** A grid surface that respects #DL_CYCL_U & #DL_CYCL_V. */
  DL_SURF = 2,
  /** Triangles. */
  DL_INDEX3 = 4,
  // DL_VERTCOL = 6, /* UNUSED */
  /** Isolated points. */
  DL_VERTS = 7,
};

/** #DispList.type */
enum {
  /** U/V swapped here compared with #Nurb.flagu, #Nurb.flagv and #CU_NURB_CYCLIC */
  DL_CYCL_U = (1 << 0),
  DL_CYCL_V = (1 << 1),

  DL_FRONT_CURVE = (1 << 2),
  DL_BACK_CURVE = (1 << 3),

  /**
   * Marks geometry whose winding direction was reversed during bevel list generation
   * (to produce correct outward-facing normals on extruded surfaces).
   *
   * Needed to check if the winding has been flipped (CDT filling).
   */
  DL_REVERSED = (1 << 4),
};

/* Used for curves, nurbs, meta-balls. */
struct DispList {
  struct DispList *next, *prev;
  short type, flag;
  int parts, nr;
  short col, rt; /* Currently only used for smooth flag. */
  float *verts, *nors;
  int *index;
  int charidx;
  int totindex; /* indexed array drawing surfaces */
};

DispList *BKE_displist_find(ListBaseT<DispList> *lb, int type);
void BKE_displist_free(ListBaseT<DispList> *lb);

/**
 * \param normal_proj: Optional normal that's used to project the scan-fill verts into 2D coords.
 * Pass this along if known since it saves time calculating the normal.
 * This is also used to initialize #DispList.nors (one normal per display list).
 * \param flip_normal: Flip the normal (same as passing \a normal_proj negated).
 * \param fill_solver: Triangulation solver (#CU_FILL_SOLVER_SWEEP_LINE, etc.).
 * \param fill_rule: Fill rule for CDT solver (#CU_FILL_RULE_EVEN_ODD, etc.).
 */
void BKE_displist_fill(const ListBaseT<DispList> *dispbase,
                       ListBaseT<DispList> *to,
                       const float normal_proj[3],
                       bool flip_normal,
                       CurveFillSolverType fill_solver,
                       CurveFillRuleType fill_rule);

void BKE_displist_minmax(const ListBaseT<DispList> *dispbase, float min[3], float max[3]);

}  // namespace blender
