"""
OAN KHIEN — Blender Python Generator: Do sinh hoat Viet Nam thap nien 90 (Ngay 78 & 80)
- SM_CuaXepSat (Cua xep sat dan cheo dac trung nha Viet Nam)
- SM_PhichNuoc (Phich nuoc Rang Dong co quai cam & nap)
- SM_QuatBanCu (Quat ban cu co de bam, long quat & 3 canh)
- SM_LichTreoTuong (Tam bia lich treo tuong gan T_LichTreoTuong_199x)
"""
import os
import math
import bpy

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


def build_cua_xep_sat():
    """Cua xep sat nha Viet Nam (Rong 1.0m, Cao 2.1m) voi nan cheo hinh thoi."""
    reset_scene()
    parts = []
    # Vertical U-bars
    for vx in [0.05, 0.28, 0.50, 0.72, 0.95]:
        bpy.ops.mesh.primitive_cube_add(size=1, location=(vx, 0, 1.05))
        b = bpy.context.active_object
        b.scale = (0.032, 0.035, 2.10)
        assign_material(b, "MAT_Iron_Rusted", (0.16, 0.26, 0.24, 1))
        parts.append(b)
    # Crossed diagonal scissor bars
    for cz in [0.55, 1.15, 1.75]:
        for angle in [38, -38]:
            bpy.ops.mesh.primitive_cube_add(size=1, location=(0.50, 0, cz), rotation=(0, math.radians(angle), 0))
            d = bpy.context.active_object
            d.scale = (1.12, 0.014, 0.022)
            assign_material(d, "MAT_Iron_Rusted", (0.20, 0.14, 0.10, 1))
            parts.append(d)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    obj = bpy.context.active_object
    obj.name = "SM_CuaXepSat"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(obj)
    export_fbx([obj], "SM_CuaXepSat.fbx")


def build_phich_nuoc():
    """Phich nuoc Rang Dong co than tru, co thu, nap nhua do & quai cam."""
    reset_scene()
    parts = []
    bpy.ops.mesh.primitive_cylinder_add(vertices=24, radius=0.075, depth=0.30, location=(0, 0, 0.15))
    body = bpy.context.active_object
    assign_material(body, "MAT_Iron_Rusted", (0.65, 0.14, 0.12, 1))
    parts.append(body)

    bpy.ops.mesh.primitive_cylinder_add(vertices=24, radius=0.055, depth=0.07, location=(0, 0, 0.335))
    cap = bpy.context.active_object
    assign_material(cap, "MAT_Plastic_Black", (0.12, 0.12, 0.12, 1))
    parts.append(cap)

    bpy.ops.mesh.primitive_cube_add(size=1, location=(0.095, 0, 0.20))
    handle = bpy.context.active_object
    handle.scale = (0.045, 0.022, 0.16)
    assign_material(handle, "MAT_Plastic_Black", (0.12, 0.12, 0.12, 1))
    parts.append(handle)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    obj = bpy.context.active_object
    obj.name = "SM_PhichNuoc"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(obj)
    export_fbx([obj], "SM_PhichNuoc.fbx")


def build_quat_ban_cu():
    """Quat ban cu (de bam nut, tru dung, long quat tron)."""
    reset_scene()
    parts = []
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 0.03))
    base = bpy.context.active_object
    base.scale = (0.22, 0.26, 0.06)
    assign_material(base, "MAT_Plastic_Black", (0.18, 0.22, 0.20, 1))
    parts.append(base)

    bpy.ops.mesh.primitive_cylinder_add(vertices=16, radius=0.025, depth=0.34, location=(0, 0.05, 0.21))
    stem = bpy.context.active_object
    assign_material(stem, "MAT_Iron_Rusted", (0.25, 0.25, 0.25, 1))
    parts.append(stem)

    bpy.ops.mesh.primitive_torus_add(major_radius=0.17, minor_radius=0.012, location=(0, -0.02, 0.39), rotation=(math.pi / 2, 0, 0))
    cage = bpy.context.active_object
    assign_material(cage, "MAT_Iron_Rusted", (0.45, 0.45, 0.45, 1))
    parts.append(cage)

    bpy.ops.mesh.primitive_cylinder_add(vertices=20, radius=0.055, depth=0.14, location=(0, 0.03, 0.39), rotation=(math.pi / 2, 0, 0))
    motor = bpy.context.active_object
    assign_material(motor, "MAT_Plastic_Black", (0.18, 0.22, 0.20, 1))
    parts.append(motor)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    obj = bpy.context.active_object
    obj.name = "SM_QuatBanCu"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(obj)
    export_fbx([obj], "SM_QuatBanCu.fbx")


def build_lich_treo_tuong():
    """Tam bia lich treo tuong (28cm x 42cm) gan T_LichTreoTuong_199x."""
    reset_scene()
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 0))
    cal = bpy.context.active_object
    cal.name = "SM_LichTreoTuong"
    cal.scale = (0.28, 0.015, 0.40)
    assign_material(cal, "MAT_Calendar_Paper", (0.85, 0.80, 0.72, 1))
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(cal)
    export_fbx([cal], "SM_LichTreoTuong.fbx")


if __name__ == "__main__":
    build_cua_xep_sat()
    build_phich_nuoc()
    build_quat_ban_cu()
    build_lich_treo_tuong()
    print("Hoan tat xuat FBX Do sinh hoat 90s!")
