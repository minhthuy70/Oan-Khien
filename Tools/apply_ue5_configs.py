"""
OAN KHIEN — Tu dong cau hinh DefaultEngine.ini & DefaultInput.ini sau Ngay 9
"""
import os

UE_CONFIG_DIR = r"d:\DUANCANHAN\Oan-Khien\UEProject\Config"
SNIPPET_DIR = r"d:\DUANCANHAN\Oan-Khien\UE_Imports\Config_Templates"


def append_if_missing(target_name, snippet_name, marker):
    target_path = os.path.join(UE_CONFIG_DIR, target_name)
    snippet_path = os.path.join(SNIPPET_DIR, snippet_name)
    if not os.path.exists(target_path):
        print(f"[THONG BAO] Chua tim thay {target_path}. Hay tao project OanKhien (Ngay 9) truoc!")
        return
    with open(target_path, "r", encoding="utf-8") as f:
        existing = f.read()
    if marker in existing:
        print(f"[OK] {target_name} da duoc cau hinh cho Oan Khien tu truoc.")
        return
    with open(snippet_path, "r", encoding="utf-8") as f:
        snippet_txt = f.read()
    with open(target_path, "a", encoding="utf-8") as f:
        f.write(f"\n\n; === {marker} ===\n")
        f.write(snippet_txt)
    print(f"[XONG] Da cap nhat cau hinh vao {target_path}")


def main():
    append_if_missing("DefaultEngine.ini", "DefaultEngine_OanKhien_Snippet.ini", "OAN KHIEN ENGINE CONFIG APPLIED")
    append_if_missing("DefaultInput.ini", "DefaultInput_OanKhien_Snippet.ini", "OAN KHIEN INPUT CONFIG APPLIED")


if __name__ == "__main__":
    main()
