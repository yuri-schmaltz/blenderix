"""Ten-million interaction stress test for supported mesh/runtime paths."""

import sys
import tempfile
from pathlib import Path

import bpy


TARGET = 10_000_000
TOTAL = 0
COUNTS = {"transform": 0, "attributes": 0, "properties": 0, "modifiers": 0,
          "mesh": 0, "scene": 0, "file_io": 0}


class TargetReached(Exception):
    pass


def hit(area):
    global TOTAL
    TOTAL += 1
    COUNTS[area] += 1
    if TOTAL == TARGET:
        raise TargetReached


def main():
    global TOTAL
    with tempfile.TemporaryDirectory(prefix="blenderix-stress-10m-") as workdir:
        bpy.ops.wm.read_factory_settings(use_empty=True)
        hit("scene")
        bpy.ops.mesh.primitive_cube_add()
        obj = bpy.context.object
        mesh = obj.data
        hit("mesh")
        attr = mesh.attributes.new(name="Stress10M", type="FLOAT", domain="POINT")
        bevel = obj.modifiers.new(name="Stress10MBevel", type="BEVEL")
        bevel.segments = 1
        hit("attributes")
        hit("modifiers")
        try:
            i = 0
            while TOTAL < TARGET:
                mode = i % 8
                if mode == 0:
                    obj.location.x = (i % 1000) * 0.001
                    hit("transform")
                elif mode == 1:
                    obj.rotation_euler.z = (i % 360) * 0.017453292519943
                    hit("transform")
                elif mode == 2:
                    obj.scale.x = 1.0 + (i % 20) * 0.01
                    hit("transform")
                elif mode == 3:
                    obj["stress10m"] = i
                    hit("properties")
                elif mode == 4:
                    attr.data[i % len(attr.data)].value = (i % 1000) / 1000.0
                    hit("attributes")
                elif mode == 5:
                    bevel.width = 0.001 + (i % 50) * 0.001
                    hit("modifiers")
                elif mode == 6:
                    mesh.vertices[0].co.x = -1.0 + (i % 200) * 0.001
                    hit("mesh")
                else:
                    bpy.context.scene["stress_scene_state"] = i % 240
                    hit("scene")
                i += 1
                if TOTAL and TOTAL % 1_000_000 == 0:
                    mesh.update()
                    hit("mesh")
                    path = Path(workdir) / f"checkpoint_{TOTAL}.blend"
                    bpy.ops.wm.save_as_mainfile(filepath=str(path), compress=False)
                    hit("file_io")
                    bpy.ops.wm.open_mainfile(filepath=str(path))
                    hit("file_io")
                    obj = bpy.context.scene.objects.get("Cube") or bpy.context.object
                    mesh = obj.data
                    attr = mesh.attributes.get("Stress10M")
                    bevel = obj.modifiers.get("Stress10MBevel")
                    if attr is None or bevel is None:
                        raise RuntimeError("checkpoint lost mesh state")
                    print(f"STRESS_10M_CHECKPOINT total={TOTAL}", flush=True)
        except TargetReached:
            pass
        print(f"STRESS_10M_OK total={TOTAL} counts={COUNTS}", flush=True)


try:
    main()
except Exception as exc:
    print(f"STRESS_10M_FAIL total={TOTAL} counts={COUNTS} error={exc!r}", file=sys.stderr)
    raise
