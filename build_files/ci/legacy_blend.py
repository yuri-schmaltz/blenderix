"""Generate legacy .blend fixtures with upstream Blender or check them in BlenderiX."""

import argparse
import itertools
import math
import sys
from pathlib import Path

import bpy


def create_cube():
    bpy.ops.mesh.primitive_cube_add(size=2)
    cube = bpy.context.object
    cube.name = "Legacy Mesh"
    cube["fixture_marker"] = 42
    return cube


def create_fixtures(directory):
    directory.mkdir(parents=True, exist_ok=True)
    bpy.ops.wm.read_factory_settings(use_empty=True)
    cube = create_cube()
    bpy.ops.wm.save_as_mainfile(filepath=str(directory / "mesh.blend"), compress=False)

    modifier = cube.modifiers.new("Legacy Bevel", "BEVEL")
    modifier.width = 0.125
    modifier.segments = 2
    bpy.ops.wm.save_as_mainfile(filepath=str(directory / "modifier.blend"), compress=False)

    cube.keyframe_insert(data_path="location", frame=1)
    bpy.ops.object.camera_add(location=(4, 4, 4))
    bpy.context.scene.camera = bpy.context.object
    bpy.ops.wm.save_as_mainfile(filepath=str(directory / "mixed.blend"), compress=False)

    bpy.ops.wm.read_factory_settings(use_empty=True)
    cube = create_cube()
    cube.data["mesh_marker"] = "preserve"
    weights = cube.data.attributes.new(name="Legacy Weight", type="FLOAT", domain="POINT")
    weights.data[0].value = 0.625
    uv = cube.data.uv_layers.new(name="Legacy UV")
    uv.data[0].uv = (0.25, 0.75)
    colors = cube.data.color_attributes.new(name="Legacy Color", type="FLOAT_COLOR", domain="POINT")
    colors.data[0].color = (0.2, 0.4, 0.6, 1.0)
    cube.shape_key_add(name="Basis")
    shape_key = cube.shape_key_add(name="Legacy Shape")
    shape_key.data[0].co.x += 0.5
    shape_key.value = 0.75
    material = bpy.data.materials.new("Legacy Material")
    cube.data.materials.append(material)
    cube.data.materials.append(bpy.data.materials.new("Legacy Material 2"))
    cube.data.polygons[0].material_index = 1
    parent = bpy.data.objects.new("Legacy Parent", None)
    bpy.context.scene.collection.objects.link(parent)
    parent.location = (3, 2, 1)
    cube.parent = parent
    cube.location = (1, 0, 0)
    bevel = cube.modifiers.new("Legacy Bevel", "BEVEL")
    bevel.width = 0.125
    bevel.segments = 2
    cube.keyframe_insert(data_path="location", frame=1)
    bpy.ops.object.camera_add(location=(4, 4, 4))
    bpy.context.scene.camera = bpy.context.object
    bpy.ops.wm.save_as_mainfile(filepath=str(directory / "references.blend"), compress=False)

    bpy.ops.wm.read_factory_settings(use_empty=True)
    cube = create_cube()
    bevel = cube.modifiers.new("Legacy Bevel", "BEVEL")
    bevel.width = 0.125
    bevel.segments = 2
    assert bpy.ops.rigidbody.object_add() == {"FINISHED"}
    assert cube.rigid_body is not None
    bpy.ops.wm.save_as_mainfile(filepath=str(directory / "rigid-body.blend"), compress=False)

    bpy.ops.wm.read_factory_settings(use_empty=True)
    cube = create_cube()
    bevel = cube.modifiers.new("Legacy Bevel", "BEVEL")
    bevel.width = 0.125
    bevel.segments = 2
    assert bpy.ops.object.particle_system_add() == {"FINISHED"}
    assert len(cube.particle_systems) == 1
    bpy.ops.wm.save_as_mainfile(filepath=str(directory / "particles.blend"), compress=False)

    bpy.ops.wm.read_factory_settings(use_empty=True)
    with bpy.data.libraries.load(str(directory / "mesh.blend"), link=True) as (_, target):
        target.objects = ["Legacy Mesh"]
    bpy.context.scene.collection.objects.link(target.objects[0])
    bpy.ops.wm.save_as_mainfile(
        filepath=str(directory / "linked.blend"), compress=False, relative_remap=True
    )

    if bpy.app.version < (4, 1):
        bpy.ops.wm.read_factory_settings(use_empty=True)
        mesh = create_cube().data
        mesh.use_auto_smooth = True
        mesh.auto_smooth_angle = math.radians(30)
        for face in mesh.polygons:
            face.use_smooth = True
        bpy.ops.wm.save_as_mainfile(filepath=str(directory / "auto-smooth.blend"), compress=False)


def check_fixture(case, path):
    assert bpy.ops.wm.open_mainfile(filepath=str(path)) == {"FINISHED"}
    cube = bpy.data.objects["Legacy Mesh"]
    mesh = cube.data
    assert {tuple(vertex.co) for vertex in mesh.vertices} == set(
        itertools.product((-1, 1), repeat=3)
    )
    assert len(mesh.edges) == 12 and len(mesh.polygons) == 6
    assert all(len(set(polygon.vertices)) == 4 for polygon in mesh.polygons)
    coordinates = [tuple(vertex.co) for vertex in mesh.vertices]
    assert all(
        sum(a != b for a, b in zip(coordinates[edge.vertices[0]], coordinates[edge.vertices[1]])) == 1
        for edge in mesh.edges
    )
    assert all(
        any(len({coordinates[index][axis] for index in polygon.vertices}) == 1 for axis in range(3))
        for polygon in mesh.polygons
    )
    assert cube["fixture_marker"] == 42
    if case in {"modifier", "mixed", "references", "rigid-body", "particles"}:
        bevel = cube.modifiers["Legacy Bevel"]
        assert bevel.type == "BEVEL" and bevel.segments == 2 and bevel.width == 0.125
        evaluated = cube.evaluated_get(bpy.context.evaluated_depsgraph_get())
        assert len(evaluated.data.vertices) > len(mesh.vertices)
    if case == "auto-smooth":
        assert all(face.use_smooth for face in mesh.polygons)
        if hasattr(mesh, "use_auto_smooth"):
            assert mesh.use_auto_smooth
        else:
            sharp_edges = mesh.attributes["sharp_edge"]
            assert len(sharp_edges.data) == 12 and all(edge.value for edge in sharp_edges.data)
    if case == "linked":
        assert cube.library and Path(bpy.path.abspath(cube.library.filepath)).is_file()
        assert Path(bpy.path.abspath(cube.library.filepath)).name == "mesh.blend"
        assert mesh.library == cube.library
    if case in {"mixed", "references"}:
        camera = bpy.context.scene.camera
        assert camera is None or camera.type != "CAMERA"
        assert not any(obj.type == "CAMERA" for obj in bpy.data.objects)
        assert cube.animation_data is None or cube.animation_data.action is None
        assert not hasattr(bpy.data, "actions") or len(bpy.data.actions) == 0
        assert not hasattr(bpy.types, "RenderEngine")
        assert bpy.context.scene.render.resolution_x > 0
    if case == "references":
        assert mesh["mesh_marker"] == "preserve"
        assert math.isclose(mesh.attributes["Legacy Weight"].data[0].value, 0.625)
        assert all(
            math.isclose(a, b, abs_tol=1e-5)
            for a, b in zip(mesh.uv_layers["Legacy UV"].data[0].uv, (0.25, 0.75))
        )
        assert all(
            math.isclose(a, b, abs_tol=1e-5)
            for a, b in zip(mesh.color_attributes["Legacy Color"].data[0].color, (0.2, 0.4, 0.6, 1.0))
        )
        assert len(mesh.shape_keys.key_blocks) == 2
        assert math.isclose(mesh.shape_keys.key_blocks["Legacy Shape"].value, 0.75)
        assert math.isclose(
            mesh.shape_keys.key_blocks["Legacy Shape"].data[0].co.x,
            mesh.shape_keys.key_blocks["Basis"].data[0].co.x + 0.5,
        )
        # Material IDs are unsupported; keep the mesh slot and polygon index.
        assert len(mesh.materials) == 2 and all(slot is None for slot in mesh.materials)
        assert mesh.polygons[0].material_index == 1
        assert cube.parent == bpy.data.objects["Legacy Parent"]
        assert tuple(cube.parent.location) == (3, 2, 1)
        assert tuple(cube.location) == (1, 0, 0)
    if case == "rigid-body":
        assert not hasattr(cube, "rigid_body")
        assert not hasattr(bpy.context.scene, "rigidbody_world")
    if case == "particles":
        assert not hasattr(cube, "particle_systems")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path)
    parser.add_argument(
        "--case",
        choices=("mesh", "modifier", "linked", "mixed", "references", "rigid-body", "particles", "auto-smooth"),
    )
    args = parser.parse_args(sys.argv[sys.argv.index("--") + 1 :])
    directory = args.directory.resolve()
    if args.case is None:
        create_fixtures(directory)
        return
    check_fixture(args.case, directory / f"{args.case}.blend")
    output = directory / f"{args.case}.blenderix.blend"
    assert bpy.ops.wm.save_as_mainfile(filepath=str(output), copy=True) == {"FINISHED"}
    check_fixture(args.case, output)
    print(f"Legacy fixture passed: {args.case}", flush=True)


if __name__ == "__main__":
    main()
