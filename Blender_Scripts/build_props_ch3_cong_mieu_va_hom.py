"""
OAN KHIEN — Blender Python Generator: Cong Da Tam Quan Mieu, An Tho Mieu, Hom Do Le & Khung Thuc The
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


def add_bevel_and_smooth(obj, width=0.008, segments=2):
    bev = obj.modifiers.new(name="Bevel", type="BEVEL")
    bev.width = width
    bev.segments = segments
    bev.limit_method = "ANGLE"
    bpy.context.view_layer.objects.active = obj
    obj.select_set(True)
    bpy.ops.object.shade_smooth()
    obj.select_set(False)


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


def build_an_tho_mieu():
    """An Tho Nghi Le Chinh dien Mieu Than Ran (Rong 1.8m, Sau 0.85m, Cao 1.05m)."""
    reset_scene()
    parts = []
    specs = [
        ((0, 0, 1.00), (1.84, 0.88, 0.10)),
        ((0, 0, 0.50), (1.58, 0.72, 0.90)),
        ((0, 0, 0.08), (1.92, 0.96, 0.16)),
    ]
    for loc, scl in specs:
        bpy.ops.mesh.primitive_cube_add(size=1, location=loc)
        p = bpy.context.active_object
        p.scale = scl
        assign_material(p, "MAT_Stone_Mossy", (0.20, 0.23, 0.19, 1))
        add_bevel_and_smooth(p, 0.012, 2)
        parts.append(p)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    obj = bpy.context.active_object
    obj.name = "SM_AnThoMieu"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(obj)
    export_fbx([obj], "SM_AnThoMieu.fbx")


def build_cong_da_mieu():
    """Cong Da Mieu Than Ran (Rong 3.2m, Cao 3.4m) co 3 khe cam Manh An Da."""
    reset_scene()
    parts = []
    for px in (-1.35, 1.35):
        bpy.ops.mesh.primitive_cube_add(size=1, location=(px, 0, 1.50))
        p = bpy.context.active_object
        p.scale = (0.55, 0.55, 3.0)
        assign_material(p, "MAT_Stone_Mossy", (0.20, 0.23, 0.19, 1))
        add_bevel_and_smooth(p, 0.015, 2)
        parts.append(p)

    # Top curved arch beam
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 3.15))
    beam = bpy.context.active_object
    beam.scale = (3.60, 0.65, 0.48)
    assign_material(beam, "MAT_Stone_Mossy", (0.18, 0.21, 0.17, 1))
    add_bevel_and_smooth(beam, 0.015, 2)
    parts.append(beam)

    # 3 recessed seal sockets on top beam
    for sx in (-0.55, 0.0, 0.55):
        bpy.ops.mesh.primitive_cylinder_add(vertices=12, radius=0.09, depth=0.05, location=(sx, -0.33, 3.15), rotation=(math.pi / 2, 0, 0))
        sock = bpy.context.active_object
        assign_material(sock, "MAT_Brass_Old", (0.55, 0.38, 0.14, 1))
        parts.append(sock)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    obj = bpy.context.active_object
    obj.name = "SM_CongDaMieu"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(obj)
    export_fbx([obj], "SM_CongDaMieu.fbx")


def build_hom_do_le():
    """Hom Go Cu Anti-Softlock dat o Chinh dien Mieu (chua Muoi, Tro, Nhang, Bua du phong)."""
    reset_scene()
    parts = []
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 0.20))
    box = bpy.context.active_object
    box.scale = (0.75, 0.46, 0.40)
    assign_material(box, "MAT_Wood_Aged", (0.18, 0.09, 0.04, 1))
    add_bevel_and_smooth(box, 0.006, 2)
    parts.append(box)

    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, -0.23, 0.28))
    latch = bpy.context.active_object
    latch.scale = (0.12, 0.03, 0.14)
    assign_material(latch, "MAT_Iron_Rusted", (0.22, 0.14, 0.10, 1))
    parts.append(latch)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    obj = bpy.context.active_object
    obj.name = "SM_HomDoLe"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(obj)
    export_fbx([obj], "SM_HomDoLe.fbx")


if __name__ == "__main__":
    build_an_tho_mieu()
    build_cong_da_mieu()
    build_hom_do_le()
    print("Hoan tat xuat FBX Chuong 3 (An Tho, Cong Da, Hom Do Le)!")
