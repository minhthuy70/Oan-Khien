"""
OAN KHIEN — Blender Python Generator: Dao cu Chuong 2 & Cong cu Dieu tra
- SM_XacRanLot (Xac ran lot uon luon cho Luat 4 tren duong dat do)
- SM_DenDau (Den dau co chup thuy tinh & tay xach)
- SM_MayGhiAmEVP (May ghi am cassette thap nien 90)
- SM_ManhAnDa (Manh an da khac ranh de mo cong Mieu)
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


def get_or_create_mat(name, rgba):
    mat = bpy.data.materials.get(name)
    if mat is None:
        mat = bpy.data.materials.new(name=name)
        mat.diffuse_color = rgba
    return mat


def assign_material(obj, mat_name, rgba):
    mat = get_or_create_mat(mat_name, rgba)
    if obj.data.materials:
        obj.data.materials[0] = mat
    else:
        obj.data.materials.append(mat)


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


def build_xac_ran_lot():
    """Xac ran lot uon luon hinh song S dai 1.6m chan ngang duong dat do (Luat 4)."""
    reset_scene()
    curve_data = bpy.data.curves.new("SnakeSkinCurve", type="CURVE")
    curve_data.dimensions = "3D"
    curve_data.bevel_depth = 0.032
    curve_data.bevel_resolution = 4
    spline = curve_data.splines.new("NURBS")
    pts = [
        (-0.80, 0.08, 0.015),
        (-0.45, -0.14, 0.016),
        (-0.10, 0.16, 0.018),
        (0.25, -0.15, 0.016),
        (0.60, 0.12, 0.015),
        (0.85, -0.04, 0.010),
    ]
    spline.points.add(len(pts) - 1)
    for i, (x, y, z) in enumerate(pts):
        spline.points[i].co = (x, y, z, 1.0)
    spline.use_endpoint_u = True

    curve_obj = bpy.data.objects.new("SM_XacRanLot", curve_data)
    bpy.context.collection.objects.link(curve_obj)
    bpy.context.view_layer.objects.active = curve_obj
    curve_obj.select_set(True)
    bpy.ops.object.convert(target="MESH")
    mesh_obj = bpy.context.active_object
    mesh_obj.scale = (1.0, 1.0, 0.35)  # Flatten slightly like shed skin
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    assign_material(mesh_obj, "MAT_Snakeskin_Pale", (0.78, 0.76, 0.68, 0.85))
    smart_uv(mesh_obj)
    export_fbx([mesh_obj], "SM_XacRanLot.fbx")


def build_den_dau():
    """Den dau cam tay (de dong + chup thuy tinh + khung day sat)."""
    reset_scene()
    parts = []
    bpy.ops.mesh.primitive_cylinder_add(vertices=24, radius=0.075, depth=0.08, location=(0, 0, 0.04))
    base = bpy.context.active_object
    assign_material(base, "MAT_Brass_Old", (0.55, 0.38, 0.14, 1))
    parts.append(base)

    bpy.ops.mesh.primitive_uv_sphere_add(segments=24, ring_count=14, radius=0.055, location=(0, 0, 0.15))
    glass = bpy.context.active_object
    glass.scale = (1.0, 1.0, 1.45)
    assign_material(glass, "MAT_Glass_Dirty", (0.85, 0.80, 0.65, 0.5))
    parts.append(glass)

    bpy.ops.mesh.primitive_cylinder_add(vertices=20, radius=0.055, depth=0.025, location=(0, 0, 0.25))
    cap = bpy.context.active_object
    assign_material(cap, "MAT_Iron_Rusted", (0.20, 0.14, 0.11, 1))
    parts.append(cap)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    obj = bpy.context.active_object
    obj.name = "SM_DenDau"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(obj)
    export_fbx([obj], "SM_DenDau.fbx")


def build_may_ghi_am_evp():
    """May ghi am cassette cam tay (13cm x 8cm x 3cm)."""
    reset_scene()
    parts = []
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 0.015))
    body = bpy.context.active_object
    body.scale = (0.085, 0.135, 0.030)
    assign_material(body, "MAT_Plastic_Black", (0.08, 0.08, 0.09, 1))
    parts.append(body)

    # Cassette window
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0.01, 0.031))
    win = bpy.context.active_object
    win.scale = (0.060, 0.075, 0.004)
    assign_material(win, "MAT_Glass_Dirty", (0.45, 0.45, 0.48, 0.6))
    parts.append(win)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    obj = bpy.context.active_object
    obj.name = "SM_MayGhiAmEVP"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(obj)
    export_fbx([obj], "SM_MayGhiAmEVP.fbx")


def build_manh_an_da():
    """Manh An Da hinh dia tron (3 manh mo cong Mieu Than Ran)."""
    reset_scene()
    bpy.ops.mesh.primitive_cylinder_add(vertices=12, radius=0.07, depth=0.024, location=(0, 0, 0.012))
    seal = bpy.context.active_object
    seal.name = "SM_ManhAnDa"
    assign_material(seal, "MAT_Stone_Mossy", (0.25, 0.28, 0.22, 1))
    smart_uv(seal)
    export_fbx([seal], "SM_ManhAnDa.fbx")


if __name__ == "__main__":
    build_xac_ran_lot()
    build_den_dau()
    build_may_ghi_am_evp()
    build_manh_an_da()
    print("Hoan tat xuat FBX Dao cu Chuong 2 & Cong cu!")
