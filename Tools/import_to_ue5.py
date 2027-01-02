"""
OAN KHIEN — Studio Pipeline Auto-Importer & Material Builder (UE 5.9 Editor)
Chay trong UE 5.9 Editor: Tools -> Execute Python Script... -> Tools/import_to_ue5.py

Tu dong thuc hien 5 cong doan:
1. Tao cay thu muc /Game/OanKhien/{Textures,Materials,Audio,Meshes,Data,Blueprints,UI,Maps,Physics}
2. Import toan bo PNG/JPG, PBR Maps, 25 WAV va FBX
3. Tao 4 Physical Materials (PM_Tile, PM_Wood, PM_RedDirt, PM_WaterPuddle) cho tieng buoc chan
4. Tao 6 Materials hoan chinh (M_GachBong, M_TuongVoi, M_DatDo, M_GoCu, M_ThauNhuaDo, M_SnakeEye_Emissive)
   + 2 Deferred Decals (M_Decal_VetTruon, M_Decal_VachPhan_UV noi MPC UVIntensity!)
5. Tao MPC_OanKhien (UVIntensity, CurseIntensity, FlashbackBlend)
"""
import os
import unreal

PROJECT_ROOT = r"d:\DUANCANHAN\Oan-Khien\UE_Imports"
ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
EDITOR_ASSET_LIB = unreal.EditorAssetLibrary
MAT_LIB = unreal.MaterialEditingLibrary


def ensure_dirs():
    dirs = [
        "/Game/OanKhien/Textures",
        "/Game/OanKhien/Textures/PBR",
        "/Game/OanKhien/Materials",
        "/Game/OanKhien/Physics",
        "/Game/OanKhien/Audio",
        "/Game/OanKhien/Meshes",
        "/Game/OanKhien/Data",
        "/Game/OanKhien/Blueprints",
        "/Game/OanKhien/UI",
        "/Game/OanKhien/Maps",
    ]
    for d in dirs:
        if not EDITOR_ASSET_LIB.does_directory_exist(d):
            EDITOR_ASSET_LIB.make_directory(d)


def import_folder(local_dir, dest_game_path, extensions):
    if not os.path.isdir(local_dir):
        return
    tasks = []
    for fname in os.listdir(local_dir):
        if any(fname.lower().endswith(ext) for ext in extensions):
            task = unreal.AssetImportTask()
            task.filename = os.path.join(local_dir, fname)
            task.destination_path = dest_game_path
            task.automated = True
            task.replace_existing = True
            task.save = True
            tasks.append(task)
    if tasks:
        ASSET_TOOLS.import_asset_tasks(tasks)


def create_mpc():
    mpc_path = "/Game/OanKhien/Materials/MPC_OanKhien"
    if EDITOR_ASSET_LIB.does_asset_exist(mpc_path):
        mpc = EDITOR_ASSET_LIB.load_asset(mpc_path)
    else:
        mpc = ASSET_TOOLS.create_asset("MPC_OanKhien", "/Game/OanKhien/Materials", unreal.MaterialParameterCollection, unreal.MaterialParameterCollectionFactoryNew())
    if mpc:
        params = []
        for pname in ["UVIntensity", "CurseIntensity", "FlashbackBlend"]:
            sp = unreal.CollectionScalarParameter()
            sp.parameter_name = pname
            sp.default_value = 0.0
            params.append(sp)
        mpc.set_editor_property("scalar_parameters", params)
        EDITOR_ASSET_LIB.save_loaded_asset(mpc)
    return mpc


def create_physical_materials():
    specs = [
        ("PM_Tile", unreal.PhysicalSurface.SURFACE_TYPE1, 0.7),
        ("PM_Wood", unreal.PhysicalSurface.SURFACE_TYPE2, 0.8),
        ("PM_RedDirt", unreal.PhysicalSurface.SURFACE_TYPE3, 0.9),
        ("PM_WaterPuddle", unreal.PhysicalSurface.SURFACE_TYPE4, 0.25),
    ]
    created = {}
    for name, stype, fric in specs:
        path = f"/Game/OanKhien/Physics/{name}"
        pm = EDITOR_ASSET_LIB.load_asset(path) if EDITOR_ASSET_LIB.does_asset_exist(path) else ASSET_TOOLS.create_asset(name, "/Game/OanKhien/Physics", unreal.PhysicalMaterial, unreal.PhysicalMaterialFactoryNew())
        if pm:
            pm.set_editor_property("surface_type", stype)
            pm.set_editor_property("friction", fric)
            EDITOR_ASSET_LIB.save_loaded_asset(pm)
            created[name] = pm
    return created


def create_pbr_material(mat_name, tex_prefix, phys_mat=None):
    mat_path = f"/Game/OanKhien/Materials/{mat_name}"
    mat = EDITOR_ASSET_LIB.load_asset(mat_path) if EDITOR_ASSET_LIB.does_asset_exist(mat_path) else ASSET_TOOLS.create_asset(mat_name, "/Game/OanKhien/Materials", unreal.Material, unreal.MaterialFactoryNew())
    if not mat:
        return
    if phys_mat:
        mat.set_editor_property("phys_material", phys_mat)

    albedo = EDITOR_ASSET_LIB.load_asset(f"/Game/OanKhien/Textures/PBR/{tex_prefix}_Albedo")
    normal = EDITOR_ASSET_LIB.load_asset(f"/Game/OanKhien/Textures/PBR/{tex_prefix}_Normal")
    rough = EDITOR_ASSET_LIB.load_asset(f"/Game/OanKhien/Textures/PBR/{tex_prefix}_Roughness")

    MAT_LIB.delete_all_material_expressions(mat)
    if albedo:
        na = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionTextureSample, -380, -200)
        na.texture = albedo
        MAT_LIB.connect_material_property(na, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
    if rough:
        rough.set_editor_property("srgb", False)
        EDITOR_ASSET_LIB.save_loaded_asset(rough)
        nr = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionTextureSample, -380, 60)
        nr.texture = rough
        nr.sampler_type = unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR
        MAT_LIB.connect_material_property(nr, "R", unreal.MaterialProperty.MP_ROUGHNESS)
    if normal:
        normal.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP)
        normal.set_editor_property("srgb", False)
        EDITOR_ASSET_LIB.save_loaded_asset(normal)
        nn = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionTextureSample, -380, 320)
        nn.texture = normal
        nn.sampler_type = unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL
        MAT_LIB.connect_material_property(nn, "RGB", unreal.MaterialProperty.MP_NORMAL)

    MAT_LIB.recompile_material(mat)
    EDITOR_ASSET_LIB.save_loaded_asset(mat)


def create_snake_eye_emissive():
    mat_path = "/Game/OanKhien/Materials/M_SnakeEye_Emissive"
    mat = EDITOR_ASSET_LIB.load_asset(mat_path) if EDITOR_ASSET_LIB.does_asset_exist(mat_path) else ASSET_TOOLS.create_asset("M_SnakeEye_Emissive", "/Game/OanKhien/Materials", unreal.Material, unreal.MaterialFactoryNew())
    tex = EDITOR_ASSET_LIB.load_asset("/Game/OanKhien/Textures/PBR/T_MatRan_PhatSang_Emissive")
    if mat and tex:
        MAT_LIB.delete_all_material_expressions(mat)
        nt = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionTextureSample, -420, 0)
        nt.texture = tex
        nmul = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionMultiply, -180, 40)
        nmul.set_editor_property("const_b", 4.5)
        MAT_LIB.connect_material_expressions(nt, "RGB", nmul, "A")
        MAT_LIB.connect_material_property(nt, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
        MAT_LIB.connect_material_property(nmul, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
        MAT_LIB.recompile_material(mat)
        EDITOR_ASSET_LIB.save_loaded_asset(mat)


def create_uv_decal_material(mat_name, tex_asset_path, mpc):
    mat_path = f"/Game/OanKhien/Materials/{mat_name}"
    mat = EDITOR_ASSET_LIB.load_asset(mat_path) if EDITOR_ASSET_LIB.does_asset_exist(mat_path) else ASSET_TOOLS.create_asset(mat_name, "/Game/OanKhien/Materials", unreal.Material, unreal.MaterialFactoryNew())
    tex = EDITOR_ASSET_LIB.load_asset(tex_asset_path)
    if not (mat and tex):
        return
    mat.set_editor_property("material_domain", unreal.MaterialDomain.MD_DEFERRED_DECAL)
    mat.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
    MAT_LIB.delete_all_material_expressions(mat)
    nt = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionTextureSample, -460, -80)
    nt.texture = tex
    MAT_LIB.connect_material_property(nt, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
    MAT_LIB.connect_material_property(nt, "A", unreal.MaterialProperty.MP_OPACITY)
    if mpc:
        nparam = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionCollectionParameter, -460, 200)
        nparam.set_editor_property("collection", mpc)
        nparam.set_editor_property("parameter_name", "UVIntensity")
        nmul = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionMultiply, -180, 120)
        MAT_LIB.connect_material_expressions(nt, "RGB", nmul, "A")
        MAT_LIB.connect_material_expressions(nparam, "", nmul, "B")
        MAT_LIB.connect_material_property(nmul, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    MAT_LIB.recompile_material(mat)
    EDITOR_ASSET_LIB.save_loaded_asset(mat)


def configure_looping_audio():
    """Bat bLooping = True cho cac file am thanh moi truong / nhac nen / nhip tim."""
    audio_dir = "/Game/OanKhien/Audio"
    for asset_path in EDITOR_ASSET_LIB.list_assets(audio_dir):
        name = asset_path.split("/")[-1].split(".")[0]
        if name.startswith("AMB_") or name.startswith("MUS_") or name.endswith("_Loop"):
            sw = EDITOR_ASSET_LIB.load_asset(asset_path)
            if sw and isinstance(sw, unreal.SoundWave):
                sw.set_editor_property("looping", True)
                EDITOR_ASSET_LIB.save_loaded_asset(sw)


def create_wet_trail_decal():
    """Tao Decal Vet truon uot bong (Roughness = 0.14) cho hanh lang nha & Mieu."""
    mat_path = "/Game/OanKhien/Materials/M_Decal_VetTruon"
    mat = EDITOR_ASSET_LIB.load_asset(mat_path) if EDITOR_ASSET_LIB.does_asset_exist(mat_path) else ASSET_TOOLS.create_asset("M_Decal_VetTruon", "/Game/OanKhien/Materials", unreal.Material, unreal.MaterialFactoryNew())
    tex = EDITOR_ASSET_LIB.load_asset("/Game/OanKhien/Textures/T_Decal_VetTruon_Albedo")
    if not (mat and tex):
        return
    mat.set_editor_property("material_domain", unreal.MaterialDomain.MD_DEFERRED_DECAL)
    mat.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
    MAT_LIB.delete_all_material_expressions(mat)
    nt = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionTextureSample, -420, -60)
    nt.texture = tex
    nrough = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionConstant, -240, 140)
    nrough.set_editor_property("r", 0.14)
    MAT_LIB.connect_material_property(nt, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
    MAT_LIB.connect_material_property(nt, "A", unreal.MaterialProperty.MP_OPACITY)
    MAT_LIB.connect_material_property(nrough, "", unreal.MaterialProperty.MP_ROUGHNESS)
    MAT_LIB.recompile_material(mat)
    EDITOR_ASSET_LIB.save_loaded_asset(mat)


def create_audio_presets():
    """Tao Sound Attenuation SA_Entity_3D (co Occlusion xuyen tuong) va 3 ReverbEffect cho 3 khu vuc."""
    sa_path = "/Game/OanKhien/Audio/SA_Entity_3D"
    sa = EDITOR_ASSET_LIB.load_asset(sa_path) if EDITOR_ASSET_LIB.does_asset_exist(sa_path) else ASSET_TOOLS.create_asset("SA_Entity_3D", "/Game/OanKhien/Audio", unreal.SoundAttenuation, unreal.SoundAttenuationFactory())
    if sa:
        att = sa.get_editor_property("attenuation")
        att.set_editor_property("spatialize", True)
        att.set_editor_property("attenuation_shape", unreal.AttenuationShape.SPHERE)
        att.set_editor_property("attenuation_shape_extents", unreal.Vector(250.0, 0.0, 0.0))
        att.set_editor_property("falloff_distance", 2200.0)
        att.set_editor_property("enable_occlusion", True)
        att.set_editor_property("occlusion_low_pass_filter_frequency", 750.0)
        att.set_editor_property("occlusion_volume_attenuation", 0.35)
        sa.set_editor_property("attenuation", att)
        EDITOR_ASSET_LIB.save_loaded_asset(sa)

    for rev_name, gain, decay in [
        ("RE_IndoorHouse", 0.35, 0.7),
        ("RE_RubberGrove", 0.15, 1.6),
        ("RE_SnakeShrine", 0.75, 2.6),
    ]:
        rp = f"/Game/OanKhien/Audio/{rev_name}"
        rev = EDITOR_ASSET_LIB.load_asset(rp) if EDITOR_ASSET_LIB.does_asset_exist(rp) else ASSET_TOOLS.create_asset(rev_name, "/Game/OanKhien/Audio", unreal.ReverbEffect, unreal.ReverbEffectFactory())
        if rev:
            rev.set_editor_property("gain", gain)
            rev.set_editor_property("decay_time", decay)
            EDITOR_ASSET_LIB.save_loaded_asset(rev)


def main():
    ensure_dirs()
    import_folder(os.path.join(PROJECT_ROOT, "Textures_2D"), "/Game/OanKhien/Textures", (".png", ".jpg"))
    import_folder(os.path.join(PROJECT_ROOT, "Textures_2D", "PBR_Materials"), "/Game/OanKhien/Textures/PBR", (".png",))
    import_folder(os.path.join(PROJECT_ROOT, "Audio_WAV"), "/Game/OanKhien/Audio", (".wav",))
    import_folder(os.path.join(PROJECT_ROOT, "Meshes_FBX"), "/Game/OanKhien/Meshes", (".fbx",))

    configure_looping_audio()

    mpc = create_mpc()
    pms = create_physical_materials()

    for mat_name, prefix, pm_key in [
        ("M_GachBong", "T_GachBong", "PM_Tile"),
        ("M_TuongVoi", "T_TuongVoi", None),
        ("M_DatDo", "T_DatDo", "PM_RedDirt"),
        ("M_GoCu", "T_GoCu", "PM_Wood"),
        ("M_MaiTon", "T_MaiTon", None),
        ("M_ThauNhuaDo", "T_ThauNhuaDo", None),
    ]:
        create_pbr_material(mat_name, prefix, pms.get(pm_key))

    create_snake_eye_emissive()
    create_wet_trail_decal()
    create_uv_decal_material("M_Decal_VachPhan_UV", "/Game/OanKhien/Textures/T_Decal_VachPhan_UV", mpc)
    create_uv_decal_material("M_Decal_BuaThauDo_UV", "/Game/OanKhien/Textures/T_BuaChuDo_UV_C04", mpc)
    create_audio_presets()
    unreal.log("=== HOAN TAT TOAN BO IMPORT + PBR MATERIALS + PHYSICAL MATERIALS + UV DECALS + AUDIO PRESETS + MPC ===")


if __name__ == "__main__":
    main()
