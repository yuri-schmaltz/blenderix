#include "ED_asset_menu_utils.hh"
#include "ED_asset.hh"
#include "ED_node_c.hh"
#include "ED_screen.hh"
#include "ED_asset_mark_clear.hh"

namespace blender::ed::asset {

void operator_asset_reference_props_set(const asset_system::AssetRepresentation & /*asset*/,
                                        PointerRNA & /*ptr*/)
{
}

bool operator_asset_reference_props_is_set(PointerRNA & /*ptr*/)
{
  return false;
}

BIFIconID asset_preview_or_icon(const asset_system::AssetRepresentation & /*asset*/)
{
  return 0;
}

}  // namespace blender::ed::asset

namespace blender {

void ED_node_set_active(Main * /*bmain*/,
                        SpaceNode * /*snode*/,
                        bNodeTree * /*ntree*/,
                        bNode * /*node*/,
                        bool *r_active_texture_changed)
{
  if (r_active_texture_changed) {
    *r_active_texture_changed = false;
  }
}

bUserMenuItem_Op *ED_screen_user_menu_item_find_operator(ListBaseT<bUserMenuItem> * /*lb*/,
                                                         const wmOperatorType * /*ot*/,
                                                         IDProperty * /*prop*/,
                                                         const char * /*op_prop_enum*/,
                                                         wm::OpCallContext /*opcontext*/)
{
  return nullptr;
}

bUserMenuItem_Menu *ED_screen_user_menu_item_find_menu(ListBaseT<bUserMenuItem> * /*lb*/,
                                                       const MenuType * /*mt*/)
{
  return nullptr;
}

bUserMenuItem_Prop *ED_screen_user_menu_item_find_prop(ListBaseT<bUserMenuItem> * /*lb*/,
                                                       const char * /*context_data_path*/,
                                                       const char * /*prop_id*/,
                                                       int /*prop_index*/)
{
  return nullptr;
}

void ED_screen_user_menu_item_remove(ListBaseT<bUserMenuItem> * /*lb*/,
                                     bUserMenuItem * /*umi*/)
{
}

bUserMenu **ED_screen_user_menus_find(const bContext * /*C*/, uint *r_len)
{
  if (r_len) *r_len = 0;
  return nullptr;
}

bUserMenu *ED_screen_user_menu_ensure(bContext * /*C*/) { return nullptr; }

void ED_screen_user_menu_item_add_operator(ListBaseT<bUserMenuItem> * /*lb*/,
                                           const char * /*ui_name*/,
                                           const wmOperatorType * /*ot*/,
                                           const IDProperty * /*prop*/,
                                           const char * /*op_prop_enum*/,
                                           wm::OpCallContext /*opcontext*/)
{
}

void ED_screen_user_menu_item_add_menu(ListBaseT<bUserMenuItem> * /*lb*/,
                                       const char * /*ui_name*/,
                                       const MenuType * /*mt*/)
{
}

void ED_screen_user_menu_item_add_prop(ListBaseT<bUserMenuItem> * /*lb*/,
                                       const char * /*ui_name*/,
                                       const char * /*context_data_path*/,
                                       const char * /*prop_id*/,
                                       int /*prop_index*/)
{
}

void ED_screen_user_menu_register() {}

bool ed::asset::can_mark_single_from_context(const bContext * /*C*/)
{
  return false;
}

}  // namespace blender
