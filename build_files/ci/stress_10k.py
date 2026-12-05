"""Deterministic 10,000-interaction BlenderiX stress test.

The test intentionally exercises only supported mesh/runtime paths. Every
successful operation increments the interaction counter; any exception aborts
the run with the exact area and operation that failed.
"""

import os
import sys
import tempfile
from pathlib import Path

import bpy


TARGET = 10_000
COUNTS = {
    "mesh": 0,
    "transform": 0,
    "attributes": 0,
    "properties": 0,
    "modifiers": 0,
    "objects": 0,
    "file_io": 0,
}
TOTAL = 0


class TargetReached(Exception):
    pass


def hit(area, operation):
    global TOTAL
    TOTAL += 1
    COUNTS[area] += 1
    if TOTAL == TARGET:
        raise TargetReached
    if TOTAL > TARGET:
        raise RuntimeError(f"interaction overflow at {operation}")


def require(result, area, operation):
    if result != {"FINISHED"}:
        raise RuntimeError(f"{area}/{operation} returned {result}")
    hit(area, operation)


def make_mesh(index):
    require(bpy.ops.mesh.primitive_cube_add(size=2.0), "mesh", "primitive_cube_add")
    obj = bpy.context.object
    obj.name = f"StressCube_{index}"
    hit("mesh", "name_mesh_object")
    return obj


def exercise(index, workdir):
    obj = make_mesh(index)
    obj_name = obj.name

    obj.location = (index % 17, -(index % 11), index % 5)
    hit("transform", "set_location")
    obj.rotation_euler = (0.01 * (index % 13), 0.02 * (index % 7), 0.03 * (index % 5))
    hit("transform", "set_rotation")
    obj.scale = (1.0 + (index % 3) * 0.1, 1.0, 1.0 + (index % 2) * 0.1)
    hit("transform", "set_scale")

    obj["stress_index"] = index
    obj.data["stress_mesh_index"] = index
    hit("properties", "object_custom_property")
    hit("properties", "mesh_custom_property")

    attr_name = f"StressWeight_{index % 5}"
    attr = obj.data.attributes.get(attr_name) or obj.data.attributes.new(
        name=attr_name, type="FLOAT", domain="POINT"
    )
    for item in attr.data:
        item.value = float(index % 100) / 100.0
    hit("attributes", "write_point_attribute")

    bevel = obj.modifiers.new(name="StressBevel", type="BEVEL")
    bevel.width = 0.02 + (index % 4) * 0.01
    bevel.segments = 1
    hit("modifiers", "create_bevel")
    evaluated = obj.evaluated_get(bpy.context.evaluated_depsgraph_get())
    if len(evaluated.data.vertices) < len(obj.data.vertices):
        raise RuntimeError("bevel evaluation reduced topology")
    hit("modifiers", "evaluate_bevel")

    bpy.context.view_layer.objects.active = obj
    obj.select_set(True)
    require(bpy.ops.object.duplicate(), "objects", "duplicate_object")
    duplicate = bpy.context.object
    hit("objects", "inspect_duplicate")
    bpy.ops.object.select_all(action="DESELECT")
    hit("objects", "isolate_duplicate_selection")
    duplicate.select_set(True)
    bpy.context.view_layer.objects.active = duplicate
    require(bpy.ops.object.delete(), "objects", "delete_duplicate")

    bpy.context.view_layer.objects.active = obj
    require(bpy.ops.object.mode_set(mode="EDIT"), "mesh", "enter_edit_mode")
    require(bpy.ops.mesh.select_all(action="SELECT"), "mesh", "select_mesh")
    require(bpy.ops.mesh.subdivide(number_cuts=1), "mesh", "subdivide_mesh")
    require(bpy.ops.object.mode_set(mode="OBJECT"), "mesh", "leave_edit_mode")

    if index % 250 == 0:
        path = Path(workdir) / f"stress_{index}.blend"
        require(bpy.ops.wm.save_as_mainfile(filepath=str(path), compress=False), "file_io", "save_blend")
        require(bpy.ops.wm.open_mainfile(filepath=str(path)), "file_io", "reopen_blend")
        bpy.context.view_layer.objects.active = bpy.context.scene.objects.get(obj_name)
        if bpy.context.object is None:
            raise RuntimeError(f"round-trip lost {obj_name}")
        hit("file_io", "verify_round_trip")

    if index % 100 == 0:
        path = Path(workdir) / f"stress_{index}.obj"
        require(bpy.ops.wm.obj_export(filepath=str(path), export_materials=False), "file_io", "export_obj")
        if not path.is_file() or path.stat().st_size == 0:
            raise RuntimeError("OBJ export is empty")
        hit("file_io", "verify_obj_export")


def main():
    with tempfile.TemporaryDirectory(prefix="blenderix-stress-") as workdir:
        bpy.ops.wm.read_factory_settings(use_empty=True)
        hit("file_io", "factory_reset")
        index = 0
        try:
            while TOTAL < TARGET:
                exercise(index, workdir)
                index += 1
        except TargetReached:
            pass
        print(f"STRESS_10K_OK total={TOTAL} objects={index} counts={COUNTS}", flush=True)


try:
    main()
except Exception as exc:
    print(f"STRESS_10K_FAIL total={TOTAL} counts={COUNTS} error={exc!r}", file=sys.stderr, flush=True)
    raise
