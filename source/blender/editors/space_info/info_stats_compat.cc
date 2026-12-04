#include "ED_info.hh"

namespace blender {

const char *ED_info_statusbar_string_ex(Main *, Scene *, ViewLayer *, const char)
{
  return "";
}
const char *ED_info_statusbar_string(Main *, Scene *, ViewLayer *) { return ""; }
const char *ED_info_statistics_string(Main *, Scene *, ViewLayer *) { return ""; }

void ED_view3d_local_stats_free(View3D * /*v3d*/) {}

void ED_info_draw_stats(Main * /*bmain*/,
                        Scene * /*scene*/,
                        ViewLayer * /*view_layer*/,
                        View3D * /*v3d*/,
                        int /*stats_mode*/,
                        int /*stats_text_len*/[2],
                        int /*stats_text_max*/)
{
}

}  // namespace blender
