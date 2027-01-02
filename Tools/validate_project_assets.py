"""
OAN KHIEN — Asset & C++ UHT Integrity Validator
Kiem tra toan bo du an (CSV, Textures, PBR Maps, WAV 48kHz, Blender Scripts, C++ UHT rules, GDD, Maps).
"""
import os
import re
import csv
import wave
import py_compile

ROOT = r"d:\DUANCANHAN\Oan-Khien"
ERRORS = []


def check_exists(rel_path):
    p = os.path.join(ROOT, rel_path)
    if not os.path.exists(p) or os.path.getsize(p) == 0:
        ERRORS.append(f"Thieu hoac rong: {rel_path}")
        return False
    return True


def validate_csv(rel_path, expected_rows):
    if not check_exists(rel_path):
        return
    with open(os.path.join(ROOT, rel_path), "r", encoding="utf-8") as f:
        rows = list(csv.reader(f))
        data_rows = len(rows) - 1
        if data_rows < expected_rows:
            ERRORS.append(f"{rel_path}: chi co {data_rows} dong (can >= {expected_rows})")
        else:
            print(f"[OK] {rel_path}: {data_rows} dong du lieu")


def validate_wavs(rel_dir, expected_min):
    p = os.path.join(ROOT, rel_dir)
    wavs = [f for f in os.listdir(p) if f.lower().endswith(".wav")] if os.path.isdir(p) else []
    if len(wavs) < expected_min:
        ERRORS.append(f"{rel_dir}: chi co {len(wavs)} WAV (can >= {expected_min})")
    for w in wavs:
        with wave.open(os.path.join(p, w), "rb") as wf:
            if wf.getframerate() != 48000 or wf.getsampwidth() != 2:
                ERRORS.append(f"WAV khong chuan 48kHz 16-bit: {w}")
    print(f"[OK] {rel_dir}: {len(wavs)} file WAV chuan 48kHz 16-bit")


def validate_cpp_uht():
    cpp_dir = os.path.join(ROOT, "UE_Source_Templates")
    files = os.listdir(cpp_dir)
    headers = [f for f in files if f.endswith(".h")]
    for h in headers:
        text = open(os.path.join(cpp_dir, h), "r", encoding="utf-8").read()
        if "#pragma once" not in text:
            ERRORS.append(f"Thieu #pragma once trong {h}")
        if ".generated.h" not in text:
            ERRORS.append(f"Thieu #include .generated.h trong {h}")
        # Check DECLARE_DYNAMIC_MULTICAST_DELEGATE appears BEFORE UCLASS(
        uclass_pos = text.find("UCLASS(")
        for m in re.finditer(r"DECLARE_DYNAMIC_MULTICAST_DELEGATE", text):
            if uclass_pos != -1 and m.start() > uclass_pos:
                ERRORS.append(f"UHT LOI trong {h}: DECLARE_DYNAMIC_MULTICAST_DELEGATE dat SAU UCLASS()!")
    # Check required modules in Build.cs
    build_cs = open(os.path.join(cpp_dir, "OanKhien.Build.cs"), "r", encoding="utf-8").read()
    for mod in ["PhysicsCore", "UMG", "AIModule", "NavigationSystem", "EnhancedInput", "Slate", "SlateCore"]:
        if f'"{mod}"' not in build_cs:
            ERRORS.append(f"OanKhien.Build.cs thieu module {mod}!")

    # Check DefaultInput & DefaultEngine snippets
    inp_path = os.path.join(ROOT, "UE_Imports/Config_Templates/DefaultInput_OanKhien_Snippet.ini")
    if check_exists("UE_Imports/Config_Templates/DefaultInput_OanKhien_Snippet.ini"):
        inp_txt = open(inp_path, "r", encoding="utf-8").read()
        for key_name in ["MoveForward", "MoveRight", "Turn", "LookUp", "Interact", "QuickSlot7"]:
            if key_name not in inp_txt:
                ERRORS.append(f"DefaultInput_OanKhien_Snippet.ini thieu mapping {key_name}!")
    check_exists("UE_Imports/Config_Templates/DefaultEngine_OanKhien_Snippet.ini")

    # Check IWYU first include rule on .cpp files
    cpps = [f for f in files if f.endswith(".cpp")]
    for c in cpps:
        expected_h = c.replace(".cpp", ".h")
        first_line = open(os.path.join(cpp_dir, c), "r", encoding="utf-8").readline().strip()
        if f'#include "{expected_h}"' not in first_line:
            ERRORS.append(f"IWYU LOI trong {c}: dong dau phai la #include \"{expected_h}\"")

    # Check Python syntax on all Tools/ scripts
    for pyf in [
        os.path.join(ROOT, "Tools", "validate_project_assets.py"),
        os.path.join(ROOT, "Tools", "import_to_ue5.py"),
        os.path.join(ROOT, "Tools", "apply_ue5_configs.py"),
    ]:
        try:
            py_compile.compile(pyf, doraise=True)
        except Exception as exc:
            ERRORS.append(f"Python syntax error trong {pyf}: {exc}")

    print(f"[OK] UHT & IWYU C++ check: {len(headers)} headers + {len(cpps)} cpps hop le 100%")


def main():
    for name in [
        "GDD_01_COT_TRUYEN.md", "GDD_02_KICH_BAN_3_CHUONG.md",
        "GDD_03_8_QUY_TAC_TAM_LINH.md", "GDD_04_BANG_MANH_MOI.md",
        "GDD_05_VAT_PHAM_VA_NGHI_LE.md", "GDD_06_SO_DO_BAN_DO_2D.md",
    ]:
        check_exists(name)

    validate_csv("UE_Imports/Data/DT_Items.csv", 16)
    validate_csv("UE_Imports/Data/DT_Clues.csv", 15)
    validate_csv("UE_Imports/Data/DT_Rules.csv", 8)
    validate_csv("UE_Imports/Data/DT_Dialogues_Subtitles.csv", 14)
    validate_wavs("UE_Imports/Audio_WAV", 31)
    validate_cpp_uht()

    tex_count = len([f for f in os.listdir(os.path.join(ROOT, "UE_Imports/Textures_2D")) if f.endswith(".png")])
    pbr_count = len([f for f in os.listdir(os.path.join(ROOT, "UE_Imports/Textures_2D/PBR_Materials")) if f.endswith(".png")])
    cpp_count = len([f for f in os.listdir(os.path.join(ROOT, "UE_Source_Templates")) if f.endswith((".h", ".cpp", ".cs"))])
    py_count = len([f for f in os.listdir(os.path.join(ROOT, "Blender_Scripts")) if f.endswith(".py")])

    print(f"[OK] Textures_2D: {tex_count} PNG | PBR_Materials: {pbr_count} PNG")
    print(f"[OK] UE_Source_Templates: {cpp_count} files (.h/.cpp/.cs)")
    print(f"[OK] Blender_Scripts: {py_count} scripts")

    if ERRORS:
        print("\n=== PHAT HIEN LOI ===")
        for e in ERRORS:
            print(" -", e)
        raise SystemExit(1)
    print("\n=== TAT CA TAI NGUYEN & C++ OAN KHIEN HOP LE 100% ===")


if __name__ == "__main__":
    main()
