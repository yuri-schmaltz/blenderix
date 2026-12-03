/* SPDX-FileCopyrightText: 2008 Blender Authors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup editor/io
 */

#include "io_ops.hh" /* own include */

#include "WM_api.hh"

#ifdef WITH_IO_FBX
#  include "io_fbx_ops.hh"
#endif

#include "io_drop_import_file.hh"
#include "io_obj.hh"
#include "io_ply_ops.hh"
#include "io_stl_ops.hh"

namespace blender {

void ED_operatortypes_io()
{
#ifdef WITH_IO_WAVEFRONT_OBJ
  WM_operatortype_append(WM_OT_obj_export);
  WM_operatortype_append(WM_OT_obj_import);
  ed::io::obj_file_handler_add();
#endif

#ifdef WITH_IO_PLY
  WM_operatortype_append(WM_OT_ply_export);
  WM_operatortype_append(WM_OT_ply_import);
  ed::io::ply_file_handler_add();
#endif

#ifdef WITH_IO_STL
  WM_operatortype_append(WM_OT_stl_import);
  WM_operatortype_append(WM_OT_stl_export);
  ed::io::stl_file_handler_add();
#endif

#ifdef WITH_IO_FBX
  WM_operatortype_append(WM_OT_fbx_import);
  ed::io::fbx_file_handler_add();
#endif

  WM_operatortype_append(WM_OT_drop_import_file);
  ED_dropbox_drop_import_file();
}

}  // namespace blender
