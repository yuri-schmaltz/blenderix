/* Minimal asset accessors retained for the File Browser build. */

#include "AS_asset_catalog.hh"
#include "AS_asset_catalog_path.hh"
#include "AS_asset_library.hh"
#include "AS_asset_representation.hh"
#include "AS_essentials_library.hh"
#include "AS_remote_library.hh"

#include "DNA_ID.h"

#include <cstring>

namespace blender {
namespace asset_system {

StringRefNull AssetRepresentation::get_name() const
{
  if (const auto *external = std::get_if<ExternalAsset>(&asset_)) {
    return external->name;
  }
  const ID *id = std::get<ID *>(asset_);
  return id ? StringRefNull(id->name + 2) : StringRefNull();
}

std::string AssetRepresentation::full_path() const
{
  return {};
}

std::string AssetRepresentation::full_library_path() const
{
  return {};
}

void AssetRepresentation::online_asset_mark_downloaded() {}

RemoteAssetFileStatus AssetRepresentation::remote_file_status() const
{
  return RemoteAssetFileStatus::UNSET;
}

ID_Type AssetRepresentation::get_id_type() const
{
  if (const auto *external = std::get_if<ExternalAsset>(&asset_)) {
    return ID_Type(external->id_type);
  }
  const ID *id = std::get<ID *>(asset_);
  return id ? GS(id->name) : ID_Type(0);
}

std::optional<eAssetImportMethod> AssetRepresentation::get_import_method() const
{
  return std::nullopt;
}

bool AssetRepresentation::may_override_import_method() const
{
  return false;
}

bool AssetRepresentation::is_local_id() const
{
  return false;
}

bool AssetRepresentation::needs_download() const
{
  return false;
}

PreviewImage *AssetRepresentation::get_preview() const
{
  return nullptr;
}

void AssetRepresentation::ensure_previewable(const bContext & /*C*/, ReportList * /*reports*/)
{
}

AssetMetaData &AssetRepresentation::get_metadata() const
{
  return *std::get<ExternalAsset>(asset_).metadata_;
}

bool AssetRepresentation::is_online_only() const
{
  const auto *external = std::get_if<ExternalAsset>(&asset_);
  return external != nullptr && external->online_info_ != nullptr;
}

StringRefNull AssetLibrary::name() const
{
  return name_;
}

AssetCatalogService &AssetLibrary::catalog_service() const
{
  return *catalog_service_;
}

std::weak_ptr<AssetRepresentation> AssetLibrary::add_external_online_asset(
    StringRef /*relative_asset_path*/,
    StringRef /*name*/,
    int /*id_type*/,
    std::unique_ptr<AssetMetaData> /*metadata*/,
    OnlineAssetInfo /*online_info*/)
{
  return {};
}

std::weak_ptr<AssetRepresentation> AssetLibrary::add_external_on_disk_asset(
    StringRef /*relative_asset_path*/,
    StringRef /*name*/,
    int /*id_type*/,
    std::unique_ptr<AssetMetaData> /*metadata*/)
{
  return {};
}

std::weak_ptr<AssetRepresentation> AssetLibrary::add_local_id_asset(ID & /*id*/)
{
  return {};
}

bool AssetLibrary::remove_asset(AssetRepresentation & /*asset*/)
{
  return false;
}

AssetLibrary &AssetRepresentation::owner_asset_library() const
{
  return owner_asset_library_;
}

const char *AssetCatalogPath::c_str() const
{
  return path_.c_str();
}

AssetCatalog *AssetCatalogService::find_catalog(CatalogID /*catalog_id*/) const
{
  return nullptr;
}

AssetLibraryReference current_file_library_reference()
{
  return {};
}

AssetLibraryReference all_library_reference()
{
  return {};
}

bool contains_assets_from_remote_url(const AssetLibrary & /*library*/, StringRef /*remote_url*/)
{
  return false;
}

StringRefNull essentials_directory_path()
{
  return {};
}

StringRefNull online_essentials_cache_directory_path()
{
  return {};
}

bool skip_experimental_asset_catalog(const UUID & /*catalog_id*/)
{
  return false;
}

}  // namespace asset_system

asset_system::AssetLibrary *AS_asset_library_load(const Main * /*bmain*/,
                                                  const AssetLibraryReference & /*library_reference*/)
{
  return nullptr;
}

void AS_asset_full_path_explode_from_weak_ref(const AssetWeakReference * /*asset_reference*/,
                                              char r_path_buffer[1282],
                                              char **r_dir,
                                              char **r_group,
                                              char **r_name)
{
  if (r_path_buffer) {
    r_path_buffer[0] = '\0';
  }
  if (r_dir) *r_dir = nullptr;
  if (r_group) *r_group = nullptr;
  if (r_name) *r_name = nullptr;
}

}  // namespace blender
