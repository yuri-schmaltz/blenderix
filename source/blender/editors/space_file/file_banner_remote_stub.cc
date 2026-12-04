#include "file_banner.hh"

namespace blender {

/* Remote asset libraries are not part of the mesh-only runtime. */
BannerType remote_libraries_online_access_required_banner{nullptr, nullptr};

}  // namespace blender
