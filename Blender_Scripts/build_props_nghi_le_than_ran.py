"""
OAN KHIEN — Blender Python Generator: Dao cu Nghi le & Mieu Than Ran (Chuong 2-3)
Xuat cac file .fbx ra UE_Imports/Meshes_FBX/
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
    """Guong Bat Quai hinh bat giac (8 canh) kich thuoc cam tay ~0.18m."""
    reset_scene()
    bpy.ops.mesh.primitive_cylinder_add(vertices=8, radius=0.095, depth=0.018, location=(0, 0, 0))
    frame = bpy.context.active_object
    frame.name = "SM_GuongBatQuai"
    bpy.ops.mesh.primitive_cylinder_add(vertices=24, radius=0.052, depth=0.022, location=(0, 0, 0.001))
    mirror = bpy.context.active_object
    bpy.ops.object.select_all(action="DESELECT")
    frame.select_set(True)
    mirror.select_set(True)
    bpy.context.view_layer.objects.active = frame
    bpy.ops.object.join()
    bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
    smart_uv(frame)
    export_fbx([frame], "SM_GuongBatQuai.fbx")


def build_tuong_than_ran():
    """
    Tuong Than Ran da tach 2 phan:
    - SM_TuongThanRan_Base (Be da + than cuon)
    - SM_TuongThanRan_Head (Dau ran tach rieng co Pivot o co de Blueprint xoay theo Luat 7!)
    """
    reset_scene()
    # Base pedestal + coiled body
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0, 0.35))
    pedestal = bpy.context.active_object
    pedestal.scale = (1.1, 1.1, 0.70)

    bpy.ops.mesh.primitive_torus_add(major_radius=0.38, minor_radius=0.14, location=(0, 0, 0.82))
    coil1 = bpy.context.active_object
    bpy.ops.mesh.primitive_torus_add(major_radius=0.28, minor_radius=0.12, location=(0, 0, 1.04))
    coil2 = bpy.context.active_object
    bpy.ops.mesh.primitive_cylinder_add(radius=0.11, depth=0.65, location=(0, 0.06, 1.38))
    neck = bpy.context.active_object

    bpy.ops.object.select_all(action="DESELECT")
    for p in (pedestal, coil1, coil2, neck):
        p.select_set(True)
    bpy.context.view_layer.objects.active = pedestal
    bpy.ops.object.join()
    base_obj = bpy.context.active_object
    base_obj.name = "SM_TuongThanRan_Base"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(base_obj)
    export_fbx([base_obj], "SM_TuongThanRan_Base.fbx")

    # Separate Head with origin at neck pivot (0, 0.06, 1.70)
    reset_scene()
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, -0.10, 0.08))
    head = bpy.context.active_object
    head.name = "SM_TuongThanRan_Head"
    head.scale = (0.34, 0.44, 0.24)
    # Cobra hood wings
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0, 0.05, 0.0))
    hood = bpy.context.active_object
    hood.scale = (0.58, 0.10, 0.36)
    bpy.ops.object.select_all(action="DESELECT")
    head.select_set(True)
    hood.select_set(True)
    bpy.context.view_layer.objects.active = head
    bpy.ops.object.join()
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(head)
    export_fbx([head], "SM_TuongThanRan_Head.fbx")


def build_lu_huong_va_nen_da():
    """Lu huong da + Chan nen da cho An tho Mieu."""
    reset_scene()
    bpy.ops.mesh.primitive_cylinder_add(vertices=20, radius=0.14, depth=0.18, location=(0, 0, 0.09))
    censer = bpy.context.active_object
    censer.name = "SM_LuHuongDa"
    smart_uv(censer)
    export_fbx([censer], "SM_LuHuongDa.fbx")

    reset_scene()
    bpy.ops.mesh.primitive_cylinder_add(vertices=12, radius=0.06, depth=0.22, location=(0, 0, 0.11))
    candle = bpy.context.active_object
    candle.name = "SM_ChanNenDa"
    smart_uv(candle)
    export_fbx([candle], "SM_ChanNenDa.fbx")


def build_lo_thao_duoc():
    """Lo thuy tinh thao duoc (C10 / C14) dung cho Inspect Mode 360."""
    reset_scene()
    bpy.ops.mesh.primitive_cylinder_add(vertices=24, radius=0.032, depth=0.095, location=(0, 0, 0.0475))
    bottle = bpy.context.active_object
    bottle.name = "SM_LoThaoDuoc"
    bpy.ops.mesh.primitive_cylinder_add(vertices=16, radius=0.022, depth=0.025, location=(0, 0, 0.105))
    cork = bpy.context.active_object
    bpy.ops.object.select_all(action="DESELECT")
    bottle.select_set(True)
    cork.select_set(True)
    bpy.context.view_layer.objects.active = bottle
    bpy.ops.object.join()
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(bottle)
    export_fbx([bottle], "SM_LoThaoDuoc.fbx")


if __name__ == "__main__":
    build_guong_bat_quai()
    build_tuong_than_ran()
    build_lu_huong_va_nen_da()
    build_lo_thao_duoc()
    print("Hoan tat xuat FBX Nghi le & Mieu Than Ran!")
