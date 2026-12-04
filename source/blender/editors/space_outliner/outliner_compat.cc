#include "ED_keyframing.hh"

namespace blender {

int ANIM_add_driver(ReportList * /*reports*/,
                    ID * /*id*/,
                    const char /*rna_path*/[],
                    int /*array_index*/,
                    short /*flags*/,
                    eDriver_Types /*driver_type*/)
{
  return 0;
}

bool ANIM_remove_driver(ID * /*id*/, const char /*rna_path*/[], int /*array_index*/)
{
  return false;
}

}  // namespace blender
