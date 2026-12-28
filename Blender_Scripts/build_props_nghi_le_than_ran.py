"""
OAN KHIEN — Blender Python Generator (Nang Cap Chat Luong Cao): Nghi le & Mieu Than Ran
- Tach rieng Slot vat lieu cho kinh guong (MAT_Mirror_Glass), da reu (MAT_Stone_Mossy), mat ran phat sang (MAT_SnakeEye_Emissive)
- Dau Tuong Than Ran co mang ho mang banh, 2 rang nanh va hoc mat ro net, Pivot o co de xoay Luat 7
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


def add_bevel_and_smooth(obj, width=0.004, segments=2):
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


def build_guong_bat_quai():
    """Guong Bat Quai bat giac tach Slot go khung & kinh phan chieu."""
    reset_scene()
    bpy.ops.mesh.primitive_cylinder_add(vertices=8, radius=0.095, depth=0.018, location=(0, 0, 0))
    frame = bpy.context.active_object
    assign_material(frame, "MAT_Wood_Aged", (0.22, 0.10, 0.04, 1))
    add_bevel_and_smooth(frame, 0.002, 2)

    bpy.ops.mesh.primitive_cylinder_add(vertices=32, radius=0.052, depth=0.021, location=(0, 0, 0.001))
    mirror = bpy.context.active_object
    assign_material(mirror, "MAT_Mirror_Glass", (0.75, 0.82, 0.88, 1))

    bpy.ops.object.select_all(action="DESELECT")
    frame.select_set(True)
    mirror.select_set(True)
    bpy.context.view_layer.objects.active = frame
    bpy.ops.object.join()
    frame.name = "SM_GuongBatQuai"
    bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
    smart_uv(frame)
    export_fbx([frame], "SM_GuongBatQuai.fbx")


def build_tuong_than_ran():
    """Tuong Than Ran da reu chi tiet cao + Dau tach rieng co 2 rang nanh & 2 mat phat sang."""
    reset_scene()
    parts = []
    # Stepped stone pedestal
    for loc, scl in [((0, 0, 0.15), (1.25, 1.25, 0.30)), ((0, 0, 0.45), (1.02, 1.02, 0.30))]:
        bpy.ops.mesh.primitive_cube_add(size=1, location=loc)
        p = bpy.context.active_object
        p.scale = scl
        assign_material(p, "MAT_Stone_Mossy", (0.22, 0.25, 0.20, 1))
        add_bevel_and_smooth(p, 0.015, 2)
        parts.append(p)

    # Coiled serpent body
    for maj, minr, z in [(0.40, 0.145, 0.74), (0.31, 0.125, 0.96), (0.21, 0.105, 1.15)]:
        bpy.ops.mesh.primitive_torus_add(major_radius=maj, minor_radius=minr, major_segments=36, minor_segments=16, location=(0, 0, z))
        c = bpy.context.active_object
        assign_material(c, "MAT_Stone_Mossy", (0.20, 0.24, 0.18, 1))
        bpy.context.view_layer.objects.active = c
        bpy.ops.object.shade_smooth()
        parts.append(c)

    bpy.ops.mesh.primitive_cylinder_add(vertices=24, radius=0.105, depth=0.58, location=(0, 0.06, 1.44))
    neck = bpy.context.active_object
    assign_material(neck, "MAT_Stone_Mossy", (0.20, 0.24, 0.18, 1))
    bpy.context.view_layer.objects.active = neck
    bpy.ops.object.shade_smooth()
    parts.append(neck)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    base_obj = bpy.context.active_object
    base_obj.name = "SM_TuongThanRan_Base"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(base_obj)
    export_fbx([base_obj], "SM_TuongThanRan_Base.fbx")

    # Cobra Head with open jaw, 2 fangs, and glowing eye sockets (origin at neck pivot 0,0,0)
    reset_scene()
    hparts = []
    # Upper snout + cobra hood
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, -0.14, 0.10))
    snout = bpy.context.active_object
    snout.scale = (0.30, 0.42, 0.15)
    assign_material(snout, "MAT_Stone_Mossy", (0.20, 0.24, 0.18, 1))
    add_bevel_and_smooth(snout, 0.015, 2)
    hparts.append(snout)

    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, -0.12, -0.04), rotation=(math.radians(22), 0, 0))
    jaw = bpy.context.active_object
    jaw.scale = (0.26, 0.36, 0.08)
    assign_material(jaw, "MAT_Stone_Mossy", (0.20, 0.24, 0.18, 1))
    add_bevel_and_smooth(jaw, 0.01, 2)
    hparts.append(jaw)

    bpy.ops.mesh.primitive_cylinder_add(vertices=16, radius=0.34, depth=0.07, location=(0, 0.04, 0.02), rotation=(math.radians(78), 0, 0))
    hood = bpy.context.active_object
    hood.scale = (1.15, 0.85, 1.0)
    assign_material(hood, "MAT_Stone_Mossy", (0.20, 0.24, 0.18, 1))
    add_bevel_and_smooth(hood, 0.01, 2)
    hparts.append(hood)

    # 2 Fangs
    for fx in (-0.08, 0.08):
        bpy.ops.mesh.primitive_cone_add(vertices=10, radius1=0.018, depth=0.09, location=(fx, -0.31, 0.02), rotation=(math.pi, 0, 0))
        fang = bpy.context.active_object
        assign_material(fang, "MAT_Stone_Mossy", (0.55, 0.55, 0.50, 1))
        hparts.append(fang)

    # 2 Glowing Eyes (Separate Material Slot MAT_SnakeEye_Emissive)
    for ex in (-0.11, 0.11):
        bpy.ops.mesh.primitive_uv_sphere_add(segments=14, ring_count=10, radius=0.032, location=(ex, -0.25, 0.14))
        eye = bpy.context.active_object
        assign_material(eye, "MAT_SnakeEye_Emissive", (0.95, 0.08, 0.08, 1))
        hparts.append(eye)

    bpy.ops.object.select_all(action="DESELECT")
    for p in hparts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = hparts[0]
    bpy.ops.object.join()
    head_obj = bpy.context.active_object
    head_obj.name = "SM_TuongThanRan_Head"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(head_obj)
    export_fbx([head_obj], "SM_TuongThanRan_Head.fbx")


def build_lu_huong_va_nen_da():
    """Lu huong dong/da & Chan nen co bat dia sang trong."""
    reset_scene()
    bpy.ops.mesh.primitive_uv_sphere_add(segments=24, ring_count=16, radius=0.14, location=(0, 0, 0.12))
    censer = bpy.context.active_object
    censer.scale = (1.0, 1.0, 0.65)
    assign_material(censer, "MAT_Brass_Old", (0.55, 0.38, 0.14, 1))
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    censer.name = "SM_LuHuongDa"
    smart_uv(censer)
    export_fbx([censer], "SM_LuHuongDa.fbx")

    reset_scene()
    bpy.ops.mesh.primitive_cylinder_add(vertices=16, radius=0.065, depth=0.04, location=(0, 0, 0.02))
    b = bpy.context.active_object
    bpy.ops.mesh.primitive_cylinder_add(vertices=16, radius=0.028, depth=0.18, location=(0, 0, 0.13))
    s = bpy.context.active_object
    bpy.ops.object.select_all(action="DESELECT")
    b.select_set(True)
    s.select_set(True)
    bpy.context.view_layer.objects.active = b
    bpy.ops.object.join()
    b.name = "SM_ChanNenDa"
    assign_material(b, "MAT_Stone_Mossy", (0.25, 0.25, 0.24, 1))
    add_bevel_and_smooth(b, 0.003, 2)
    smart_uv(b)
    export_fbx([b], "SM_ChanNenDa.fbx")


def build_lo_thao_duoc():
    """Lo thuy tinh thao duoc (C10/C14) tach Slot thuy tinh & nut ban."""
    reset_scene()
    bpy.ops.mesh.primitive_cylinder_add(vertices=28, radius=0.032, depth=0.095, location=(0, 0, 0.0475))
    bottle = bpy.context.active_object
    assign_material(bottle, "MAT_Glass_Dirty", (0.55, 0.72, 0.65, 0.6))
    add_bevel_and_smooth(bottle, 0.002, 2)

    bpy.ops.mesh.primitive_cylinder_add(vertices=20, radius=0.020, depth=0.028, location=(0, 0, 0.105))
    cork = bpy.context.active_object
    assign_material(cork, "MAT_Wood_Aged", (0.35, 0.22, 0.10, 1))

    bpy.ops.object.select_all(action="DESELECT")
    bottle.select_set(True)
    cork.select_set(True)
    bpy.context.view_layer.objects.active = bottle
    bpy.ops.object.join()
    bottle.name = "SM_LoThaoDuoc"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(bottle)
    export_fbx([bottle], "SM_LoThaoDuoc.fbx")


if __name__ == "__main__":
    build_guong_bat_quai()
    build_tuong_than_ran()
    build_lu_huong_va_nen_da()
    build_lo_thao_duoc()
    print("Hoan tat xuat FBX Nghi le & Mieu Than Ran (Ban Nang Cap)!")
