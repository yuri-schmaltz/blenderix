#include "BLI_rect.hh"
#include "DNA_node_types.h"
#include "NOD_socket.hh"
#include "NOD_shader.h"
#include "NOD_common.hh"
#include "NOD_geometry.hh"
#include "NOD_texture.h"
#include "NOD_shader_raycast.hh"
#include "NOD_geo_viewer.hh"
#include "NOD_geo_simulation.hh"
#include "NOD_geo_repeat.hh"
#include "NOD_geo_rasterize_points.hh"
#include "NOD_geo_menu_switch.hh"
#include "NOD_geo_field_to_list.hh"
#include "NOD_geo_field_to_grid.hh"
#include "NOD_geo_closure_to_list.hh"
#include "NOD_geo_capture_attribute.hh"
#include "NOD_geo_bake.hh"
#include "NOD_node_declaration.hh"
#include "NOD_socket_items_name_util.hh"
#include "ED_node.hh"
#include "NOD_geo_bundle.hh"
#include "ED_render.hh"
#include "ED_curve.hh"
#include "ED_paint.hh"
#include "ED_keyframes_draw.hh"
#include "BKE_brush.hh"
#include "BKE_paint.hh"
#include "BKE_animsys.hh"
#include "BKE_node.hh"
#include "BKE_tracking.hh"
#include "ED_keyframing.hh"
#include "ED_asset_library.hh"
#include "ED_geometry.hh"
#include "ED_node_c.hh"
#include "RE_engine.h"
#include "RE_pipeline.h"
#include "ED_uvedit.hh"
#include "UI_interface_c.hh"
#include "AS_remote_library.hh"
#include "AS_asset_library.hh"
#include "interface_intern.hh"
#include "ED_sculpt.hh"
#include "ED_armature.hh"
#include "ED_image.hh"
#include "ED_anim_api.hh"
#include "ED_asset_shelf.hh"
#include "ED_markers.hh"
#include "ED_keyframing.hh"
#include "ED_armature.hh"

namespace blender {
void ED_node_texture_default(const bContext *, Tex *) {}
namespace bke::paint { void invalidate_overlay_tex(Scene &, const Tex *) {} }
namespace bke::paint { void invalidate_overlay_all(Scene &) {} }
namespace ed::greasepencil { void ensure_selection_domain(ToolSettings *, Object *) {} }
void uiTemplateNodeView(ui::Layout *, bContext *, bNodeTree *, bNode *, bNodeSocket *) {}
void uiTemplateImageStereo3d(ui::Layout *, PointerRNA *) {}
void uiTemplateImageViews(ui::Layout *, PointerRNA *) {}
void uiTemplateImageSettings(ui::Layout *, bContext *, PointerRNA *, bool, const char *) {}
void uiTemplateImageLayers(ui::Layout *, bContext *, Image *, ImageUser *) {}
void uiTemplateImage(ui::Layout *, bContext *, PointerRNA *, StringRefNull, PointerRNA *, bool, bool) {}
namespace ed::asset::shelf {
void type_register(std::unique_ptr<AssetShelfType>) {}
void type_unregister(const AssetShelfType &) {}
AssetShelfType *type_find_from_idname(StringRef) { return nullptr; }
void type_unlink(const Main &, const AssetShelfType &) {}
}
void uiTemplateNodeLink(ui::Layout *, bContext *, bNodeTree *, bNode *, bNodeSocket *) {}
void ui::template_node_inputs(ui::Layout *, bContext *, PointerRNA *) {}
AssetShelfSettings::~AssetShelfSettings() = default;
AssetShelfSettings::AssetShelfSettings() = default;
namespace asset_system {
AssetLibraryReference essentials_library_reference() { return {}; }
RemoteLibraryDefinitionRef::RemoteLibraryDefinitionRef(const bUserAssetLibrary &)
    : remote_url(""), cache_dirpath(""), auth_token(std::nullopt)
{
}
void remote_library_request_download(const RemoteLibraryDefinitionRef &) {}
void RemoteLibraryLoadingStatus::ping_asset_file_progress(StringRef, int64_t) {}
void RemoteLibraryLoadingStatus::ping_download_queue_done(const bContext &) {}
void RemoteLibraryLoadingStatus::set_finished(StringRef) {}
void RemoteLibraryLoadingStatus::ping_metafiles_in_place(StringRef) {}
void RemoteLibraryLoadingStatus::ping_new_pages(StringRef) {}
void RemoteLibraryLoadingStatus::ping_new_preview(const bContext &, StringRef) {}
void RemoteLibraryLoadingStatus::begin_loading(StringRef, float) {}
void RemoteLibraryLoadingStatus::ping_still_loading(StringRef) {}
void RemoteLibraryLoadingStatus::ping_asset_file_download_succeeded(const bContext &, StringRef, StringRef, StringRef) {}
void RemoteLibraryLoadingStatus::ping_asset_file_download_failed(const bContext &, StringRef, StringRef, StringRef) {}
void RemoteLibraryLoadingStatus::set_failure(StringRef, std::optional<StringRefNull>) {}
}
namespace ed::geometry { void register_node_group_operators(const bContext &) {} }
namespace ed::asset {
int library_reference_to_enum_value(const AssetLibraryReference *) { return 0; }
AssetLibraryReference library_reference_from_enum_value(int) { return {}; }
}
const EnumPropertyItem *BKE_paint_get_tool_enum_from_paintmode(PaintMode) { return nullptr; }
bool ED_paint_brush_type_use_canvas(bContext *, bToolRef *) { return false; }
char **BKE_sound_get_device_names() { return nullptr; }
namespace ed::asset { AssetLibraryReference user_library_to_library_ref(const bUserAssetLibrary &) { return {}; } }
void AS_asset_library_import_method_ensure_valid(Main &) {}
void BKE_sculptsession_update_for_edit(Depsgraph *, Object *, bool) {}
FCurve *verify_driver_fcurve(ID *, const char *, int, eDriverFCurveCreationMode) { return nullptr; }
void ANIM_id_update(Main *, ID *) {}
extern "C" const char *clip_context_dir[] = {nullptr};
extern "C" const char *image_context_dir[] = {nullptr};
extern "C" const char *node_context_dir[] = {nullptr};
extern "C" const char *sequencer_context_dir[] = {nullptr};
extern "C" const char *text_context_dir[] = {nullptr};
EditBone *ED_armature_ebone_get_mirrored(const ListBaseT<EditBone> *, EditBone *) { return nullptr; }
ListBaseT<TimeMarker> *ED_scene_markers_get(const bContext *, Scene *) { return nullptr; }
ID *ED_markers_get_owner_id(const bContext *, Scene *) { return nullptr; }
namespace ed::asset::shelf { int header_region_size() { return 0; } int region_prefsizey() { return 0; } }
std::array<const char *, 4> ED_image_buttons_contexts(const bContext *) { return {nullptr, nullptr, nullptr, nullptr}; }
bool ANIM_animdata_get_context(const bContext *, bAnimContext *) { return false; }
size_t ANIM_animdata_filter(bAnimContext *, ListBaseT<bAnimListElem> *, eAnimFilter_Flags, void *, eAnimCont_Types) { return 0; }
void ANIM_animdata_freelist(ListBaseT<bAnimListElem> *) {}
bAction *ANIM_channel_action_get(const bAnimListElem *) { return nullptr; }
short ANIM_channel_setting_get(bAnimContext *, bAnimListElem *, eAnimChannel_Settings) { return 0; }
bool ANIM_nla_context_track_ptr(const bContext *, PointerRNA *) { return false; }
bool ANIM_nla_context_strip_ptr(const bContext *, PointerRNA *) { return false; }
void ED_drivers_editor_init(bContext *, ScrArea *) {}
void ED_space_image_sync(Main *, Image *, bool) {}
UnitMapping ANIM_unit_mapping_get(Scene *, ID *, FCurve *, short) { return {}; }
void ANIM_frame_channel_y_extents(bContext *, bAnimContext *) {}
bool ED_space_image_show_uvedit(const SpaceImage *, Object *) { return false; }
bool ED_space_image_show_render(const SpaceImage *) { return false; }
bool ED_space_image_show_paint(const SpaceImage *) { return false; }
void ED_space_image_set(Main *, SpaceImage *, Image *, bool) {}
void ED_space_image_get_size(SpaceImage *, int *w, int *h) { *w = *h = 0; }
void ED_space_image_scopes_update(const bContext *, SpaceImage *, ImBuf *, bool) {}
ImBuf *ED_space_image_acquire_buffer(SpaceImage *, void **lock, int, bool) { if (lock) *lock = nullptr; return nullptr; }
int ED_space_image_get_display_channel_mask(ImBuf *) { return 0; }
void ED_space_image_release_buffer(SpaceImage *, ImBuf *, void *) {}
void ED_space_image_paint_update(Main *, wmWindowManager *, Scene *) {}
bool ED_space_image_check_show_maskedit(SpaceImage *, Object *) { return false; }
bool RE_engine_view_pause_get(const RenderEngine *) { return false; }
RenderEngine *RE_view_engine_get(const ViewRender *) { return nullptr; }
void RE_engine_free(RenderEngine *) {}
void RE_engine_view_pause_set(RenderEngine *, bool) {}
void RE_FreePersistentData(const Scene *) {}
void ED_uvedit_get_aspect(Object *, float *x, float *y) { *x = *y = 1.0f; }
void ED_uvedit_select_sync_multi(bContext *) {}
void ED_uvedit_sticky_selectmode_update(bContext *) {}
void ED_uvedit_selectmode_clean_multi(bContext *) {}
void ED_render_view3d_pause_notify(Main *) {}
void ED_space_image_get_zoom(SpaceImage *, const ARegion *, float *x, float *y)
{
  *x = *y = 1.0f;
}
void ED_node_set_tree_type(SpaceNode *, bke::bNodeTreeType *) {}
void ED_node_tree_start(ARegion *, SpaceNode *, bNodeTree *, ID *, ID *) {}
void ED_node_tree_push(ARegion *, SpaceNode *, bNodeTree *, bNode *) {}
void ED_node_tree_pop(ARegion *, SpaceNode *) {}
bool ED_node_supports_preview(SpaceNode *) { return false; }
bool ED_node_is_geometry(const SpaceNode *) { return false; }
void ED_node_tree_path_get(SpaceNode *, char *value) { value[0] = '\0'; }
int ED_node_tree_path_length(SpaceNode *) { return 0; }
void ED_node_cursor_location_set(SpaceNode *, const float[2]) {}
void ED_node_cursor_location_get(const SpaceNode *, float value[2]) { value[0] = value[1] = 0.0f; }
namespace ed::sculpt_paint::face_set { int find_next_available_id(const Mesh &) { return 1; } }
void ED_mesh_deform_bind_callback(Object *, MeshDeformModifierData *, Mesh *, float *, int, float[4][4]) {}
bool ui::button_anim_decorate_pushed_state(ui::ButtonDecorator *) { return false; }
void ui::button_anim_flag(ui::Button *, const AnimationEvalContext *) {}
void ui::button_anim_copy_driver(bContext *) {}
void ui::button_anim_paste_driver(bContext *) {}
bool ui::button_anim_expression_get(ui::Button *, std::optional<MutableCStr>) { return false; }
bool ui::button_anim_expression_set(ui::Button *, const char *) { return false; }
bool ui::button_anim_expression_create(ui::Button *, const char *) { return false; }
void ui::button_anim_autokey(bContext *, ui::Button *, Scene *, float) {}
void ui::button_anim_decorate_cb(bContext *, void *, void *) {}
void ui::button_anim_decorate_update_from_flag(ui::ButtonDecorator *) {}
AnimationEvalContext BKE_animsys_eval_context_construct(Depsgraph *depsgraph, float eval_time)
{
  return {depsgraph, eval_time};
}
AnimationEvalContext BKE_animsys_eval_context_construct_at(const AnimationEvalContext *, float eval_time)
{
  return {nullptr, eval_time};
}
bool fcurve_is_changed(PointerRNA, PropertyRNA *, FCurve *, const AnimationEvalContext *) { return false; }
void BKE_palette_color_remove(Palette *, PaletteColor *) {}
MovieTrackingMarker *BKE_tracking_marker_ensure(MovieTrackingTrack *, int) { return nullptr; }
ImBuf *BKE_tracking_sample_pattern(int, int, const ImBuf *, const MovieTrackingTrack *, const MovieTrackingMarker *, bool, bool, int, int, float[2])
{
  return nullptr;
}
struct bContext;
}
namespace blender::ui {
struct Eyedropper;
bool eyedropper_color_sample_fl(bContext *, Eyedropper *, const int[2], float r_col[3])
{
  r_col[0] = r_col[1] = r_col[2] = 0.0f;
  return false;
}
}

namespace blender::ed::space_node {
void snode_set_context(const bContext &) {}
void node_socket_draw(bNodeSocket *, const rcti *, const float[4], float) {}
void node_draw_nodesocket(const rctf *, const float[4], const float[4], float, int, float) {}
void std_node_socket_colors_get(int, float r_color[4])
{
  r_color[0] = r_color[1] = r_color[2] = r_color[3] = 0.5f;
}
}

namespace blender::nodes {
bool socket_type_supports_attributes(eNodeSocketDatatype) { return false; }
}

namespace blender {
void BKE_brush_tag_unsaved_changes(Brush *) {}
void BKE_brush_color_set(Paint *, Brush *, const float3 &) {}
namespace bke::paint {
void invalidate_cursor_overlay(Scene &, CurveMapping *) {}
}
void draw_keyframe_shape(float, float, float, bool, eBezTriple_KeyframeType, eKeyframeShapeDrawOpts, float, const KeyframeShaderBindings *, short, short) {}
bool ED_preview_use_image_size(const PreviewImage *, eIconSizes) { return false; }
bool ED_preview_id_render_is_supported(const ID *, const char **hint)
{
  if (hint) *hint = "Preview rendering removed";
  return false;
}
void ED_imapaint_bucket_fill(bContext *, const float[3], wmOperator *, const int[2]) {}
void ED_preview_icon_render(const bContext *, Scene *, PreviewImage *, ID *, eIconSizes) {}
void ED_preview_icon_job(const bContext *, PreviewImage *, ID *, eIconSizes, bool) {}
void ED_curve_editnurb_load(Main *, Object *) {}
void ED_curve_editnurb_make(Object *) {}
void ED_node_type_draw_color(const char *, float *r_color) { if (r_color) { r_color[0] = 0.5f; r_color[1] = 0.5f; r_color[2] = 0.5f; } }
int node_group_ui_class(const bNode *) { return 0; }
void register_node_type_sh_custom_group(bke::bNodeType *) {}
void register_node_type_geo_custom_group(bke::bNodeType *) {}
void ntreeTexCheckCyclics(bNodeTree *) {}
void ED_init_custom_node_type(bke::bNodeType *) {}
void ED_init_custom_node_socket_type(bke::bNodeSocketType *) {}
namespace nodes {
bool socket_type_supports_default_input_type(const bke::bNodeSocketType &, NodeDefaultInputType) { return false; }
bool node_tree_type_supports_default_input_type(eNodeTree_Type, NodeDefaultInputType) { return false; }
namespace socket_items { std::string variable_name_validate(StringRef name) { return std::string(name); } }
bool socket_type_supports_fields(eNodeSocketDatatype) { return false; }
bool socket_type_supports_grids(eNodeSocketDatatype) { return false; }
StructRNA **RaycastSampleAttributeItemsAccessor::item_srna = nullptr;
int RaycastSampleAttributeItemsAccessor::node_type = 0;
StructRNA **GeoViewerItemsAccessor::item_srna = nullptr;
StructRNA **SimulationItemsAccessor::item_srna = nullptr;
StructRNA **RepeatItemsAccessor::item_srna = nullptr;
StructRNA **RasterizePointsItemsAccessor::item_srna = nullptr;
StructRNA **MenuSwitchItemsAccessor::item_srna = nullptr;
StructRNA **FieldToListItemsAccessor::item_srna = nullptr;
StructRNA **FieldToGridItemsAccessor::item_srna = nullptr;
StructRNA **ClosureToListItemsAccessor::item_srna = nullptr;
StructRNA **CaptureAttributeItemsAccessor::item_srna = nullptr;
StructRNA **BakeItemsAccessor::item_srna = nullptr;
}
namespace ed::space_node { const char *node_socket_get_label(const bNodeSocket *, const char *panel_label) { return panel_label; } }
namespace ed::space_node { const char *node_socket_get_description(const bNodeSocket *) { return ""; } }
 bNode *ntreeShaderOutputNode(bNodeTree *, int) { return nullptr; }
namespace nodes {
std::string CombineBundleItemsAccessor::validate_name(const StringRef name) { return std::string(name); }
}
namespace bke {
bool node_group_poll(const bNodeTree *, const bNodeTree *, const char **hint) { if (hint) *hint = nullptr; return false; }
}
}
