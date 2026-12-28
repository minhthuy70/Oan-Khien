"""
OAN KHIEN — Blender Python Generator: Bo module kien truc Nha Cap 4 & Cot Da Mieu
Chuan kich thuoc mat bang Ngay 6 (tran cao 2.9m, cua rong 1.0m cao 2.1m).
"""
import os
import math
import bpy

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


def build_tuong_co_cua():
    """Module tuong rong 3.0m x cao 2.9m co lo cua 1.0m x 2.1m o giua."""
    reset_scene()
    parts = []
    # Left pillar (width 1.0m)
    bpy.ops.mesh.primitive_cube_add(size=1, location=(-1.0, 0, 1.45))
    p1 = bpy.context.active_object
    p1.scale = (1.0, 0.16, 2.9)
    parts.append(p1)
    # Right pillar (width 1.0m)
    bpy.ops.mesh.primitive_cube_add(size=1, location=(1.0, 0, 1.45))
    p2 = bpy.context.active_object
    p2.scale = (1.0, 0.16, 2.9)
    parts.append(p2)
    # Top lintel above door (2.1m -> 2.9m = 0.8m)
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0.0, 0, 2.50))
    p3 = bpy.context.active_object
    p3.scale = (1.0, 0.16, 0.80)
    parts.append(p3)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    wall = bpy.context.active_object
    wall.name = "SM_TuongCoCua_3m"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(wall)
    export_fbx([wall], "SM_TuongCoCua_3m.fbx")


def build_cua_so_song_sat():
    """Module tuong 3.0m x 2.9m co cua so song sat nha cap 4."""
    reset_scene()
    parts = []
    # Bottom wall (0 -> 0.95m)
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 0.475))
    b = bpy.context.active_object
    b.scale = (3.0, 0.16, 0.95)
    parts.append(b)
    # Top wall (2.15 -> 2.9m)
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 2.525))
    t = bpy.context.active_object
    t.scale = (3.0, 0.16, 0.75)
    parts.append(t)
    # Sides (left & right 0.9m each, window width 1.2m)
    for sx in (-1.05, 1.05):
        bpy.ops.mesh.primitive_cube_add(size=1, location=(sx, 0, 1.55))
        s = bpy.context.active_object
        s.scale = (0.9, 0.16, 1.20)
        parts.append(s)
    # Iron vertical bars
    for bx in (-0.42, -0.21, 0.0, 0.21, 0.42):
        bpy.ops.mesh.primitive_cylinder_add(radius=0.012, depth=1.20, location=(bx, 0, 1.55))
        parts.append(bpy.context.active_object)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    win = bpy.context.active_object
    win.name = "SM_TuongCuaSoSongSat_3m"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(win)
    export_fbx([win], "SM_TuongCuaSoSongSat_3m.fbx")


def build_cot_da_mieu():
    """Cot da Chinh dien Mieu Than Ran (cao 3.6m) dung tao vong ne AI."""
    reset_scene()
    parts = []
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 0.2))
    base = bpy.context.active_object
    base.scale = (0.72, 0.72, 0.40)
    parts.append(base)
    bpy.ops.mesh.primitive_cylinder_add(vertices=16, radius=0.25, depth=3.0, location=(0, 0, 1.9))
    shaft = bpy.context.active_object
    parts.append(shaft)
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 3.5))
    cap = bpy.context.active_object
    cap.scale = (0.70, 0.70, 0.20)
    parts.append(cap)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    col = bpy.context.active_object
    col.name = "SM_CotDaMieu"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(col)
    export_fbx([col], "SM_CotDaMieu.fbx")


def build_mai_ton():
    """Tam mai ton song nha cap 4 (rong 3.0m x dai 4.0m) cho Luat 1 tieng truon mai ton."""
    reset_scene()
    bpy.ops.mesh.primitive_grid_add(x_subdivisions=40, y_subdivisions=4, size=1.0, location=(0, 0, 0))
    roof = bpy.context.active_object
    roof.name = "SM_MaiTon"
    roof.scale = (3.0, 4.0, 1.0)
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    # Create corrugated wave along X
    for v in roof.data.vertices:
        v.co.z = 0.025 * math.sin(v.co.x * 26.0)
    bpy.context.view_layer.objects.active = roof
    roof.select_set(True)
    bpy.ops.object.shade_smooth()
    smart_uv(roof)
    export_fbx([roof], "SM_MaiTon.fbx")


if __name__ == "__main__":
    build_tuong_co_cua()
    build_cua_so_song_sat()
    build_cot_da_mieu()
    build_mai_ton()
    print("Hoan tat xuat FBX Kien truc (Ban Nang Cap)!")
