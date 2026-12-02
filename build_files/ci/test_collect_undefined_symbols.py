#!/usr/bin/env python3
"""Tests for the strict-link undefined symbol collector."""

from __future__ import annotations

import importlib.util
import pathlib
import subprocess
import sys
import tempfile
import unittest

MODULE_PATH = pathlib.Path(__file__).with_name("collect_undefined_symbols.py")
spec = importlib.util.spec_from_file_location("collect_undefined_symbols", MODULE_PATH)
assert spec and spec.loader
collect_module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(collect_module)

LINKER_LOG = """\
/usr/bin/ld: CMakeFiles/blender.dir/source/blender/editors/space_userpref/userpref_asset_libraries_list.cc.o: in function `userpref_ui_asset_libraries()':
userpref_asset_libraries_list.cc:(.text+0x1): undefined reference to `blender::asset_system::AS_asset_library_load(char const*, char const*)'
/usr/bin/ld: CMakeFiles/blender.dir/source/blender/editors/space_userpref/userpref_asset_libraries_list.cc.o: in function `userpref_ui_asset_libraries()':
userpref_asset_libraries_list.cc:(.text+0x2): undefined reference to `blender::asset_system::AS_asset_library_load(char const*, char const*)'
/usr/bin/ld: CMakeFiles/blender.dir/source/blender/editors/space_view3d/view3d_view.cc.o: in function `ED_view3d_view_camera_set':
view3d_view.cc:(.text+0x3): undefined reference to `blender::BKE_pose_channel_find_name(blender::bArmature*, char const*)'
collect2: error: ld returned 1 exit status
"""


class CollectUndefinedSymbolsTest(unittest.TestCase):
    def test_pairs_object_file_with_symbol(self):
        pairs = collect_module.collect(LINKER_LOG.splitlines())
        self.assertIn(
            ("userpref_asset_libraries_list.cc.o",
             "blender::asset_system::AS_asset_library_load(char const*, char const*)"),
            pairs,
        )
        self.assertIn(
            ("view3d_view.cc.o",
             "blender::BKE_pose_channel_find_name(blender::bArmature*, char const*)"),
            pairs,
        )

    def test_duplicate_references_are_reported_once(self):
        pairs = collect_module.collect(LINKER_LOG.splitlines())
        asset_pairs = [pair for pair in pairs if "AS_asset_library_load" in pair[1]]
        self.assertEqual(len(asset_pairs), 1)

    def test_log_without_object_files_yields_nothing(self):
        log = ["some.cc:(.text+0x0): undefined reference to `foo()'"]
        self.assertEqual(collect_module.collect(log), [])

    def test_archive_reference_on_the_same_line_is_attributed(self):
        log = ["/usr/bin/ld.bfd: lib/libbf_blenkernel.a(displist.cc.o): "
               "(.text+0xf): undefined reference to `missing()'"]
        self.assertEqual(collect_module.collect(log), [("displist.cc.o", "missing()")])

    def test_ninja_audit_rejects_other_failures(self):
        with tempfile.TemporaryDirectory() as directory:
            log = pathlib.Path(directory) / "strict.log"
            command = [sys.executable, str(MODULE_PATH), str(log), "--ninja-target", "bin/blender"]
            valid = "FAILED: [code=1] bin/blender\n" + LINKER_LOG
            log.write_text(valid)
            self.assertEqual(subprocess.run(command, capture_output=True).returncode, 0)
            log.write_text("FAILED: source/foo.cc.o\n" + valid)
            self.assertNotEqual(subprocess.run(command, capture_output=True).returncode, 0)
            log.write_text(valid + "/usr/bin/ld: cannot find -lmissing\n")
            self.assertNotEqual(subprocess.run(command, capture_output=True).returncode, 0)

    def test_log_without_references_yields_nothing(self):
        log = ["/usr/bin/ld: CMakeFiles/blender.dir/source/foo.cc.o: in function `bar()':"]
        self.assertEqual(collect_module.collect(log), [])


if __name__ == "__main__":
    unittest.main()
