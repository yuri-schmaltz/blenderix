Touch this file to re-run the strict link audit:
https://github.com/yuri-schmaltz/blenderix/actions/workflows/strict-link-audit.yml

The audit builds BlenderiX with WITH_STRICT_BLENDER_LINK=ON so the linker
reports every reference to the subsystems that were removed from the mesh-only
fork. It publishes the undefined symbols per object file.
