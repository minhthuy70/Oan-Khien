"""
OAN KHIEN — Script Tu Dong Import & Tao Vat Lieu PBR + MPC Trong UE 5.9 Editor (1 Click)
Cach chay trong UE 5.9 Editor:
1. Edit -> Plugins -> tim "Python Editor Script Plugin" -> Tick Enable -> Restart Editor.
2. Tools -> Execute Python Script... -> chon file nay (Tools/import_to_ue5.py).

Tu dong lam sach 4 viec:
1. Tao cay thu muc /Game/OanKhien/{Textures,Materials,Audio,Meshes,Data,Blueprints,UI,Maps}
2. Import toan bo Texture PNG/JPG, PBR Maps, 25 file WAV va FBX (neu co)
3. Tu dong tao 4 PBR Materials hoan chinh (M_GachBong, M_TuongVoi, M_DatDo, M_GoCu) noi san Albedo/Normal/Roughness
4. Tu dong tao Material Parameter Collection (MPC_OanKhien) voi UVIntensity, CurseIntensity, FlashbackBlend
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
        unreal.log_warning(f"Bo qua thu muc chua ton tai: {local_dir}")
        return
    tasks = []
    for fname in os.listdir(local_dir):
        if any(fname.lower().endswith(ext) for ext in extensions):
            full_path = os.path.join(local_dir, fname)
            task = unreal.AssetImportTask()
            task.filename = full_path
            task.destination_path = dest_game_path
            task.automated = True
            task.replace_existing = True
            task.save = True
            tasks.append(task)
    if tasks:
        ASSET_TOOLS.import_asset_tasks(tasks)
        unreal.log(f"Da import {len(tasks)} file vao {dest_game_path}")


def create_pbr_material(mat_name, tex_prefix):
    """Tao Material PBR va noi tu dong Albedo -> BaseColor, Normal -> Normal, Roughness -> Roughness."""
    mat_path = f"/Game/OanKhien/Materials/{mat_name}"
    if EDITOR_ASSET_LIB.does_asset_exist(mat_path):
        mat = EDITOR_ASSET_LIB.load_asset(mat_path)
    else:
        mat = ASSET_TOOLS.create_asset(mat_name, "/Game/OanKhien/Materials", unreal.Material, unreal.MaterialFactoryNew())

    if not mat:
        return

    albedo = EDITOR_ASSET_LIB.load_asset(f"/Game/OanKhien/Textures/PBR/{tex_prefix}_Albedo")
    normal = EDITOR_ASSET_LIB.load_asset(f"/Game/OanKhien/Textures/PBR/{tex_prefix}_Normal")
    rough = EDITOR_ASSET_LIB.load_asset(f"/Game/OanKhien/Textures/PBR/{tex_prefix}_Roughness")

    MAT_LIB.delete_all_material_expressions(mat)

    if albedo:
        node_a = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionTextureSample, -380, -200)
        node_a.texture = albedo
        MAT_LIB.connect_material_property(node_a, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)

    if rough:
        # Roughness map must be Linear (sRGB off)
        rough.set_editor_property("srgb", False)
        EDITOR_ASSET_LIB.save_loaded_asset(rough)
        node_r = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionTextureSample, -380, 60)
        node_r.texture = rough
        node_r.sampler_type = unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR
        MAT_LIB.connect_material_property(node_r, "R", unreal.MaterialProperty.MP_ROUGHNESS)

    if normal:
        normal.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP)
        normal.set_editor_property("srgb", False)
        EDITOR_ASSET_LIB.save_loaded_asset(normal)
        node_n = MAT_LIB.create_material_expression(mat, unreal.MaterialExpressionTextureSample, -380, 320)
        node_n.texture = normal
        node_n.sampler_type = unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL
        MAT_LIB.connect_material_property(node_n, "RGB", unreal.MaterialProperty.MP_NORMAL)

    MAT_LIB.recompile_material(mat)
    EDITOR_ASSET_LIB.save_loaded_asset(mat)
    unreal.log(f"Da tao xong PBR Material: {mat_path}")


def create_mpc():
    """Tao MPC_OanKhien chua UVIntensity, CurseIntensity, FlashbackBlend."""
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
        unreal.log("Da tao xong MPC_OanKhien")


def main():
    ensure_dirs()
    import_folder(os.path.join(PROJECT_ROOT, "Textures_2D"), "/Game/OanKhien/Textures", (".png", ".jpg"))
    import_folder(os.path.join(PROJECT_ROOT, "Textures_2D", "PBR_Materials"), "/Game/OanKhien/Textures/PBR", (".png",))
    import_folder(os.path.join(PROJECT_ROOT, "Audio_WAV"), "/Game/OanKhien/Audio", (".wav",))
    import_folder(os.path.join(PROJECT_ROOT, "Meshes_FBX"), "/Game/OanKhien/Meshes", (".fbx",))

    for mat_name, prefix in [
        ("M_GachBong", "T_GachBong"),
        ("M_TuongVoi", "T_TuongVoi"),
        ("M_DatDo", "T_DatDo"),
        ("M_GoCu", "T_GoCu"),
    ]:
        create_pbr_material(mat_name, prefix)

    create_mpc()
    unreal.log("=== HOAN TAT TOAN BO IMPORT + TAO MATERIAL PBR + MPC OAN KHIEN ===")


if __name__ == "__main__":
    main()
