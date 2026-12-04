#include "../file_intern.hh"

namespace blender::ed::asset_browser {

AssetCatalogFilterSettings *file_create_asset_catalog_filter_settings()
{
  return nullptr;
}

bool file_set_asset_catalog_filter_settings(AssetCatalogFilterSettings * /*filter_settings*/,
                                            eFileSel_Params_AssetCatalogVisibility /*visibility*/,
                                            const bUUID & /*catalog_id*/)
{
  return false;
}

void file_delete_asset_catalog_filter_settings(AssetCatalogFilterSettings ** /*filter_settings*/) {}

void file_ensure_updated_catalog_filter_data(AssetCatalogFilterSettings * /*filter_settings*/,
                                             const asset_system::AssetLibrary * /*asset_library*/)
{
}

bool file_is_asset_visible_in_catalog_filter_settings(
    const AssetCatalogFilterSettings * /*filter_settings*/, const AssetMetaData * /*asset_data*/)
{
  return true;
}

}  // namespace blender::ed::asset_browser
