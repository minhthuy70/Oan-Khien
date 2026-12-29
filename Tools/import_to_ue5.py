"""
OAN KHIEN — Script Tu Dong Import Toan Bo Assets Vao Unreal Engine 5 Editor (1 Click)
Cach chay trong UE 5.9 Editor:
1. Bat Plugin: Edit -> Plugins -> tim "Python Editor Script Plugin" -> Tick Enable -> Restart Editor.
2. Chon menu: Tools -> Execute Python Script... -> chon file nay (Tools/import_to_ue5.py).
Script se tu dong:
- Tao cay thu muc chuan: /Game/OanKhien/{Textures,PBR_Materials,Audio,Meshes,Data}
- Import toan bo anh PNG, PBR maps, file am thanh WAV va FBX (neu co) vao dung thu muc!
"""
import os
import unreal

PROJECT_ROOT = r"d:\DUANCANHAN\Oan-Khien\UE_Imports"
ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
EDITOR_ASSET_LIB = unreal.EditorAssetLibrary


def ensure_dirs():
    dirs = [
        "/Game/OanKhien/Textures",
        "/Game/OanKhien/Textures/PBR",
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


def main():
    ensure_dirs()
    import_folder(os.path.join(PROJECT_ROOT, "Textures_2D"), "/Game/OanKhien/Textures", (".png", ".jpg"))
    import_folder(os.path.join(PROJECT_ROOT, "Textures_2D", "PBR_Materials"), "/Game/OanKhien/Textures/PBR", (".png",))
    import_folder(os.path.join(PROJECT_ROOT, "Audio_WAV"), "/Game/OanKhien/Audio", (".wav",))
    import_folder(os.path.join(PROJECT_ROOT, "Meshes_FBX"), "/Game/OanKhien/Meshes", (".fbx",))
    unreal.log("=== HOAN TAT IMPORT TOAN BO TAI NGUYEN OAN KHIEN VAO UE5 ===")


if __name__ == "__main__":
    main()
