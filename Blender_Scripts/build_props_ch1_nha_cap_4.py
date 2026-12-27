"""
OAN KHIEN — Blender Python Generator: Dao cu Chuong 1 (Nha cap 4)
Chay trong Blender (Scripting -> Open -> Run Script) hoac qua CLI:
blender --background --python build_props_ch1_nha_cap_4.py
Xuat cac file .fbx chuan ty le UE5 (1m = 100cm) ra UE_Imports/Meshes_FBX/
"""
import os
import math
import bpy
import bmesh

EXPORT_DIR = r"d:\DUANCANHAN\Oan-Khien\UE_Imports\Meshes_FBX"
os.makedirs(EXPORT_DIR, exist_ok=True)


def reset_scene():
    bpy.ops.object.select_all(action="SELECT")
    bpy.ops.object.delete(use_global=False)


def smart_uv(obj):
    bpy.context.view_layer.objects.active = obj
    obj.select_set(True)
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.uv.smart_project(angle_limit=math.radians(66.0), island_margin=0.02)
    bpy.ops.object.mode_set(mode="OBJECT")
    obj.select_set(False)


def set_origin_to_cursor(obj, loc):
    bpy.context.scene.cursor.location = loc
    bpy.ops.object.select_all(action="DESELECT")
    obj.select_set(True)
    bpy.context.view_layer.objects.active = obj
    bpy.ops.object.origin_set(type="ORIGIN_CURSOR")
    obj.location = (0, 0, 0)
    obj.select_set(False)


def export_fbx(objs, filename):
    bpy.ops.object.select_all(action="DESELECT")
    for o in objs:
        o.select_set(True)
    out_path = os.path.join(EXPORT_DIR, filename)
    bpy.ops.export_scene.fbx(
        filepath=out_path,
        use_selection=True,
        apply_unit_scale=True,
        apply_scale_options="FBX_SCALE_ALL",
        mesh_smooth_type="FACE",
        use_mesh_modifiers=True,
    )
    print("Exported:", out_path)


def build_thau_nhua_do():
    """Chiec Thau Nhua Do (Red Plastic Basin) - Duong kinh ~0.52m, cao ~0.18m."""
    reset_scene()
    bm = bmesh.new()
    # Create open basin via spin profile
    profile = [
        (0.0, 0.0, 0.0),
        (0.18, 0.0, 0.0),
        (0.25, 0.0, 0.16),
        (0.275, 0.0, 0.175),
        (0.275, 0.0, 0.162),
        (0.24, 0.0, 0.15),
        (0.172, 0.0, 0.012),
        (0.0, 0.0, 0.012),
    ]
    verts = [bm.verts.new(p) for p in profile]
    for i in range(len(verts) - 1):
        bm.edges.new((verts[i], verts[i + 1]))
    bmesh.ops.spin(
        bm,
        geom=bm.verts[:] + bm.edges[:],
        cent=(0, 0, 0),
        axis=(0, 0, 1),
        angle=math.tau,
        steps=40,
    )
    bmesh.ops.remove_doubles(bm, verts=bm.verts[:], dist=0.0005)
    mesh = bpy.data.meshes.new("SM_ThauNhuaDo")
    bm.to_mesh(mesh)
    bm.free()
    obj = bpy.data.objects.new("SM_ThauNhuaDo", mesh)
    bpy.context.collection.objects.link(obj)
    smart_uv(obj)
    export_fbx([obj], "SM_ThauNhuaDo.fbx")


def build_ban_tho_gia_tien():
    """Ban tho go Viet Nam (Rong 1.4m, Sau 0.62m, Cao 1.25m)."""
    reset_scene()
    parts = []
    # Top slab
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 1.22))
    top = bpy.context.active_object
    top.scale = (1.42, 0.64, 0.06)
    parts.append(top)
    # Body box
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 0.96))
    body = bpy.context.active_object
    body.scale = (1.28, 0.54, 0.46)
    parts.append(body)
    # 4 legs
    for lx in (-0.58, 0.58):
        for ly in (-0.23, 0.23):
            bpy.ops.mesh.primitive_cube_add(size=1, location=(lx, ly, 0.37))
            leg = bpy.context.active_object
            leg.scale = (0.08, 0.08, 0.74)
            parts.append(leg)
    # Join all parts
    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    obj = bpy.context.active_object
    obj.name = "SM_BanThoGiaTien"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(obj)
    export_fbx([obj], "SM_BanThoGiaTien.fbx")


def build_cua_go_pivot():
    """Canh cua go nha cap 4 (Rong 0.96m, Cao 2.10m) — Pivot dat dung ban le (0,0,0)."""
    reset_scene()
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0.48, 0.0, 1.05))
    door = bpy.context.active_object
    door.name = "SM_CuaGo"
    door.scale = (0.96, 0.045, 2.10)
    # Door handle
    bpy.ops.mesh.primitive_cylinder_add(radius=0.025, depth=0.14, location=(0.86, 0.0, 1.0), rotation=(math.pi / 2, 0, 0))
    handle = bpy.context.active_object
    bpy.ops.object.select_all(action="DESELECT")
    door.select_set(True)
    handle.select_set(True)
    bpy.context.view_layer.objects.active = door
    bpy.ops.object.join()
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    set_origin_to_cursor(door, (0, 0, 0))
    smart_uv(door)
    export_fbx([door], "SM_CuaGo.fbx")


def build_tu_go_nap():
    """Tu go an nap 2 canh (Rong 1.1m, Sau 0.65m, Cao 2.0m) - Than tu rieng cho BP_HidingSpot."""
    reset_scene()
    parts = []
    # Back, Left, Right, Top, Bottom walls (hollow interior for player to hide inside!)
    specs = [
        ((0, 0.30, 1.0), (1.10, 0.04, 2.0)),      # Back
        ((-0.53, 0, 1.0), (0.04, 0.64, 2.0)),     # Left
        ((0.53, 0, 1.0), (0.04, 0.64, 2.0)),      # Right
        ((0, 0, 1.98), (1.10, 0.64, 0.04)),       # Top
        ((0, 0, 0.04), (1.10, 0.64, 0.08)),       # Bottom
    ]
    for loc, scl in specs:
        bpy.ops.mesh.primitive_cube_add(size=1, location=loc)
        p = bpy.context.active_object
        p.scale = scl
        parts.append(p)
    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    cabinet = bpy.context.active_object
    cabinet.name = "SM_TuGoNap_Body"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(cabinet)
    export_fbx([cabinet], "SM_TuGoNap_Body.fbx")


if __name__ == "__main__":
    build_thau_nhua_do()
    build_ban_tho_gia_tien()
    build_cua_go_pivot()
    build_tu_go_nap()
    print("Hoan tat xuat 4 model FBX Chuong 1!")
