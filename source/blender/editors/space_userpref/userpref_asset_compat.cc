#include "ED_asset_library_ui.hh"

namespace blender {

void draw_active_library_settings(const bContext * /*C*/,
                                  ui::Layout & /*layout*/,
                                  const AnyAssetLibraryDefinition & /*library*/)
{
}

AssetLibraryListItemCommon::AssetLibraryListItemCommon(
    const AnyAssetLibraryDefinition &library, const int index_in_list)
    : library(library), index_in_list(index_in_list)
{
}

bool AssetLibraryListItemCommon::supports_renaming() const
{
  return false;
}

bool AssetLibraryListItemCommon::rename(const bContext & /*C*/, StringRefNull /*new_name*/)
{
  return false;
}

}  // namespace blender
