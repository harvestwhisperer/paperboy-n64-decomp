"""Runs inside Blender (tools/assets/blender_check.py starts it): opens each .glb of a list and
exports it again, as a person would (Blender's default import and export options, with custom
properties exported), after the edit the list names.

    blender --background --factory-startup --python _blender_job.py -- LIST

LIST: a JSON file, [[input .glb, output .glb, edit or null], ...]; edits: EDITS below.
"""
import json
import sys
import traceback

import bpy


def _mesh_objects():
    """The file's meshes (the importer adds a bone shape of its own, in a hidden collection)."""
    return [o for o in bpy.data.objects if o.type == "MESH"
            and not any(c.name == "glTF_not_exported" for c in o.users_collection)]


def _size(me):
    return max(max(v.co[k] for v in me.vertices) - min(v.co[k] for v in me.vertices) for k in range(3))


def _middle(me):
    return [(max(v.co[k] for v in me.vertices) + min(v.co[k] for v in me.vertices)) / 2 for k in range(3)]


def edit_vertex(arg):
    """Moves one vertex (of the first face) of the first mesh by arg times the mesh's size, up its z."""
    me = _mesh_objects()[0].data
    me.vertices[me.polygons[0].vertices[0]].co[2] += arg * _size(me)


def edit_cube(arg):
    """Adds a cube of arg times the mesh's size to the middle of the first mesh, with its first material."""
    import bmesh
    from mathutils import Matrix
    ob = _mesh_objects()[0]
    bm = bmesh.new()
    bm.from_mesh(ob.data)
    made = bmesh.ops.create_cube(bm, size=arg * _size(ob.data), matrix=Matrix.Translation(_middle(ob.data)),
                                 calc_uvs=True)
    for layer in list(bm.verts.layers.float_color.values()) + list(bm.verts.layers.color.values()):
        for v in made["verts"]:
            v[layer] = (1.0, 1.0, 1.0, 1.0)
    bmesh.ops.triangulate(bm, faces=list({f for v in made["verts"] for f in v.link_faces}))
    bm.to_mesh(ob.data)
    bm.free()


def edit_delete(arg):
    """Deletes the arg faces of the first mesh nearest its middle."""
    import bmesh
    from mathutils import Vector
    ob = _mesh_objects()[0]
    mid = Vector(_middle(ob.data))
    bm = bmesh.new()
    bm.from_mesh(ob.data)
    gone = sorted(bm.faces, key=lambda f: (f.calc_center_median() - mid).length)[:arg]
    bmesh.ops.delete(bm, geom=gone, context="FACES")
    bm.to_mesh(ob.data)
    bm.free()


EDITS = {"vertex": edit_vertex, "cube": edit_cube, "delete": edit_delete}


def main():
    with open(sys.argv[sys.argv.index("--") + 1]) as fh:
        jobs = json.load(fh)
    for src, dst, edit in jobs:
        try:
            bpy.ops.wm.read_factory_settings(use_empty=True)
            bpy.ops.import_scene.gltf(filepath=src)
            if edit:
                EDITS[edit[0]](edit[1])
            bpy.ops.export_scene.gltf(filepath=dst, export_format="GLB", export_extras=True)
        except Exception:  # noqa: BLE001 - the driver reports the missing output
            print(f"FAILED {src}", flush=True)
            traceback.print_exc()
    print("JOBS DONE", flush=True)


main()
