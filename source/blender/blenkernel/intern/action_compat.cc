/* Minimal pose lookup retained for mesh modifiers and dependency-graph queries. */

#if defined(__GNUC__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wmissing-declarations"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wunused-function"
#endif

#include "BLI_string.hh"

#include "DNA_action_types.h"
#include "DNA_armature_types.h"
#include "DNA_object_types.h"
#include "DNA_lattice_types.h"
#include "DNA_modifier_types.h"
#include "DNA_gpencil_legacy_types.h"
#include "DNA_grease_pencil_types.h"
#include "DNA_pointcloud_types.h"
#include "BLI_span.hh"

#include "BKE_action.hh"
#include "BKE_armature.hh"
#include "BKE_anim_data.hh"
#include "BKE_animsys.hh"
#include "ANIM_bone_collections.hh"
#include "ANIM_armature.hh"
#include "ANIM_action.hh"
#include "ANIM_action_legacy.hh"
#include "ANIM_keyingsets.hh"
#include "ANIM_keyframing.hh"
#include "ANIM_fcurve.hh"
#include "ANIM_animdata.hh"
#include "ANIM_pose.hh"
#include "ANIM_nla.hh"
#include "ANIM_rna.hh"
#include "BKE_collision.h"
#include "BKE_effect.h"
#include "BKE_fcurve.hh"
#include "BKE_linestyle.h"
#include "BKE_light_linking.h"
#include "BKE_lattice.hh"
#include "BKE_fcurve_driver.h"
#include "BKE_nla.hh"
#include "RNA_enum_types.hh"
#include "BKE_curve.hh"
#include "BKE_curve_to_mesh.hh"
#include "BKE_paint.hh"
#include "intern/pbvh_intern.hh"
#include "BKE_brush.hh"
#include "BKE_pointcache.h"
#include "BKE_pointcloud.hh"
#include "BKE_bake_items_serialize.hh"
#include "BKE_particle.h"
#include "BKE_softbody.h"
#include "BKE_anim_path.h"
#include "BKE_mball.hh"
#include "BKE_curves.h"
#include "BKE_lightprobe.h"
#include "BKE_light.h"
#include "BKE_grease_pencil.hh"
#include "BKE_grease_pencil_vertex_groups.hh"
#include "BKE_world.h"
#include "BKE_tracking.hh"
#include "NOD_defaults.hh"
#include "NOD_geometry_nodes_bundle.hh"
#include "NOD_socket.hh"
#include "NOD_socket_declarations.hh"
#include "NOD_register.hh"
#include "NOD_socket_usage_inference.hh"
#include "NOD_geometry_nodes_lazy_function.hh"
#include "NOD_node_declaration.hh"
#include "NOD_geometry_nodes_gizmos.hh"
#include "NOD_dependencies.hh"
#include "NOD_geometry_nodes_srna.hh"
#include "NOD_sync_sockets.hh"
#include "NOD_eval_log.hh"
#include "NOD_shader_nodes_inline.hh"
#include "RE_pipeline.h"

namespace blender {
void update_autoflags_fcurve(FCurve *, bContext *, ReportList *, PointerRNA *);
void ED_keyframes_add(FCurve *, int);
}
#include "BKE_geometry_compare.hh"
#include "MOD_nodes.hh"
#include "BKE_particle.h"
#include "BKE_sound.hh"
#include "BKE_volume.hh"
#include "BKE_vfont.hh"
#include "BKE_texture.h"
#include "RE_texture.h"

#include "RE_pipeline.h"
#include "RE_engine.h"
#include "AS_asset_library.hh"
#include "AS_asset_representation.hh"
#include "AS_essentials_library.hh"
#include "../../editors/asset/ED_asset_import.hh"
#include "BIK_api.h"

namespace blender {
struct bContext;
namespace ed::asset {
ID *asset_local_id_ensure_imported(Main &, const asset_system::AssetRepresentation &, int, std::optional<eAssetImportMethod>, std::optional<ImportInstantiateContext>, ReportList *) { return nullptr; }
void generate_preview(const bContext *, ID *);
bool copy_to_id(const AssetMetaData *, ID *);
const EnumPropertyItem *library_reference_to_rna_enum_itemf(bool, bool, bool, bool);
bool mark_id(ID *);
bool clear_id(ID *);
bool catalogs_get_save_catalogs_when_file_is_saved();
void catalogs_set_save_catalogs_when_file_is_saved(bool);
namespace shelf { void region_blend_write(BlendWriter *, ARegion *); }
}
void ED_render_view_layer_changed(Main *, bScreen *) {}
ListBaseT<TimeMarker> *ED_scene_markers_get_from_area(const Main &, Scene *, ViewLayer *, const ScrArea *) { return nullptr; }
bool nodes::inline_shader_node_tree(const bNodeTree &, bNodeTree &, nodes::InlineShaderNodeTreeParams &) { return false; }
bool nodes::default_input_type_is_field(NodeDefaultInputType) { return false; }
void ntreeGPUMaterialNodes(bNodeTree *, GPUMaterial *) {}
ListBaseT<KeyingSet> builtin_keyingsets{};
int ANIM_scene_get_keyingset_index(Scene *, KeyingSet *) { return 0; }
void BKE_free_time_marker(TimeMarker &, bool) {}
void BKE_free_time_markers(ListBaseT<TimeMarker> &, bool) {}
const EnumPropertyItem rna_enum_keyframe_paste_offset_items[] = {{0, nullptr, 0, nullptr, nullptr}};
const EnumPropertyItem rna_enum_keyframe_paste_offset_value_items[] = {{0, nullptr, 0, nullptr, nullptr}};
const EnumPropertyItem rna_enum_keyframe_paste_merge_items[] = {{0, nullptr, 0, nullptr, nullptr}};
float driver_get_variable_value(const AnimationEvalContext *, ChannelDriver *, DriverVar *) { return 0.0f; }
eDriverVariablePropertyResult driver_get_variable_property(const AnimationEvalContext *, ChannelDriver *, DriverVar *, DriverTarget *, PointerRNA *, PropertyRNA **, int *)
{
  return DRIVER_VAR_PROPERTY_INVALID;
}
void BKE_sound_play_scene(Scene *) {}
void BKE_nurbList_free(ListBaseT<Nurb> *) {}
void BKE_vfont_data_free(VFont *) {}
void BKE_vfont_packfile_ensure(Main *, VFont *, ReportList *) {}
void BKE_sound_packfile_ensure(Main *, bSound *, ReportList *) {}
void BKE_ptcache_id_from_particles(PTCacheID *, Object *, ParticleSystem *) {}
int BKE_ptcache_path(PTCacheID *, char *) { return 0; }
void BKE_particlesystem_id_loop(ParticleSystem *, ParticleSystemIDFunc, void *) {}
void psys_free_path_cache(ParticleSystem *, PTCacheEdit *) {}
void psys_free(Object *, ParticleSystem *) {}
void psys_copy_particles(ParticleSystem *, ParticleSystem *) {}
ModifierData *object_copy_particle_system(Main *, const Scene *, Object *, const ParticleSystem *) { return nullptr; }
SoftBody *sbCopy(SoftBody *, int) { return nullptr; }
PointCache *BKE_ptcache_copy_list(ListBaseT<PointCache> *, const ListBaseT<PointCache> *, int) { return nullptr; }
bool BKE_where_on_path(const Object *, float, float[4], float[3], float[4], float *, float *) { return false; }
ListBaseT<Nurb> *BKE_curve_nurbs_get(Curve *) { return nullptr; }
std::optional<Bounds<float3>> BKE_curve_minmax(const Curve *, bool) { return std::nullopt; }
std::optional<Bounds<float3>> BKE_lattice_minmax(const Lattice *) { return std::nullopt; }
std::optional<Bounds<float3>> BKE_armature_min_max(const Object *) { return std::nullopt; }
std::optional<Bounds<float3>> BKE_volume_min_max(const Volume *) { return std::nullopt; }
std::optional<Bounds<float3>> GreasePencil::bounds_min_max_eval(bool) const { return std::nullopt; }
const bke::greasepencil::LayerGroup *bke::greasepencil::TreeNode::parent_group() const { return nullptr; }
float4x4 bke::greasepencil::Layer::to_world_space(const Object &) const { return {}; }
void BKE_curve_texspace_ensure(Curve *) {}
bool BKE_animdata_id_is_animated(const ID *) { return false; }
Curve *BKE_curve_new_from_object(Object *, Depsgraph *, bool) { return nullptr; }
std::optional<Bounds<float3>> bke::CurvesGeometry::bounds_min_max(bool) const { return std::nullopt; }
Span<float3> bke::CurvesGeometry::positions() const { return {}; }
MutableSpan<float3> bke::CurvesGeometry::positions_for_write() { return {}; }
void bke::CurvesGeometry::fill_curve_types(const index_mask::IndexMask &, CurveType) {}
void bke::CurvesGeometry::remove_curves(const index_mask::IndexMask &, const bke::AttributeFilter &) {}
void bke::CurvesGeometry::tag_topology_changed() {}
std::optional<Bounds<float3>> PointCloud::bounds_min_max(bool) const { return std::nullopt; }
Span<float3> bke::CurvesGeometry::evaluated_positions() const { return {}; }
Span<float3> PointCloud::positions() const { return {}; }
void BKE_curve_bevelList_free(ListBaseT<BevList> *) {}
float BKE_nurb_calc_length(const Nurb *, int) { return 0.0f; }
void BKE_nurb_free(Nurb *) {}
void BKE_nurb_knot_calc_u(Nurb *) {}
void BKE_nurb_knot_calc_v(Nurb *) {}
void BKE_nurb_bezierPoints_add(Nurb *, int) {}
void BKE_nurb_points_add(Nurb *, int) {}
bool BKE_nurb_valid_message(int, short, short, short, bool, int, MutableCStr) { return false; }
void BKE_nurb_handles_calc(Nurb *) {}
bool BKE_nurb_type_convert(Nurb *, eNurbType, bool, const char **) { return false; }
bool BKE_nurb_order_clamp_u(Nurb *) { return false; }
bool BKE_nurb_order_clamp_v(Nurb *) { return false; }
void BKE_curve_batch_cache_dirty_tag(Curve *, int) {}
bool BKE_curve_material_index_validate(Curve *) { return false; }
void BKE_curve_dimension_update(Curve *) {}
void BKE_curve_texspace_calc(Curve *) {}
void BKE_curve_transform(Curve *, const float[4][4], bool, bool) {}
void BKE_linestyle_modifier_list_color_ramps(FreestyleLineStyle *, ListBaseT<LinkData> *) {}
std::optional<std::string> BKE_linestyle_path_to_color_ramp(FreestyleLineStyle *, const ColorBand *)
{
  return std::nullopt;
}
bool BKE_mball_is_basis_for(const Object *, const Object *) { return false; }
bool BKE_mball_is_basis(const Object *) { return false; }
float BKE_paint_grid_paint_mask(const GridPaintMask *, uint, uint, uint) { return 0.0f; }
bool bke::brush::supports_accumulate(const Brush &) { return false; }
bool bke::brush::supports_topology_rake(const Brush &) { return false; }
bool bke::brush::supports_auto_smooth(const Brush &) { return false; }
bool bke::brush::supports_auto_smooth_pressure(const Brush &) { return false; }
bool bke::brush::supports_tip_roundness(const Brush &) { return false; }
bool bke::brush::supports_hardness(const Brush &) { return false; }
bool bke::brush::supports_hardness_pressure(const Brush &) { return false; }
bool bke::brush::supports_height(const Brush &) { return false; }
bool bke::brush::supports_plane_height(const Brush &) { return false; }
bool bke::brush::supports_plane_depth(const Brush &) { return false; }
bool bke::brush::supports_jitter(const Brush &) { return false; }
bool bke::brush::supports_normal_weight(const Brush &) { return false; }
bool bke::brush::supports_normal_radius(const Brush &) { return false; }
bool bke::brush::supports_dyntopo(const Brush &) { return false; }
bool bke::brush::supports_rake(const Brush &) { return false; }
bool bke::brush::supports_inverted_direction(const Brush &) { return false; }
bool bke::brush::supports_gravity(const Brush &) { return false; }
bool bke::brush::supports_tilt(const Brush &) { return false; }

blender::Span<FCurve *> animrig::fcurves_for_assigned_action(AnimData *) { return {}; }
blender::Span<const FCurve *> animrig::fcurves_for_assigned_action(const AnimData *) { return {}; }
PointCloud *BKE_pointcloud_add(Main *, const char *) { return nullptr; }
void sbFree(Object *) {}
int BKE_nurbList_verts_count_without_handles(const ListBaseT<Nurb> *) { return 0; }
bool BKE_nurbList_index_get_co(ListBaseT<Nurb> *, int, float r_co[3])
{
  zero_v3(r_co);
  return false;
}
std::string AS_asset_library_resolve_path(StringRef) { return {}; }
bool AS_asset_library_has_any_unsaved_catalogs() { return false; }
ID *asset_system::AssetRepresentation::local_id() const { return nullptr; }
bool asset_system::AssetLibrary::is_read_only() const { return true; }
eAssetLibraryType asset_system::AssetLibrary::library_type() const { return ASSET_LIBRARY_LOCAL; }
void asset_system::AssetLibrary::refresh_catalog_simplename(AssetMetaData *) {}
StringRefNull asset_system::online_essentials_url() { return {}; }
void vec_roll_to_mat3(const float[3], float, float r_mat[3][3])
{
  r_mat[0][0] = r_mat[1][1] = r_mat[2][2] = 1.0f;
  r_mat[0][1] = r_mat[0][2] = r_mat[1][0] = r_mat[1][2] = r_mat[2][0] = r_mat[2][1] = 0.0f;
}
void vec_roll_to_mat3_normalized(const float v[3], float roll, float r_mat[3][3])
{
  vec_roll_to_mat3(v, roll, r_mat);
}
void mat3_to_vec_roll(const float mat[3][3], float r_vec[3], float *r_roll)
{
  r_vec[0] = mat[0][1]; r_vec[1] = mat[1][1]; r_vec[2] = mat[2][1]; if (r_roll) *r_roll = 0.0f;
}
void mat3_vec_to_roll(const float[3][3], const float[3], float *r_roll) { if (r_roll) *r_roll = 0.0f; }
BoneCollection *ANIM_armature_bonecoll_new(bArmature *, const char *, int) { return nullptr; }
BoneCollection *ANIM_armature_bonecoll_insert_copy_after(bArmature *, const bArmature *, const BoneCollection *, const BoneCollection *) { return nullptr; }
void ANIM_armature_bonecoll_remove(bArmature *, BoneCollection *) {}
void ANIM_armature_bonecoll_active_index_set(bArmature *, int) {}
void ANIM_armature_bonecoll_active_name_set(bArmature *, const char *) {}
bool ANIM_armature_bonecoll_is_editable(const bArmature *, const BoneCollection *) { return false; }
bool ANIM_armature_bonecoll_move_to_index(bArmature *, int, int) { return false; }
void ANIM_armature_bonecoll_is_visible_set(bArmature *, BoneCollection *, bool) {}
void ANIM_armature_bonecoll_solo_set(bArmature *, BoneCollection *, bool) {}
bool ANIM_armature_bonecoll_is_visible_effectively(const bArmature *, const BoneCollection *) { return false; }
void ANIM_armature_bonecoll_is_expanded_set(BoneCollection *, bool) {}
bool ANIM_armature_bonecoll_assign(BoneCollection *, Bone *) { return false; }
bool ANIM_armature_bonecoll_assign_editbone(BoneCollection *, EditBone *) { return false; }
bool ANIM_armature_bonecoll_unassign(BoneCollection *, Bone *) { return false; }
bool ANIM_armature_bonecoll_unassign_editbone(BoneCollection *, EditBone *) { return false; }
void ANIM_armature_bonecoll_unassign_all(Bone *) {}
void psys_sim_data_init(ParticleSimulationData *) {}
void psys_sim_data_free(ParticleSimulationData *) {}
bool psys_check_enabled(Object *, ParticleSystem *, bool) { return false; }
void psys_find_group_weights(ParticleSettings *) {}
ParticleSystemModifierData *psys_get_modifier(Object *, ParticleSystem *) { return nullptr; }
float psys_get_child_size(ParticleSystem *, ChildParticle *, float, float *) { return 0.0f; }
bool psys_get_particle_state(ParticleSimulationData *, int, ParticleKey *, bool) { return false; }
void psys_get_dupli_texture(ParticleSystem *, ParticleSettings *, ParticleSystemModifierData *, ParticleData *, ChildParticle *, float[2], float[3]) {}
void psys_get_dupli_path_transform(ParticleSimulationData *, ParticleData *, ChildParticle *, ParticleCacheKey *, float[4][4], float *scale) { if (scale) *scale = 1.0f; }
void particle_system_update(Depsgraph *, Scene *, Object *, ParticleSystem *, bool) {}
void BKE_particle_batch_cache_dirty_tag(ParticleSystem *, int) {}
void BKE_curves_batch_cache_dirty_tag(Curves *, int) {}
void BKE_curves_data_update(Depsgraph *, Scene *, Object *) {}
void BKE_pointcloud_batch_cache_dirty_tag(PointCloud *, int) {}
void BKE_pointcloud_data_update(Depsgraph *, Scene *, Object *) {}
void BKE_pointcloud_material_remap(PointCloud *, const unsigned int *, int) {}
std::optional<int> PointCloud::material_index_max() const { return std::nullopt; }
std::optional<int> GreasePencil::material_index_max() const { return std::nullopt; }
std::optional<int> bke::CurvesGeometry::material_index_max() const { return std::nullopt; }
std::optional<int> Curve::material_index_max() const { return std::nullopt; }
bNode *bke::node_get_active_paint_canvas(bNodeTree &) { return nullptr; }
void bke::greasepencil::clear_vertex_groups(GreasePencil &) {}
void bke::greasepencil::validate_drawing_vertex_groups(GreasePencil &) {}
void BKE_volume_batch_cache_dirty_tag(Volume *, int) {}
void BKE_volume_data_update(Depsgraph *, Scene *, Object *) {}
void BKE_grease_pencil_batch_cache_dirty_tag(GreasePencil *, int) {}
void BKE_grease_pencil_vgroup_name_update(Object *, const char *, const char *) {}
bool BKE_paint_brush_set(Paint *, Brush *) { return false; }
std::optional<int> BKE_paint_get_brush_type_from_paintmode(const Brush *, PaintMode) { return std::nullopt; }
bool BKE_paint_can_use_brush(const Paint *, const Brush *) { return false; }
std::optional<AssetWeakReference> BKE_paint_brush_type_default_reference(bke::paint::AssetCategory, std::optional<int>) { return std::nullopt; }
bool BKE_paint_is_grid_face_hidden(blender::bits::BoundedBitSpan, int, int, int) { return false; }
void BKE_sculptsession_update_after_eval(Depsgraph *, Object *) {}
void BKE_texture_get_value(Tex *, const float *, TexResult *, bool) {}
void BKE_texture_get_value_ex(Tex *, const float *, TexResult *, ImagePool *, bool) {}
bool BKE_texture_dependsOnTime(const Tex *) { return false; }
float BKE_anim_path_get_length(const CurveCache *) { return 0.0f; }
void BKE_texture_fetch_images_for_pool(Tex *, ImagePool *) {}
void BKE_bone_parent_transform_invert(BoneParentTransform *) {}
void BKE_bone_parent_transform_apply(const BoneParentTransform *, const float inmat[4][4], float outmat[4][4])
{
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) outmat[i][j] = inmat[i][j];
}
void BKE_bone_parent_transform_calc_from_matrices(int, int, const float[4][4], const float[4][4], const float[4][4], BoneParentTransform *) {}
void BKE_curve_eval_geometry(Depsgraph *, Curve *) {}
void BKE_curve_material_index_clear(Curve *) {}
void BKE_curve_material_index_remove(Curve *, int) {}
bool BKE_curve_material_index_used(const Curve *, int) { return false; }
void BKE_curve_material_remap(Curve *, const unsigned int *, unsigned int) {}
bool BKE_curves_attribute_required(const Curves *, StringRef) { return false; }
Curves *BKE_curves_copy_for_eval(const Curves *) { return nullptr; }
void BKE_curves_material_remap(Curves *, const unsigned int *, int) {}
GreasePencil *BKE_grease_pencil_copy_for_eval(const GreasePencil *) { return nullptr; }
bool BKE_grease_pencil_drawing_attribute_required(const GreasePencilDrawing *, StringRef) { return false; }
void BKE_grease_pencil_eval_geometry(Depsgraph *, GreasePencil *) {}
void BKE_grease_pencil_material_index_remove(GreasePencil *, int) {}
bool BKE_grease_pencil_material_index_used(GreasePencil *, int) { return false; }
void BKE_grease_pencil_material_remap(GreasePencil *, const unsigned int *, int) {}
void BKE_grease_pencil_modifiers_foreach_ID_link(Object *, void (*)(void *, Object *, ID **, LibraryForeachIDCallbackFlag), void *) {}
void BKE_light_eval(Depsgraph *, Light *) {}
Collection *BKE_light_linking_collection_get(const Object *, LightLinkingType) { return nullptr; }
void BKE_light_linking_ensure(Object *) {}
void BKE_light_linking_free_if_empty(Object *) {}
void BKE_object_eval_grease_pencil(Depsgraph *, Scene *, Object *) {}
float BKE_brush_curve_strength_clamped(const Brush *, float, float) { return 0.0f; }
ImBuf *BKE_brush_gen_radial_control_imbuf(Brush *, bool, bool) { return nullptr; }
bool BKE_brush_has_cube_tip(const Brush *, PaintMode) { return false; }
Bone *BKE_armature_find_bone_name(bArmature *, const char *) { return nullptr; }
void BKE_armature_mat_bone_to_pose(bke::PChanBoneConst, const float inmat[4][4], float outmat[4][4])
{
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) outmat[i][j] = inmat[i][j];
}
void BKE_armature_mat_pose_to_bone(bke::PChanBoneConst p, const float inmat[4][4], float outmat[4][4])
{
  BKE_armature_mat_bone_to_pose(p, inmat, outmat);
}
void BKE_pchan_calc_mat(bke::PChanBone) {}
void BKE_pchan_rebuild_bbone_handles(bPose *, bke::PChanBone) {}
void ANIM_deselect_keys_in_animation_editors(bContext *) {}
void BKE_action_flip_with_pose(bAction *, Span<Object *>) {}
template<> const animrig::StripKeyframeData &animrig::Strip::data<animrig::StripKeyframeData>(const animrig::Action &action) const
{
  (void)action;
  return *reinterpret_cast<const animrig::StripKeyframeData *>(static_cast<uintptr_t>(0));
}
template<> animrig::StripKeyframeData &animrig::Strip::data<animrig::StripKeyframeData>(animrig::Action &action)
{
  (void)action;
  return *reinterpret_cast<animrig::StripKeyframeData *>(static_cast<uintptr_t>(0));
}
EditBone *ED_armature_ebone_add(bArmature *, const char *) { return nullptr; }
void ED_armature_ebone_remove(bArmature *, EditBone *) {}
float ED_armature_ebone_roll_to_vector(const EditBone *, const float[3], bool) { return 0.0f; }
void ED_armature_ebone_to_mat4(EditBone *, float r_mat[4][4])
{
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) r_mat[i][j] = (i == j) ? 1.0f : 0.0f;
}
void ED_armature_ebone_from_mat4(EditBone *, const float[4][4]) {}
void ED_armature_ebone_transform_mirror_update(bArmature *, EditBone *, bool) {}
void ED_armature_transform(bArmature *, const float[4][4], bool) {}
int animrig::armature_bonecoll_find_index(const bArmature *, const BoneCollection *) { return -1; }
int animrig::armature_bonecoll_child_number_find(const bArmature *, const BoneCollection *) { return -1; }
int animrig::armature_bonecoll_child_number_set(bArmature *, BoneCollection *, int) { return -1; }
animrig::Channelbag *animrig::StripKeyframeData::channelbag_for_slot(const animrig::Slot &) { return nullptr; }
const animrig::Channelbag *animrig::StripKeyframeData::channelbag_for_slot(const animrig::Slot &) const { return nullptr; }
animrig::Channelbag &animrig::StripKeyframeData::channelbag_for_slot_ensure(const animrig::Slot &) { return *reinterpret_cast<animrig::Channelbag *>(static_cast<uintptr_t>(0)); }
animrig::Channelbag &animrig::StripKeyframeData::channelbag_for_slot_add(const animrig::Slot &) { return *reinterpret_cast<animrig::Channelbag *>(static_cast<uintptr_t>(0)); }
bActionGroup &animrig::Channelbag::channel_group_create(StringRefNull) { static bActionGroup group{}; return group; }
bool animrig::Channelbag::channel_group_remove(bActionGroup &) { return false; }
Span<const bActionGroup *> animrig::Channelbag::channel_groups() const { return {}; }
Span<bActionGroup *> animrig::Channelbag::channel_groups() { return {}; }
void animrig::Channelbag::fcurve_append(FCurve &) {}
FCurve *animrig::Channelbag::fcurve_create_unique(Main *, const animrig::FCurveDescriptor &) { return nullptr; }
FCurve &animrig::Channelbag::fcurve_ensure(Main *, const animrig::FCurveDescriptor &) { return *reinterpret_cast<FCurve *>(static_cast<uintptr_t>(0)); }
FCurve *animrig::Channelbag::fcurve_find(const animrig::FCurveDescriptor &) { return nullptr; }
const FCurve *animrig::Channelbag::fcurve_find(const animrig::FCurveDescriptor &) const { return nullptr; }
bool animrig::Channelbag::fcurve_remove(FCurve &) { return false; }
void animrig::Channelbag::fcurves_clear() {}
bool animrig::StripKeyframeData::channelbag_remove(animrig::Channelbag &) { return false; }
int64_t animrig::StripKeyframeData::find_channelbag_index(const animrig::Channelbag &) const { return -1; }
animrig::SingleKeyingResult animrig::StripKeyframeData::keyframe_insert(Main *, const animrig::Slot &, const animrig::FCurveDescriptor &, float2, const animrig::KeyframeSettings &, eInsertKeyFlags, std::optional<float2>) { return animrig::SingleKeyingResult::UNKNOWN_FAILURE; }
bool animrig::Action::is_empty() const { return true; }
float2 animrig::Action::get_frame_range() const { return float2(0.0f); }
float2 animrig::Action::get_frame_range_of_keys(bool) const { return float2(0.0f); }
ParsedRNAPathRef FCurve::rna_path_parsed() const { return {}; }
FCurve *BKE_fcurve_find_by_rna(PointerRNA *, PropertyRNA *, int, AnimData **, bAction **, bool *, bool *) { return nullptr; }
bool RE_engines_is_registered(const char *) { return false; }
namespace eevee::lut { extern const float blue_noise[64][64][4] = {}; }
void animrig::Action::slot_display_name_define(animrig::Slot &, StringRefNull) {}
void animrig::Action::slot_idtype_define(animrig::Slot &, ID_Type) {}
void animrig::Action::slot_identifier_define(animrig::Slot &, StringRefNull) {}
bool animrig::Action::slot_remove(animrig::Slot &) { return false; }
void animrig::Action::slot_active_set(animrig::slot_handle_t) {}
animrig::Slot *animrig::Action::slot_active_get() { return nullptr; }
animrig::Slot &animrig::Action::slot_add_for_id_type(ID_Type) { return *reinterpret_cast<animrig::Slot *>(static_cast<uintptr_t>(0)); }
animrig::Action *animrig::get_action(ID &) { return nullptr; }
FCurve &animrig::action_fcurve_ensure(Main *, bAction &, ID &, const animrig::FCurveDescriptor &) { return *reinterpret_cast<FCurve *>(static_cast<uintptr_t>(0)); }
void animrig::action_deselect_keys(animrig::Action &) {}
void animrig::Action::slot_identifier_propagate(Main &, const animrig::Slot &) {}
void animrig::Action::slot_display_name_set(Main &, animrig::Slot &, StringRefNull) {}
Span<ID *> animrig::Slot::users(Main &) const { return {}; }
StringRefNull animrig::Slot::identifier_without_prefix() const { return {}; }
std::string animrig::Slot::idtype_string() const { return {}; }
animrig::Strip *animrig::Layer::strip(int64_t) { return nullptr; }
const animrig::Strip *animrig::Layer::strip(int64_t) const { return nullptr; }
animrig::Strip &animrig::Layer::strip_add(animrig::Action &, animrig::Strip::Type) { return *reinterpret_cast<animrig::Strip *>(static_cast<uintptr_t>(0)); }
bool animrig::Layer::strip_remove(animrig::Action &, animrig::Strip &) { return false; }
animrig::Slot &animrig::duplicate_slot(animrig::Action &, const animrig::Slot &) { return *reinterpret_cast<animrig::Slot *>(static_cast<uintptr_t>(0)); }
bool animrig::Action::layer_remove(animrig::Layer &) { return false; }
animrig::Layer &animrig::Action::layer_add(std::optional<StringRefNull>) { return *reinterpret_cast<animrig::Layer *>(static_cast<uintptr_t>(0)); }
int animrig::armature_bonecoll_find_parent_index(const bArmature *, int) { return -1; }
bool animrig::armature_bonecoll_is_descendant_of(const bArmature *, int, int) { return false; }
int animrig::armature_bonecoll_move_to_parent(bArmature *, int, int, int, int) { return -1; }
void BKE_lattice_eval_geometry(Depsgraph *, Lattice *) {}
void BKE_lattice_modifiers_calc(Depsgraph *, Scene *, Object *) {}
Object *BKE_mball_basis_find(const Main &, Scene *, Object *) { return nullptr; }
void BKE_mball_data_update(Depsgraph *, Scene *, Object *) {}
bool BKE_vfont_to_curve_ex(Object *, const Curve &, eEditFontMode, ListBaseT<Nurb> *, const char32_t **, int *, bool *, CharTrans **, float *) { return false; }
Volume *BKE_volume_add(Main *, const char *) { return nullptr; }
void BKE_volume_eval_geometry(Depsgraph *, Volume *) {}
Volume *BKE_volume_copy_for_eval(const Volume *) { return nullptr; }
void BKE_volume_count_memory(const Volume &, memory_counter::MemoryCounter &) {}
const nodes::eval_log::ViewerNodeLog *nodes::eval_log::NodesEvalLog::find_viewer_node_log_for_path(const ViewerPath &) { return nullptr; }
const bke::GeometrySet *nodes::eval_log::ViewerNodeLog::main_geometry() const { return nullptr; }
AnimData *BKE_animdata_ensure_id(ID *) { return nullptr; }
void ed::asset::generate_preview(const bContext *, ID *) {}
bool ed::asset::copy_to_id(const AssetMetaData *, ID *) { return false; }
const EnumPropertyItem *ed::asset::library_reference_to_rna_enum_itemf(
    bool, bool, bool, bool)
{
  return nullptr;
}
bool ed::asset::mark_id(ID *) { return false; }
bool ed::asset::clear_id(ID *) { return false; }
bool ed::asset::catalogs_get_save_catalogs_when_file_is_saved() { return false; }
void ed::asset::catalogs_set_save_catalogs_when_file_is_saved(bool) {}
void ed::asset::shelf::region_blend_write(BlendWriter *, ARegion *) {}
Span<const GreasePencilDrawingBase *> GreasePencil::drawings() const { return {}; }
MutableSpan<GreasePencilDrawingBase *> GreasePencil::drawings() { return {}; }
void PointCloud::tag_positions_changed() {}
void PointCloud::tag_radii_changed() {}
void BKE_grease_pencil_brush_material_set(Brush *, Material *) {}
bool bke::brush::supports_rake_factor(const Brush &) { return false; }
bool bke::brush::supports_persistence(const Brush &) { return false; }
bool bke::brush::supports_pinch_factor(const Brush &) { return false; }
bool bke::brush::supports_plane_offset(const Brush &) { return false; }
bool bke::brush::supports_random_texture_angle(const Brush &) { return false; }
bool bke::brush::supports_sculpt_plane(const Brush &) { return false; }
bool bke::brush::supports_color(const Brush &) { return false; }
bool bke::brush::supports_secondary_cursor_color(const Brush &) { return false; }
bool bke::brush::supports_smooth_stroke(const Brush &) { return false; }
bool bke::brush::supports_space_attenuation(const Brush &) { return false; }
bool bke::brush::supports_strength_pressure(const Brush &) { return false; }
bool bke::brush::supports_size_pressure(const Brush &) { return false; }
bool BKE_fcurve_calc_range(const FCurve *, float *r_min, float *r_max, bool)
{
  if (r_min) *r_min = 0.0f;
  if (r_max) *r_max = 0.0f;
  return false;
}
float evaluate_fcurve(const FCurve *, float) { return 0.0f; }
float evaluate_fcurve_only_curve(const FCurve *, float) { return 0.0f; }
bool BKE_fcurve_is_empty(const FCurve *) { return true; }
void BKE_fcurve_deduplicate_keys(FCurve *) {}
void BKE_fcurve_delete_key(FCurve *, int) {}
void BKE_fcurve_delete_keys_all(FCurve &) {}
void fcurve_samples_to_keyframes(FCurve *, int, int) {}
void ED_keyframes_add(FCurve *, int) {}
void sort_time_fcurve(FCurve &) {}
animrig::SingleKeyingResult animrig::insert_vert_fcurve(
    FCurve *, float2, const animrig::KeyframeSettings &, eInsertKeyFlags)
{
  return animrig::SingleKeyingResult::UNKNOWN_FAILURE;
}
animrig::KeyframeSettings animrig::get_keyframe_settings(bool) { return {}; }
void animrig::bake_fcurve(FCurve *, int2, float, animrig::BakeCurveRemove) {}
int BKE_fcurve_bezt_binarysearch_index(const BezTriple[], float, int, bool *r_replace)
{
  if (r_replace) *r_replace = false;
  return 0;
}
void update_autoflags_fcurve(FCurve *, bContext *, ReportList *, PointerRNA *) {}
DriverVar *driver_add_new_variable(ChannelDriver *) { return nullptr; }
void driver_free_variable_ex(ChannelDriver *, DriverVar *) {}
void FCurve::rna_path_set(StringRef) {}
void driver_change_variable_type(DriverVar *, eDriverVar_Types) {}
bool BKE_driver_has_simple_expression(ChannelDriver *) { return false; }
void BKE_driver_invalidate_expression(ChannelDriver *, bool, bool) {}
void driver_variable_unique_name(DriverVar *) {}
void driver_variable_name_validate(DriverVar *) {}
namespace ed::curves {
void reorder_curves(bke::CurvesGeometry &, Span<int>) {}
void resize_curves(bke::CurvesGeometry &, const index_mask::IndexMask &, Span<int>) {}
void add_curves(bke::CurvesGeometry &, Span<int>) {}
float (*point_normals_array_create(const Curves *))[3] { return nullptr; }
}
FCurve *BKE_animadata_fcurve_find_by_rna_path(AnimData *, const char *, int, bAction **, bool *) { return nullptr; }
AnimData *BKE_animdata_copy_in_lib(Main *, std::optional<Library *>, AnimData *, int) { return nullptr; }
void BKE_animdata_liboverride_post_process(ID *) {}
void BKE_animdata_foreach_id(AnimData *, LibraryForeachIDData *) {}
namespace bke::animdata { void action_slots_user_cache_invalidate(Main &) {} }
Span<const BoneCollection *> bArmature::collections_span() const { return {}; }
Span<BoneCollection *> bArmature::collections_span() { return {}; }
Span<const animrig::Layer *> animrig::Action::layers() const { return {}; }
Span<animrig::Layer *> animrig::Action::layers() { return {}; }
const animrig::Slot *animrig::Action::slot(int64_t) const { return nullptr; }
animrig::Slot *animrig::Action::slot(int64_t) { return nullptr; }
Span<const animrig::Strip *> animrig::Layer::strips() const { return {}; }
Span<animrig::Strip *> animrig::Layer::strips() { return {}; }
Span<const animrig::Channelbag *> animrig::StripKeyframeData::channelbags() const { return {}; }
Span<animrig::Channelbag *> animrig::StripKeyframeData::channelbags() { return {}; }
Span<const FCurve *> animrig::Channelbag::fcurves() const { return {}; }
Span<FCurve *> animrig::Channelbag::fcurves() { return {}; }
bool animrig::generic_assign_action(ID &, bAction *, bAction *&, animrig::slot_handle_t &, char *)
{
  return false;
}
void nodes::update_node_declaration_and_sockets(bNodeTree &, bNode &, Main *) {}
void nodes::build_node_declaration(const bke::bNodeType &, nodes::NodeDeclaration &, const bNodeTree *, const bNode *) {}
bool nodes::gizmos::update_tree_gizmo_propagation(bNodeTree &) { return false; }
bool nodes::gizmos::is_builtin_gizmo_node(const bNode &) { return false; }
nodes::EvalDependencies nodes::gather_eval_dependencies_with_cache(const bNodeTree &) { return {}; }
std::shared_ptr<nodes::GeneratedTreeSrnaData> nodes::create_geometry_nodes_rna_for_modifier(
    const bNodeTree &)
{
  return {};
}
void nodes::node_can_sync_cache_clear(Main &) {}
void register_nodes() {}
void ntreeTexEndExecTree(bNodeTreeExec *) {}
void ntreeShaderEndExecTree(bNodeTreeExec *) {}
Array<nodes::socket_usage_inference::SocketUsage> nodes::socket_usage_inference::infer_all_sockets_usage(
    const bNodeTree &)
{
  return {};
}
const std::shared_ptr<const nodes::GeometryNodesLazyFunctionGraphInfo> &
nodes::ensure_geometry_nodes_lazy_function_graph(const bNodeTree &)
{
  static const std::shared_ptr<const nodes::GeometryNodesLazyFunctionGraphInfo> empty;
  return empty;
}
bool animrig::Channelbag::fcurve_assign_to_channel_group(FCurve &, bActionGroup &) { return false; }
StringRefNull FCurve::rna_path() const { return {}; }
bNodeSocket *node_add_socket_from_template(bNodeTree *, bNode *, bke::bNodeSocketTemplate *, eNodeSocketInOut) { return nullptr; }
void node_verify_sockets(Main *, bNodeTree *, bNode *, bool) {}
bool bke::node_supports_active_flag(const bNode &, int) { return false; }
Render *RE_GetSceneRender(const Scene *) { return nullptr; }
RenderStats *RE_GetStats(Render *) { return nullptr; }
void RE_FreeRenderResult(RenderResult *) {}
RenderResult *RE_AcquireResultRead(Render *) { return nullptr; }
void RE_ReferenceRenderResult(RenderResult *) {}
void RE_ReleaseResult(Render *) {}
void RE_AcquireResultImage(Render *, RenderResult *, int) {}
void RE_ReleaseResultImage(Render *) {}
void RE_SwapResult(Render *, RenderResult **) {}
void RE_ClearResult(Render *) {}
bool RE_HasCombinedLayer(const RenderResult *) { return false; }
bool RE_RenderResult_is_stereo(const RenderResult *) { return false; }
RenderResult *RE_MultilayerConvert(ExrReadHandle *, const char *, bool, int, int) { return nullptr; }
void RE_engine_update_render_passes(
    RenderEngine *,
    Scene *,
    ViewLayer *,
    void (*)(void *, Scene *, ViewLayer *, const char *, int, const char *, eNodeSocketDatatype),
    void *)
{
}
void BIK_clear_data(bPose *) {}
RenderEngine *RE_engine_create(RenderEngineType *) { return nullptr; }
void BKE_brush_scale_unprojected_size(float *, int, int) {}
void BKE_brush_scale_size(int *, float, float) {}
void BKE_brush_color_sync_legacy(Brush *) {}
void BKE_brush_color_sync_legacy(UnifiedPaintSettings *) {}
void BKE_texture_type_set(Tex *, eTex_Type) {}
void BKE_texture_mapping_init(TexMapping *) {}
int multitex_ext(Tex *, const float[3], TexResult *result, short, ImagePool *, bool, bool)
{
  if (result) *result = {};
  return 0;
}
bool BKE_animdata_drivers_remove_for_rna_struct(ID &, StructRNA &, void *) { return false; }
void BKE_sculpt_mask_layers_ensure(Depsgraph *, Main *, Object *, MultiresModifierData *) {}
void BKE_light_linking_copy_receiver_collection(Main *, Object &, const Object &) {}
void BKE_light_linking_copy_blocker_collection(Main *, Object &, const Object &) {}
bool BKE_nla_tweakmode_enter(OwnedAnimData) { return false; }
void BKE_nla_tweakmode_exit(OwnedAnimData) {}
float BKE_nla_tweakedit_remap(AnimData *, float cframe, eNlaTime_ConvertModes) { return cframe; }
void BKE_nlatrack_set_active(ListBaseT<NlaTrack> *, NlaTrack *) {}
NlaTrack *BKE_nlatrack_copy(Main *, NlaTrack *, bool, int) { return nullptr; }
NlaTrack *BKE_nlatrack_find_active(ListBaseT<NlaTrack> *) { return nullptr; }
NlaTrack *BKE_nlatrack_new_after(ListBaseT<NlaTrack> *, NlaTrack *, bool) { return nullptr; }
NlaTrack *BKE_nlatrack_new_tail(ListBaseT<NlaTrack> *, bool) { return nullptr; }
void BKE_nlatrack_remove_and_free(ListBaseT<NlaTrack> *, NlaTrack *, bool) {}
void keyingset_info_register(KeyingSetInfo *) {}
void keyingset_info_unregister(Main *, KeyingSetInfo *) {}
KeyingSetInfo *keyingset_info_find_name(const char[]) { return nullptr; }
void BKE_animdata_fix_paths(ID &, StringRef, StringRef, StringRef, bool, Main &) {}
DriverMap BKE_animdata_build_driver_target_map(Main &) { return {}; }
void BKE_animdata_fix_paths(ID &, StringRef, StringRef, StringRef, bool, const DriverMap &) {}
void BKE_mask_eval_update(Depsgraph *, Mask *) {}
void BKE_mask_eval_animation(Depsgraph *, Mask *) {}
bool BKE_mask_is_animated(Mask &) { return false; }
bke::bake::BlobReadSharing::~BlobReadSharing() = default;
void BKE_world_eval(Depsgraph *, World *) {}
void BKE_sound_runtime_state_get_and_clear(const bSound *, AUD_Sound *r_cache, AUD_Sound *r_playback_handle, Vector<float> **r_waveform)
{
  if (r_cache) {
    *r_cache = nullptr;
  }
  if (r_playback_handle) {
    *r_playback_handle = nullptr;
  }
  if (r_waveform) {
    *r_waveform = nullptr;
  }
}
void BKE_sound_runtime_state_set(const bSound *, AUD_Sound, AUD_Sound, Vector<float> *) {}
void BKE_pose_channel_runtime_reset(bPoseChannel_Runtime *) {}
void BKE_pose_channel_runtime_reset_on_copy(bPoseChannel_Runtime *) {}
void BKE_pose_channel_runtime_free(bPoseChannel_Runtime *) {}
void BKE_pose_pchan_index_rebuild(bPose *) {}
bool bke::nla::foreach_strip_adt(const AnimData &, FunctionRef<bool(NlaStrip *)>) { return false; }
bool BKE_animdata_fix_paths_remove(ID *, const char *) { return false; }
void BKE_fcurve_free(FCurve *) {}
FCurve *BKE_fcurve_copy(const FCurve *) { return nullptr; }
namespace animrig {
namespace nla {
bool assign_action(NlaStrip &, Action &, ID &) { return false; }
void unassign_action(NlaStrip &, ID &) {}
}
KeyingSetInfo *keyingset_info_find_name(const char[]) { return nullptr; }
void keyingset_info_register(KeyingSetInfo *) {}
void keyingset_info_unregister(Main *, KeyingSetInfo *) {}
namespace legacy { Vector<bActionGroup *> channel_groups_for_assigned_slot(AnimData *) { return {}; } }
bool Slot::is_suitable_for(const ID &) const { return false; }
void Slot::users_invalidate(Main &) {}
Span<Slot *> Action::slots() { return {}; }
Span<const Slot *> Action::slots() const { return {}; }
Slot *Action::slot_for_handle(slot_handle_t) { return nullptr; }
const Slot *Action::slot_for_handle(slot_handle_t) const { return nullptr; }
ModifyKeyReturn validate_keyingset(bContext *, Vector<PointerRNA> *, KeyingSet *)
{
  return ModifyKeyReturn::INVALID_CONTEXT;
}
bool assign_tmpaction(bAction *, OwnedAnimData) { return false; }
ActionSlotAssignmentResult generic_assign_action_slot(Slot *, ID &, bAction *&, slot_handle_t &, char *)
{
  return ActionSlotAssignmentResult::MissingAction;
}
ActionSlotAssignmentResult generic_assign_action_slot_handle(slot_handle_t, ID &, bAction *&, slot_handle_t &, char *)
{
  return ActionSlotAssignmentResult::MissingAction;
}
}
void BKE_pose_rebuild(Main *, Object *, bArmature *, bool) {}
int BKE_lattice_index_from_uvw(const Lattice *lt, int u, int v, int w)
{
  return (w * lt->pntsv + v) * lt->pntsu + u;
}

struct bContext;
struct ViewerPath;
namespace ed::viewer_path {
void update_active_geometry_nodes_viewer(const bContext & /*C*/, ViewerPath & /*path*/) {}
}

void ED_render_engine_changed(Main *bmain, bool update_scene_data);

bPoseChannel *BKE_pose_channel_find_name(const bPose *pose, const char *name)
{
  if (pose == nullptr || name == nullptr) {
    return nullptr;
  }
  for (bPoseChannel *pchan = pose->chanbase.first(); pchan;
       pchan = pchan->next)
  {
    if (STREQ(pchan->name, name)) {
      return pchan;
    }
  }
  return nullptr;
}

const Bone *bPoseChannel::bone_get(const bArmature &owner) const
{
  (void)owner;
  return nullptr;
}

const Bone *bPoseChannel::bone_get(const Object &owner) const
{
  (void)owner;
  return nullptr;
}

Bone *bPoseChannel::bone_get(Object &owner)
{
  (void)owner;
  return nullptr;
}

Bone *bPoseChannel::bone_get(bArmature &owner)
{
  (void)owner;
  return nullptr;
}

ListBaseT<CollisionRelation> *BKE_collision_relations_create(Depsgraph * /*depsgraph*/,
                                                             Collection * /*collection*/,
                                                             uint /*modifier_type*/)
{
  return nullptr;
}

void BKE_volume_grids_backup_restore(Volume * /*volume*/,
                                     VolumeGridVector * /*grids*/,
                                     const char * /*filepath*/)
{
}

void ED_render_engine_changed(Main * /*bmain*/, bool /*update_scene_data*/)
{
}

ListBaseT<EffectorRelation> *BKE_effector_relations_create(Depsgraph * /*depsgraph*/,
                                                           const Scene * /*scene*/,
                                                           ViewLayer * /*view_layer*/,
                                                           Collection * /*collection*/)
{
  return nullptr;
}

void BKE_effector_relations_free(ListBaseT<EffectorRelation> * /*relations*/)
{
}

void BKE_collision_relations_free(ListBaseT<CollisionRelation> * /*relations*/)
{
}

FreestyleLineStyle *BKE_linestyle_new(Main * /*bmain*/, const char * /*name*/)
{
  return nullptr;
}

void BKE_fcurve_handles_recalc(FCurve & /*fcu*/)
{
}

void BKE_fmodifier_ensure_flag(ListBaseT<FModifier> * /*modifiers*/)
{
}

void fcurve_store_samples(FCurve * /*fcu*/,
                          void * /*data*/,
                          int /*start*/, int /*end*/,
                          FcuSampleFunc /*sample_cb*/)
{
}

void BKE_fmodifier_name_set(FModifier * /*fcm*/, const char * /*name*/)
{
}

float fcurve_samplingcb_evalcurve(FCurve * /*fcu*/, void * /*data*/, float /*evaltime*/)
{
  return 0.0f;
}

float evaluate_fcurve_unmodified(const FCurve * /*fcu*/, float /*evaltime*/)
{
  return 0.0f;
}

void BKE_sound_load(Main * /*bmain*/, bSound * /*sound*/)
{
}

void BKE_sound_init(Main * /*bmain*/) {}

void BKE_sound_stop_scene(Scene * /*scene*/) {}

void BKE_sound_ensure_playback_audio_animation(Main * /*bmain*/,
                                               Scene * /*scene_orig*/,
                                               Depsgraph * /*depsgraph*/)
{
}

Paint *BKE_paint_get_active_from_paintmode(Scene * /*sce*/, PaintMode /*mode*/)
{
  return nullptr;
}

float3 bke::paint::stroke_get_average(const Paint * /*paint*/, const Object * /*ob*/)
{
  return float3(0.0f);
}

bool BKE_object_sculpt_use_dyntopo(const Object * /*object*/)
{
  return false;
}

bool animrig::is_keying_flag(const Scene * /*scene*/, eKeying_Flag /*flag*/)
{
  return false;
}

KS_Path *BKE_keyingset_add_path(KeyingSet * /*ks*/,
                                ID * /*id*/,
                                const char /*group_name*/[],
                                const char /*rna_path*/[],
                                int /*array_index*/,
                                eKSP_Settings /*flag*/,
                                eKSP_Grouping /*groupmode*/)
{
  return nullptr;
}

KS_Path *BKE_keyingset_find_path(KeyingSet * /*ks*/,
                                 ID * /*id*/,
                                 const char /*group_name*/[],
                                 const char /*rna_path*/[],
                                 int /*array_index*/,
                                 int /*group_mode*/)
{
  return nullptr;
}

KeyingSet *BKE_keyingset_add(ListBaseT<KeyingSet> * /*list*/,
                             const char /*idname*/[],
                             const char /*name*/[],
                             eKS_Settings /*flag*/,
                             eInsertKeyFlags /*keyingflag*/)
{
  return nullptr;
}

void BKE_keyingset_free_path(KeyingSet * /*ks*/, KS_Path * /*ksp*/) {}

void ANIM_armature_bonecoll_active_set(bArmature * /*armature*/, BoneCollection * /*bcoll*/) {}

bool ED_armature_ebone_is_child_recursive(EditBone * /*ebone_parent*/, EditBone * /*ebone_child*/)
{
  return false;
}

bool ED_armature_edit_deselect_all_multi_ex(Span<Base *> /*bases*/)
{
  return false;
}

ParticleSystem *psys_get_current(Object * /*ob*/) { return nullptr; }

void ANIM_armature_bonecoll_name_set(Main & /*bmain*/,
                                     bArmature * /*armature*/,
                                     BoneCollection * /*bcoll*/,
                                     const char * /*new_name*/)
{
}

void ED_armature_bone_rename(Main * /*bmain*/,
                             bArmature * /*arm*/,
                             const char * /*oldnamep*/,
                             const char * /*newnamep*/)
{
}

void animrig::pose_bone_descendent_iterator(Object & /*pose_ob*/,
                                             bPoseChannel & /*pchan*/,
                                             FunctionRef<void(bPoseChannel &)> /*callback*/)
{
}

bool BKE_animdata_set_action(ReportList * /*reports*/, ID * /*id*/, bAction * /*act*/)
{
  return false;
}

void BKE_pose_ensure_bone_indices(const Object & /*pose_object*/) {}

bool ANIM_bonecoll_is_visible_editbone(const bArmature * /*armature*/,
                                       const EditBone * /*ebone*/)
{
  return false;
}

void ED_armature_ebone_select_set(EditBone * /*ebone*/, bool /*select*/) {}

void BKE_fcurves_free(ListBaseT<FCurve> * /*list*/) {}

void BKE_volume_unload(Volume * /*volume*/)
{
}

bool BKE_vfont_is_builtin(const VFont * /*vfont*/)
{
  return false;
}

bool RE_ResultIsMultiView(RenderResult * /*rr*/)
{
  return false;
}

bool RE_HasFloatPixels(const RenderResult * /*result*/)
{
  return false;
}

bool RE_RenderPassIsColor(const RenderPass * /*render_pass*/)
{
  return true;
}

ImBuf *RE_render_result_rect_to_ibuf(RenderResult * /*rr*/,
                                     const ImageFormatData * /*imf*/,
                                     float /*dither*/,
                                     int /*view_id*/)
{
  return nullptr;
}


}  // namespace blender

namespace blender {

void BKE_pose_ikparam_init(bPose * /*pose*/) {}
void BKE_pose_clear_pointers(bPose * /*pose*/) {}
void BKE_pose_ensure(Main * /*bmain*/, Object * /*ob*/, bArmature * /*arm*/, bool /*do_id_user*/) {}
void BKE_pose_where_is(Depsgraph * /*depsgraph*/, Scene * /*scene*/, Object * /*ob*/) {}
void BKE_pose_tag_recalc(Main * /*bmain*/, bPose * /*pose*/) {}
void BKE_pose_free_ex(bPose * /*pose*/, bool /*do_id_user*/) {}
void BKE_pose_channels_hash_ensure(bPose * /*pose*/) {}
void BKE_pose_update_constraint_flags(Object & /*pose_ob*/) {}
void BKE_pose_copy_data_ex(bPose **dst, const bPose * /*src*/, int /*flag*/, bool /*copy_constraints*/)
{
  if (dst) *dst = nullptr;
}
void BKE_pose_check_uids_unique_and_report(const bPose * /*pose*/) {}
void BIK_update_param(bPose * /*pose*/) {}
bool BKE_pose_channel_in_IK_chain(Object * /*ob*/, bPoseChannel * /*pchan*/) { return false; }
void BKE_armature_mat_pose_to_bone_ex(Depsgraph * /*depsgraph*/, Object * /*ob*/, const bPoseChannel * /*pchan*/, const float inmat[4][4], float outmat[4][4])
{
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) outmat[i][j] = inmat[i][j];
}
namespace animrig {
std::string get_pose_bone_rna_path(const bPoseChannel & /*pose_bone*/) { return {}; }
void pose_apply_action(Span<Object *> /*objects*/, Action & /*pose_action*/, const AnimationEvalContext * /*anim_eval_context*/, float /*blend_factor*/) {}
}
float distfactor_to_bone(const float3 & /*position*/, const float3 & /*head*/, const float3 & /*tail*/, float /*radius_head*/, float /*radius_tail*/, float /*falloff_distance*/) { return 0.0f; }
PaletteColor *BKE_palette_color_add(Palette * /*palette*/) { return nullptr; }
void BKE_palette_clear(Palette * /*palette*/) {}
void BKE_palette_color_sync_legacy(PaletteColor * /*color*/) {}
void BKE_ptcache_update_info(PTCacheID * /*pid*/) {}
PTCacheID BKE_ptcache_id_find(Object * /*ob*/, Scene * /*scene*/, PointCache * /*cache*/) { return {}; }
void BKE_ptcache_ids_from_object(ListBaseT<PTCacheID> * /*lb*/, Object * /*ob*/, Scene * /*scene*/, int /*duplis*/) {}
void BKE_ptcache_disk_cache_rename(PTCacheID * /*pid*/, const char * /*name_src*/, const char * /*name_dst*/) {}
void BKE_ptcache_load_external(PTCacheID * /*pid*/) {}
void BKE_ptcache_toggle_disk_cache(PTCacheID * /*pid*/) {}
void BKE_nlastrip_recalculate_bounds(NlaStrip * /*strip*/) {}
void BKE_nlastrip_recalculate_bounds_sync_action(NlaStrip * /*strip*/) {}
void BKE_nlastrip_validate_fcurves(NlaStrip * /*strip*/) {}
void BKE_nla_validate_state(AnimData * /*adt*/) {}
void BKE_nlastrip_validate_name(AnimData * /*adt*/, NlaStrip * /*strip*/) {}
void BKE_nlastrip_remove_and_free(ListBaseT<NlaStrip> * /*strips*/, NlaStrip * /*strip*/, bool /*do_id_user*/) {}
bool BKE_nlastrips_add_strip(ListBaseT<NlaStrip> * /*strips*/, NlaStrip * /*strip*/) { return false; }
void BKE_nlastrip_free(NlaStrip * /*strip*/, bool /*do_id_user*/) {}
NlaStrip *BKE_nla_add_soundstrip(Main * /*bmain*/, Scene * /*scene*/, Speaker * /*speaker*/) { return nullptr; }
float BKE_nlastrip_compute_frame_from_previous_strip(NlaStrip * /*strip*/) { return 0.0f; }
float BKE_nlastrip_compute_frame_to_next_strip(NlaStrip * /*strip*/) { return 0.0f; }
NlaStrip *BKE_nlastrip_new(bAction * /*act*/, ID & /*animated_id*/) { return nullptr; }
float BKE_nla_clip_length_get_nonzero(const NlaStrip * /*strip*/) { return 1.0f; }
void BKE_nlameta_flush_transforms(NlaStrip * /*mstrip*/) {}
void BKE_nlastrip_recalculate_blend(NlaStrip * /*strip*/) {}
void BKE_mball_properties_copy(Main *, MetaBall *) {}
void BKE_mball_transform(MetaBall *, const float[4][4], bool) {}
MetaElem *BKE_mball_element_add(MetaBall *, int) { return nullptr; }
void BKE_curve_type_test(Object * /*ob*/, bool /*dimension_update*/) {}

void BKE_pchan_apply_mat4(bPoseChannel * /*pchan*/, const float /*mat*/[4][4], bool /*use_compat*/) {}
void BKE_pchan_to_mat4(bke::PChanBoneConst /*pchanbone*/, float r_chanmat[4][4])
{
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) r_chanmat[i][j] = (i == j) ? 1.0f : 0.0f;
  }
}

void BKE_pchan_bbone_spline_params_get(bke::PChanBoneConst /*pchanbone*/,
                                       const bArmature & /*armature*/,
                                       bool /*rest*/,
                                       BBoneSplineParameters * /*param*/)
{
}

void BKE_pchan_bbone_handles_compute(const BBoneSplineParameters * /*param*/,
                                     float h1[3],
                                     float *r_roll1,
                                     float h2[3],
                                     float *r_roll2,
                                     bool /*ease*/,
                                     bool /*offsets*/)
{
  for (int i = 0; i < 3; i++) { h1[i] = 0.0f; h2[i] = 0.0f; }
  if (r_roll1) *r_roll1 = 0.0f;
  if (r_roll2) *r_roll2 = 0.0f;
}

void action_group_colors_sync(bActionGroup * /*grp*/) {}

void BKE_pchan_bbone_deform_segment_index(bke::PChanBoneConst /*pchanbone*/,
                                          const float /*co*/[3],
                                          int *r_index,
                                          float *r_blend_next)
{
  if (r_index) {
    *r_index = 0;
  }
  if (r_blend_next) {
    *r_blend_next = 0.0f;
  }
}

void BKE_pchan_bbone_deform_clamp_segment_index(const Bone & /*bone*/,
                                                float /*head_tail*/,
                                                int *r_index,
                                                float *r_blend)
{
  if (r_index) *r_index = 0;
  if (r_blend) *r_blend = 0.0f;
}

}  // namespace blender

namespace blender {
FCurve *BKE_fcurve_find(ListBaseT<FCurve> *, const char[], int)
{
  return nullptr;
}
bool give_active_mtex(ID *, MTex ***, short *) { return false; }
MTex *BKE_texture_mtex_add_id(ID *, int) { return nullptr; }
void BKE_brush_init_gpencil_settings(Brush *) {}
void BKE_lightprobe_type_set(LightProbe *, eLightProbeType) {}
Curves *BKE_curves_add(Main *, const char *) { return nullptr; }
GreasePencil *BKE_grease_pencil_add(Main *, const char *) { return nullptr; }
LightProbe *BKE_lightprobe_add(Main *, const char *) { return nullptr; }
bAction *BKE_action_add(Main *, const char[]) { return nullptr; }
Palette *BKE_palette_add(Main *, const char *) { return nullptr; }
bSound *BKE_sound_new_file(Main *, const char *, short) { return nullptr; }
bArmature *BKE_armature_add(Main *, const char *) { return nullptr; }
Speaker *BKE_speaker_add(Main *, const char *) { return nullptr; }
bSound *BKE_sound_new_file_exists(Main *, const char *, short) { return nullptr; }
World *BKE_world_add(Main *, const char *) { return nullptr; }
namespace nodes { void node_tree_shader_default(const bContext *, Main *, ID *) {} }
VFont *BKE_vfont_load(Main *, const char *) { return nullptr; }
Tex *BKE_texture_add(Main *, const char *) { return nullptr; }
MetaBall *BKE_mball_add(Main *, const char *) { return nullptr; }
VFont *BKE_vfont_load_exists(Main *, const char *) { return nullptr; }
Lattice *BKE_lattice_add(Main *, const char *) { return nullptr; }
Curve *BKE_curve_add(Main *, const char *, ObjectType) { return nullptr; }
Light *BKE_light_add(Main *, const char *) { return nullptr; }
int BKE_linestyle_geometry_modifier_remove(FreestyleLineStyle *, LineStyleModifier *) { return 0; }
int BKE_linestyle_thickness_modifier_remove(FreestyleLineStyle *, LineStyleModifier *) { return 0; }
LineStyleModifier *BKE_linestyle_geometry_modifier_add(FreestyleLineStyle *, const char *, eLineStyleModifier_Type) { return nullptr; }
int BKE_linestyle_alpha_modifier_remove(FreestyleLineStyle *, LineStyleModifier *) { return 0; }
LineStyleModifier *BKE_linestyle_thickness_modifier_add(FreestyleLineStyle *, const char *, eLineStyleModifier_Type) { return nullptr; }
int BKE_linestyle_color_modifier_remove(FreestyleLineStyle *, LineStyleModifier *) { return 0; }
LineStyleModifier *BKE_linestyle_alpha_modifier_add(FreestyleLineStyle *, const char *, eLineStyleModifier_Type) { return nullptr; }
LineStyleModifier *BKE_linestyle_color_modifier_add(FreestyleLineStyle *, const char *, eLineStyleModifier_Type) { return nullptr; }
Tex *give_current_linestyle_texture(FreestyleLineStyle *) { return nullptr; }
void BKE_linestyle_default_shader(const bContext *, FreestyleLineStyle *) {}
float BKE_light_area(const Light &, const float4x4 &) { return 0.0f; }
void outside_lattice(Lattice *) {}
void BKE_lattice_batch_cache_dirty_tag(Lattice *, int) {}
void BKE_lattice_transform(Lattice *, const float[4][4], bool) {}
void BKE_lattice_resize(Lattice *, int, int, int, Object *) {}
void BKE_lattice_params_copy(Lattice *, const Lattice *) {}
void BKE_lattice_index_to_uvw(const Lattice *, int, int *u, int *v, int *w) { if (u) *u = 0; if (v) *v = 0; if (w) *w = 0; }
namespace bke::greasepencil {
Drawing::Drawing() = default;
Drawing::Drawing(const Drawing &) {}
Drawing &Drawing::operator=(const Drawing &) { return *this; }
const bke::CurvesGeometry &Drawing::strokes() const
{
  return *static_cast<const bke::CurvesGeometry *>(nullptr);
}
bke::CurvesGeometry &Drawing::strokes_for_write()
{
  return *static_cast<bke::CurvesGeometry *>(nullptr);
}
void Drawing::tag_topology_changed() {}
void Drawing::tag_positions_changed() {}
Drawing::~Drawing() = default;
const GreasePencilFrame *Layer::frame_at(int) const { return nullptr; }
GreasePencilFrame *Layer::frame_at(int) { return nullptr; }
}
const bke::greasepencil::Drawing *GreasePencil::get_drawing_at(
    const bke::greasepencil::Layer &, int) const
{
  return nullptr;
}
bke::greasepencil::Drawing *GreasePencil::get_drawing_at(
    const bke::greasepencil::Layer &, int)
{
  return nullptr;
}
const bke::greasepencil::Drawing *GreasePencil::get_eval_drawing(
    const bke::greasepencil::Layer &) const
{
  return nullptr;
}
bke::greasepencil::Drawing *GreasePencil::get_eval_drawing(
    const bke::greasepencil::Layer &)
{
  return nullptr;
}
std::optional<int> GreasePencil::get_layer_index(const bke::greasepencil::Layer &) const
{
  return std::nullopt;
}
bke::AttributeAccessor GreasePencil::attributes() const
{
  return *static_cast<bke::AttributeAccessor *>(nullptr);
}
bke::MutableAttributeAccessor GreasePencil::attributes_for_write()
{
  return *static_cast<bke::MutableAttributeAccessor *>(nullptr);
}
 bke::AttributeAccessor bke::CurvesGeometry::attributes() const
{
  return *static_cast<bke::AttributeAccessor *>(nullptr);
}
 bke::MutableAttributeAccessor bke::CurvesGeometry::attributes_for_write()
{
  return *static_cast<bke::MutableAttributeAccessor *>(nullptr);
}
void GreasePencil::rename_node(Main &, bke::greasepencil::TreeNode &, StringRef) {}
void GreasePencil::set_active_node(bke::greasepencil::TreeNode *) {}
void GreasePencil::set_active_layer(bke::greasepencil::Layer *) {}
Span<const bke::greasepencil::Layer *> GreasePencil::layers() const { return {}; }
Span<bke::greasepencil::Layer *> GreasePencil::layers_for_write() { return {}; }
Span<const bke::greasepencil::LayerGroup *> GreasePencil::layer_groups() const { return {}; }
Span<bke::greasepencil::LayerGroup *> GreasePencil::layer_groups_for_write() { return {}; }
void GreasePencil::move_node_up(bke::greasepencil::TreeNode &, int) {}
void GreasePencil::move_node_down(bke::greasepencil::TreeNode &, int) {}
void GreasePencil::move_node_top(bke::greasepencil::TreeNode &) {}
void GreasePencil::move_node_bottom(bke::greasepencil::TreeNode &) {}
void GreasePencil::move_node_into(bke::greasepencil::TreeNode &, bke::greasepencil::LayerGroup &) {}
void GreasePencil::remove_group(bke::greasepencil::LayerGroup &, bool) {}
const bke::greasepencil::TreeNode *GreasePencil::find_node_by_name(StringRef) const { return nullptr; }
bke::greasepencil::TreeNode *GreasePencil::find_node_by_name(StringRef) { return nullptr; }
bke::greasepencil::Layer &GreasePencil::add_layer(StringRef, bool)
{
  return *static_cast<bke::greasepencil::Layer *>(nullptr);
}
bke::greasepencil::Layer &GreasePencil::add_layer(bke::greasepencil::LayerGroup &, StringRef, bool)
{
  return *static_cast<bke::greasepencil::Layer *>(nullptr);
}
void GreasePencil::remove_layer(bke::greasepencil::Layer &) {}
bke::greasepencil::Drawing *GreasePencil::insert_frame(
    bke::greasepencil::Layer &, int, int, eBezTriple_KeyframeType)
{
  return nullptr;
}
bool GreasePencil::insert_duplicate_frame(bke::greasepencil::Layer &, int, int, bool) { return false; }
bool GreasePencil::remove_frames(bke::greasepencil::Layer &, Span<int>) { return false; }
const Map<bke::greasepencil::FramesMapKeyT, GreasePencilFrame> &
bke::greasepencil::Layer::frames() const
{
  return *static_cast<const Map<bke::greasepencil::FramesMapKeyT, GreasePencilFrame> *>(nullptr);
}
bke::greasepencil::LayerMask::~LayerMask() = default;
bke::greasepencil::LayerMask::LayerMask() = default;
bke::greasepencil::LayerMask::LayerMask(StringRef) {}
const bke::greasepencil::LayerGroup &bke::greasepencil::TreeNode::as_group() const
{
  return *static_cast<const bke::greasepencil::LayerGroup *>(nullptr);
}
bke::greasepencil::LayerGroup &bke::greasepencil::TreeNode::as_group()
{
  return *static_cast<bke::greasepencil::LayerGroup *>(nullptr);
}
int64_t bke::greasepencil::LayerGroup::num_direct_nodes() const { return 0; }
float4x4 bke::greasepencil::Layer::parent_inverse() const { return {}; }
float4x4 bke::greasepencil::Layer::local_transform() const { return {}; }
blender::MutableSpan<int8_t> bke::CurvesGeometry::curve_types_for_write() { return {}; }
blender::MutableSpan<MDeformVert> bke::CurvesGeometry::deform_verts_for_write() { return {}; }
void bke::CurvesGeometry::update_curve_types() {}
nodes::BundlePtr nodes::Bundle::create()
{
  return {};
}
nodes::BundlePtr nodes::Bundle::copy() const
{
  return {};
}
void nodes::Bundle::merge(const nodes::Bundle &) {}
bool nodes::Bundle::owns_direct_data() const { return false; }
void nodes::Bundle::ensure_owns_direct_data() {}
void nodes::Bundle::count_memory(memory_counter::MemoryCounter &) const {}
void GreasePencil::autolock_inactive_layers() {}
const bke::greasepencil::Layer *GreasePencil::get_active_layer() const { return nullptr; }
bke::greasepencil::Layer *GreasePencil::get_active_layer() { return nullptr; }
const bke::greasepencil::LayerGroup *GreasePencil::get_active_group() const { return nullptr; }
bke::greasepencil::LayerGroup *GreasePencil::get_active_group() { return nullptr; }
int bke::greasepencil::ensure_vertex_group(StringRef, ListBaseT<bDeformGroup> &)
{
  return -1;
}
std::optional<bke::compare_geometry::GeoMismatch> bke::compare_geometry::compare_grease_pencil(
    const GreasePencil &, const GreasePencil &, float)
{
  return std::nullopt;
}
std::optional<bke::compare_geometry::GeoMismatch> bke::compare_geometry::compare_curves(
    const bke::CurvesGeometry &, const bke::CurvesGeometry &, float)
{
  return std::nullopt;
}
MutableSpan<int> bke::CurvesGeometry::offsets_for_write() { return {}; }
Span<bke::greasepencil::FramesMapKeyT> bke::greasepencil::Layer::sorted_keys() const { return {}; }
 bke::greasepencil::LayerGroup &GreasePencil::add_layer_group(StringRef, bool) { return *static_cast<bke::greasepencil::LayerGroup *>(nullptr); }
 bke::greasepencil::LayerGroup &GreasePencil::add_layer_group(bke::greasepencil::LayerGroup &, StringRef, bool) { return *static_cast<bke::greasepencil::LayerGroup *>(nullptr); }
bke::greasepencil::Drawing &bke::greasepencil::Drawing::operator=(bke::greasepencil::Drawing &&) { return *this; }
StringRefNull bke::greasepencil::Layer::parent_bone_name() const { return {}; }
void bke::greasepencil::LayerGroup::set_expanded(bool) {}
namespace ed::greasepencil {
bool grease_pencil_layer_parent_set(bke::greasepencil::Layer &, Object *, StringRefNull, bool) { return false; }
}
namespace bke::compare_geometry {
std::optional<GeoMismatch> compare_lattices(const Lattice &, const Lattice &, float) { return std::nullopt; }
}
void set_current_linestyle_texture(FreestyleLineStyle *, Tex *) {}
void MOD_nodes_update_interface(Main &, Object *, NodesModifierData *) {}
void NodesModifierUsageInferenceCache::ensure(const Object &, const NodesModifierData &) {}
void nodes_modifier_packed_bake_copy(NodesModifierBake &, const NodesModifierBake &) {}
void nodes_modifier_packed_bake_free(NodesModifierPackedBake *) {}
NodesModifierBake *NodesModifierData::find_bake(int) { return nullptr; }
const NodesModifierBake *NodesModifierData::find_bake(int) const { return nullptr; }
namespace bke::compare_geometry {
const char *mismatch_to_string(const GeoMismatch &) { return ""; }
std::optional<GeoMismatch> compare_meshes(const Mesh &, const Mesh &, float) { return std::nullopt; }
}
Mesh *bke::curve_to_wire_mesh(const bke::CurvesGeometry &, const bke::AttributeFilter &)
{
  return nullptr;
}
VArray<int8_t> bke::CurvesGeometry::curve_types() const { return {}; }
VArray<bool> bke::CurvesGeometry::cyclic() const { return {}; }
VArray<int> bke::CurvesGeometry::resolution() const { return {}; }
VArray<int8_t> bke::CurvesGeometry::normal_mode() const { return {}; }
std::optional<Span<float3>> bke::CurvesGeometry::handle_positions_left() const { return std::nullopt; }
std::optional<Span<float3>> bke::CurvesGeometry::handle_positions_right() const { return std::nullopt; }
OffsetIndices<int> bke::CurvesGeometry::evaluated_points_by_curve() const { return {}; }
Span<float3> bke::CurvesGeometry::evaluated_normals() const { return {}; }
void bke::CurvesGeometry::count_memory(memory_counter::MemoryCounter &) const {}
PointCloud *BKE_pointcloud_copy_for_eval(const PointCloud *) { return nullptr; }
bke::AttributeAccessor PointCloud::attributes() const
{
  return {this, bke::pointcloud_attribute_accessor_functions()};
}
bke::MutableAttributeAccessor PointCloud::attributes_for_write()
{
  return {this, bke::pointcloud_attribute_accessor_functions()};
}
void PointCloud::count_memory(memory_counter::MemoryCounter &) const {}
bool BKE_pointcloud_attribute_required(const PointCloud *, StringRef) { return false; }
MovieTrackingObject *BKE_tracking_object_get_named(MovieTracking *, const char *) { return nullptr; }
MovieTrackingObject *BKE_tracking_object_get_camera(const MovieTracking *) { return nullptr; }
MovieTrackingTrack *BKE_tracking_object_find_track_with_name(MovieTrackingObject *, const char *) { return nullptr; }
void BKE_tracking_marker_get_subframe_position(MovieTrackingTrack *, float, float r_pos[2])
{
  r_pos[0] = r_pos[1] = 0.0f;
}
void BKE_tracking_camera_get_reconstructed_interpolate(MovieTracking *, MovieTrackingObject *, float, float r_mat[4][4])
{
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) r_mat[i][j] = (i == j) ? 1.0f : 0.0f;
}
void BKE_tracking_get_camera_object_matrix(const Object *, float r_mat[4][4])
{
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) r_mat[i][j] = (i == j) ? 1.0f : 0.0f;
}
void BKE_tracking_undistort_v2(MovieTracking *, int, int, const float co[2], float r_co[2])
{
  r_co[0] = co[0]; r_co[1] = co[1];
}
void BKE_driver_target_matrix_to_rot_channels(float[4][4], int, int, int, bool, float r_buf[4])
{
  zero_v4(r_buf);
}
void BKE_pose_free_data(bPose *) {}
bPoseChannel *BKE_pose_channel_ensure(bPose *, const char *) { return nullptr; }
void what_does_obaction(Object *, Object *, bPose *, bAction *, int32_t, const char *, const AnimationEvalContext *) {}
bke::BoneNameSet bke::BKE_pose_channel_find_selected_names(const Object *) { return {}; }
animrig::Slot &animrig::get_best_pose_slot_for_id(const ID &, animrig::Action &)
{
  return *static_cast<animrig::Slot *>(nullptr);
}
std::optional<std::pair<animrig::Action *, animrig::Slot *>> animrig::get_action_slot_pair(ID &)
{
  return std::nullopt;
}
animrig::Channelbag *animrig::channelbag_for_action_slot(animrig::Action &, int)
{
  return nullptr;
}
void bke::BKE_action_find_fcurves_with_bones(bAction *, animrig::slot_handle_t, bke::FoundFCurveCallback) {}
void BKE_sound_destroy_scene(Scene *) {}
namespace ed::space_node {
void tree_update(const bContext *) __attribute__((weak));
void tree_update(const bContext *) {}
}
bNodeSocket &nodes::SocketDeclaration::update_or_build(bNodeTree &, bNode &, bNodeSocket &socket) const
{
  return socket;
}
bNodeSocket &nodes::decl::Menu::build(bNodeTree &, bNode &) const
{
  return *static_cast<bNodeSocket *>(nullptr);
}
bool nodes::decl::Menu::matches(const bNodeSocket &) const { return false; }
bNodeSocket &nodes::decl::Menu::update_or_build(bNodeTree &, bNode &, bNodeSocket &) const
{
  return *static_cast<bNodeSocket *>(nullptr);
}
bool nodes::decl::Menu::can_connect(const bNodeSocket &) const { return false; }
SculptSession::SculptSession() = default;
SculptSession::~SculptSession() = default;
const bke::AttributeAccessorFunctions &bke::pointcloud_attribute_accessor_functions()
{
  static const bke::AttributeAccessorFunctions functions{};
  return functions;
}
const bke::AttributeAccessorFunctions &bke::curves::get_attribute_accessor_functions()
{
  static const bke::AttributeAccessorFunctions functions{};
  return functions;
}
const bke::AttributeAccessorFunctions &bke::greasepencil::get_attribute_accessor_functions()
{
  static const bke::AttributeAccessorFunctions functions{};
  return functions;
}
std::optional<Span<float3>> bke::CurvesEditHints::positions() const { return std::nullopt; }
std::optional<Span<float3>> bke::GreasePencilDrawingEditHints::positions() const { return std::nullopt; }
std::optional<Span<float3>> bke::GreasePencilDrawingEditHints::handle_positions_left() const { return std::nullopt; }
std::optional<Span<float3>> bke::GreasePencilDrawingEditHints::handle_positions_right() const { return std::nullopt; }
void bke::CurvesGeometry::ensure_evaluated_lengths() const {}
GVArray bke::CurvesGeometry::adapt_domain(const GVArray &, bke::AttrDomain, bke::AttrDomain) const
{
  return {};
}
void bke::curves::poly::calculate_tangents(Span<float3>, bool, MutableSpan<float3>) {}
void bke::curves::poly::calculate_normals_minimum(Span<float3>, bool, MutableSpan<float3>) {}
void bke::curves::poly::calculate_normals_z_up(Span<float3>, MutableSpan<float3>) {}
Span<GreasePencilDashModifierSegment> GreasePencilDashModifierData::segments() const { return {}; }
Span<GreasePencilTimeModifierSegment> GreasePencilTimeModifierData::segments() const { return {}; }
}  // namespace blender

#if defined(__GNUC__)
#  pragma GCC diagnostic pop
#endif
