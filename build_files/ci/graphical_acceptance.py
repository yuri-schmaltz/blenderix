"""Exercise modeling and file I/O in a graphical BlenderiX session."""

import os
import traceback
from pathlib import Path

import bpy


def check_keymaps():
    directory = Path(__file__).resolve().parents[2] / "scripts/presets/keyconfig/keymap_data"
    default = bpy.utils.execfile(str(directory / "blender_default.py"))
    industry = bpy.utils.execfile(str(directory / "industry_compatible_data.py"))
    for keymaps in (
            default.generate_keymaps(),
            default.generate_keymaps(default.Params(legacy=True, spacebar_action="SEARCH")),
            industry.generate_keymaps(),
    ):
        operators = {operator for _, _, data in keymaps for operator, _, _ in data["items"]}
        assert {"ed.undo", "transform.translate", "view3d.view_axis"} <= operators
        assert not {
            operator for operator in operators
            if operator.startswith(("anim.", "asset.", "constraint.", "render.", "screen.animation_"))
            or operator in {"view3d.view_camera", "view3d.render_border"}
        }


def check_mesh_only_surface(window, view, region):
    for menu in (
            "VIEW3D_MT_object_animation",
            "VIEW3D_MT_object_constraints",
            "VIEW3D_MT_object_rigid_body",
            "VIEW3D_MT_view_cameras",
            "VIEW3D_MT_edit_greasepencil",
            "ASSETBROWSER_MT_editor_menus",
            "TOPBAR_MT_file_previews",
    ):
        assert not hasattr(bpy.types, menu), menu

    for menu in ("VIEW3D_MT_view", "VIEW3D_MT_object", "VIEW3D_MT_edit_mesh", "FILEBROWSER_MT_view"):
        assert hasattr(bpy.types, menu), menu

    for namespace, operator in (
            ("screen", "animation_play"),
            ("screen", "drivers_editor_show"),
            ("object", "anim_transforms_to_deltas"),
            ("object", "constraint_add"),
            ("object", "forcefield_toggle"),
            ("preferences", "asset_library_add"),
            ("wm", "previews_batch_generate"),
            ("view3d", "view_camera"),
            ("view3d", "render_border"),
            ("mesh", "fit_edge_loops_to_annotation"),
    ):
        assert operator not in dir(getattr(bpy.ops, namespace)), (namespace, operator)

    browse_modes = bpy.types.SpaceFileBrowser.bl_rna.properties["browse_mode"].enum_items
    assert {item.identifier for item in browse_modes} == {"FILES"}
    with bpy.context.temp_override(window=window, area=view, region=region):
        assert bpy.ops.view3d.view_axis(type="FRONT") == {"FINISHED"}


def check_properties_tabs(window, active_object):
    area = next(area for area in window.screen.areas if area.type == "PROPERTIES")
    region = next(region for region in area.regions if region.type == "WINDOW")
    with bpy.context.temp_override(window=window, area=area, region=region):
        space = area.spaces.active
        original_tab = space.context
        for tab in ("SCENE", "OBJECT", "MODIFIER", "DATA"):
            space.context = tab
            bpy.ops.wm.redraw_timer(type="DRAW_WIN_SWAP", iterations=1)
            assert space.context == tab
            if tab != "SCENE":
                assert bpy.context.object == active_object
        space.context = original_tab


def check_flows():
    window = bpy.context.window_manager.windows[0]
    screen = window.screen
    view = next(area for area in screen.areas if area.type == "VIEW_3D")
    region = next(region for region in view.regions if region.type == "WINDOW")
    assert window.width > 0 and window.height > 0 and region.width > 0
    with bpy.context.temp_override(window=window, area=view, region=region):
        bpy.ops.wm.redraw_timer(type="DRAW_WIN_SWAP", iterations=2)
        bpy.ops.object.select_all(action="SELECT")
        bpy.ops.object.delete()
        check_properties_tabs(window, None)
        check_mesh_only_surface(window, view, region)
        assert bpy.ops.mesh.primitive_cube_add() == {"FINISHED"}
        cube = bpy.context.object
        bpy.ops.wm.redraw_timer(type="DRAW_WIN_SWAP", iterations=1)
        check_properties_tabs(window, cube)
        check_mesh_only_surface(window, view, region)
        bpy.ops.object.mode_set(mode="EDIT")
        bpy.ops.mesh.select_all(action="SELECT")
        bpy.ops.mesh.subdivide()
        bpy.ops.object.mode_set(mode="OBJECT")
        assert len(cube.data.vertices) == 26
        modifier = cube.modifiers.new("Acceptance Triangulate", "TRIANGULATE")
        assert bpy.ops.object.modifier_apply(modifier=modifier.name) == {"FINISHED"}
        assert len(cube.data.polygons) == 48
        directory = Path(os.environ["BLENDERIX_GUI_DIR"]).resolve()
        directory.mkdir(exist_ok=True)
        blend = directory / "acceptance.blend"
        assert bpy.ops.wm.save_as_mainfile(filepath=str(blend)) == {"FINISHED"}
        for extension in ("obj", "stl", "ply"):
            path = directory / f"acceptance.{extension}"
            assert getattr(bpy.ops.wm, f"{extension}_export")(filepath=str(path)) == {"FINISHED"}
            assert path.stat().st_size > 0
            bpy.ops.object.select_all(action="SELECT")
            bpy.ops.object.delete()
            assert getattr(bpy.ops.wm, f"{extension}_import")(filepath=str(path)) == {"FINISHED"}
            restored = [obj for obj in bpy.context.scene.objects if obj.type == "MESH"]
            assert len(restored) == 1 and len(restored[0].data.polygons) == 48, extension


def run():
    try:
        if os.environ.get("BLENDERIX_GUI_REOPEN") == "1":
            assert len(bpy.context.scene.objects) == 1
            assert len(bpy.context.scene.objects[0].data.polygons) == 48
        else:
            check_keymaps()
            check_flows()
        print("Graphical acceptance passed", flush=True)
        bpy.ops.wm.quit_blender()
    except Exception:
        traceback.print_exc()
        os._exit(1)


bpy.app.timers.register(run, first_interval=2)
