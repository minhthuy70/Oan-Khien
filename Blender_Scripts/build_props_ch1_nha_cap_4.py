"""
OAN KHIEN — Blender Python Generator (Nang Cap Chat Luong Cao): Dao cu Chuong 1
- Co Bevel lam mem canh, Shade Smooth Auto
- Gan san Material Slots de keo vat lieu PBR trong UE5 (MAT_Wood_Aged, MAT_RedPlastic_Wet, MAT_Brass_Old, MAT_Iron_Rusted)
- Tu go co 2 canh cua tach rieng voi khe ho giua de nhin xuyen khi an nap (Ngay 25)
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


def set_origin(obj, loc):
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
    """Chiec Thau Nhua Do chi tiet cao (co vanh mep tron, gờ đáy chống trượt, Pivot đáy tâm)."""
    reset_scene()
    bm = bmesh.new()
    profile = [
        (0.0, 0.0, 0.002),
        (0.165, 0.0, 0.002),
        (0.175, 0.0, 0.0),
        (0.185, 0.0, 0.006),
        (0.245, 0.0, 0.158),
        (0.278, 0.0, 0.175),
        (0.282, 0.0, 0.168),
        (0.274, 0.0, 0.158),
        (0.248, 0.0, 0.154),
        (0.238, 0.0, 0.145),
        (0.170, 0.0, 0.014),
        (0.0, 0.0, 0.014),
    ]
    verts = [bm.verts.new(p) for p in profile]
    for i in range(len(verts) - 1):
        bm.edges.new((verts[i], verts[i + 1]))
    bmesh.ops.spin(
        bm, geom=bm.verts[:] + bm.edges[:],
        cent=(0, 0, 0), axis=(0, 0, 1), angle=math.tau, steps=64,
    )
    bmesh.ops.remove_doubles(bm, verts=bm.verts[:], dist=0.0005)
    mesh = bpy.data.meshes.new("SM_ThauNhuaDo")
    bm.to_mesh(mesh)
    bm.free()
    obj = bpy.data.objects.new("SM_ThauNhuaDo", mesh)
    bpy.context.collection.objects.link(obj)
    assign_material(obj, "MAT_RedPlastic_Wet", (0.72, 0.05, 0.05, 1.0))
    bpy.context.view_layer.objects.active = obj
    obj.select_set(True)
    bpy.ops.object.shade_smooth()
    obj.select_set(False)
    smart_uv(obj)
    export_fbx([obj], "SM_ThauNhuaDo.fbx")


def build_ban_tho_gia_tien():
    """Ban tho go Viet Nam 2 cap + vien cham noi + 2 chan den dong."""
    reset_scene()
    parts = []
    # Main tabletop + carved molding rim + upper tier
    box_specs = [
        ((0, 0, 1.22), (1.44, 0.66, 0.055), "MAT_Wood_Aged", (0.18, 0.09, 0.04, 1)),
        ((0, 0, 1.18), (1.48, 0.70, 0.03), "MAT_Brass_Old", (0.65, 0.45, 0.12, 1)),
        ((0, 0.16, 1.32), (0.95, 0.28, 0.14), "MAT_Wood_Aged", (0.18, 0.09, 0.04, 1)),
        ((0, 0, 0.94), (1.26, 0.54, 0.46), "MAT_Wood_Aged", (0.18, 0.09, 0.04, 1)),
    ]
    for lx in (-0.58, 0.58):
        for ly in (-0.24, 0.24):
            box_specs.append(((lx, ly, 0.36), (0.085, 0.085, 0.72), "MAT_Wood_Aged", (0.18, 0.09, 0.04, 1)))

    for loc, scl, mat_name, rgba in box_specs:
        bpy.ops.mesh.primitive_cube_add(size=1, location=loc)
        p = bpy.context.active_object
        p.scale = scl
        assign_material(p, mat_name, rgba)
        add_bevel_and_smooth(p, 0.005, 2)
        parts.append(p)

    # 2 Brass candle holders on altar
    for cx in (-0.42, 0.42):
        bpy.ops.mesh.primitive_cylinder_add(vertices=20, radius=0.04, depth=0.18, location=(cx, -0.14, 1.34))
        c = bpy.context.active_object
        assign_material(c, "MAT_Brass_Old", (0.65, 0.45, 0.12, 1))
        add_bevel_and_smooth(c, 0.003, 2)
        parts.append(c)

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
    """Canh cua go co o pano noi + tay nam sat ri, Pivot chuan tai ban le (0,0,0)."""
    reset_scene()
    parts = []
    # Main door slab
    bpy.ops.mesh.primitive_cube_add(size=1, location=(0.48, 0.0, 1.05))
    door = bpy.context.active_object
    door.scale = (0.96, 0.045, 2.10)
    assign_material(door, "MAT_Wood_Aged", (0.20, 0.11, 0.05, 1))
    add_bevel_and_smooth(door, 0.003, 2)
    parts.append(door)
    # Recessed decorative panels
    for pz in (0.52, 1.52):
        bpy.ops.mesh.primitive_cube_add(size=1, location=(0.48, 0.0, pz))
        panel = bpy.context.active_object
        panel.scale = (0.66, 0.056, 0.72)
        assign_material(panel, "MAT_Wood_Aged", (0.16, 0.08, 0.04, 1))
        add_bevel_and_smooth(panel, 0.004, 2)
        parts.append(panel)
    # Rusted iron handle
    bpy.ops.mesh.primitive_cylinder_add(radius=0.014, depth=0.14, location=(0.86, 0.0, 1.02), rotation=(math.pi / 2, 0, 0))
    handle = bpy.context.active_object
    assign_material(handle, "MAT_Iron_Rusted", (0.22, 0.14, 0.10, 1))
    parts.append(handle)

    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    obj = bpy.context.active_object
    obj.name = "SM_CuaGo"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    set_origin(obj, (0, 0, 0))
    smart_uv(obj)
    export_fbx([obj], "SM_CuaGo.fbx")


def build_tu_go_nap():
    """
    Tu go an nap tach 3 phan:
    - SM_TuGoNap_Body (Than tu rong ben trong)
    - SM_TuGoNap_DoorL / SM_TuGoNap_DoorR (2 canh cua co khe ho 1.5cm o giua de nhin xuyen!)
    """
    reset_scene()
    parts = []
    specs = [
        ((0, 0.30, 1.0), (1.10, 0.04, 2.0)),
        ((-0.53, 0, 1.0), (0.04, 0.64, 2.0)),
        ((0.53, 0, 1.0), (0.04, 0.64, 2.0)),
        ((0, 0, 1.98), (1.12, 0.66, 0.05)),
        ((0, 0, 0.04), (1.12, 0.66, 0.08)),
    ]
    for loc, scl in specs:
        bpy.ops.mesh.primitive_cube_add(size=1, location=loc)
        p = bpy.context.active_object
        p.scale = scl
        assign_material(p, "MAT_Wood_Aged", (0.20, 0.10, 0.05, 1))
        add_bevel_and_smooth(p, 0.004, 2)
        parts.append(p)
    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    body = bpy.context.active_object
    body.name = "SM_TuGoNap_Body"
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    smart_uv(body)
    export_fbx([body], "SM_TuGoNap_Body.fbx")

    # Left & Right louvered doors (1.5cm peek slit between them!)
    for side, cx, pivot_x, fname in [
        ("L", -0.26, -0.51, "SM_TuGoNap_DoorL.fbx"),
        ("R", 0.26, 0.51, "SM_TuGoNap_DoorR.fbx"),
    ]:
        reset_scene()
        bpy.ops.mesh.primitive_cube_add(size=1, location=(cx, -0.31, 1.01))
        d = bpy.context.active_object
        d.name = f"SM_TuGoNap_Door{side}"
        d.scale = (0.495, 0.025, 1.88)  # 0.495*2 = 0.99m -> 2cm peek gap!
        assign_material(d, "MAT_Wood_Aged", (0.22, 0.12, 0.06, 1))
        add_bevel_and_smooth(d, 0.003, 2)
        bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
        set_origin(d, (pivot_x, -0.31, 0.0))
        smart_uv(d)
        export_fbx([d], fname)


if __name__ == "__main__":
    build_thau_nhua_do()
    build_ban_tho_gia_tien()
    build_cua_go_pivot()
    build_tu_go_nap()
    print("Hoan tat xuat FBX Chuong 1 (Ban Nang Cap)!")
