"""
OAN KHIEN — Tu dong cau hinh UEProject/Config/DefaultEngine.ini sau Ngay 9
Thiet lap 4 PhysicalSurface (Tile, Wood, RedDirt, WaterPuddle), Lumen RTX 4050 & NearClipPlane=5.0.
"""
import os

TARGET_INI = r"d:\DUANCANHAN\Oan-Khien\UEProject\Config\DefaultEngine.ini"
SNIPPET = r"d:\DUANCANHAN\Oan-Khien\UE_Imports\Config_Templates\DefaultEngine_OanKhien_Snippet.ini"


def main():
    if not os.path.exists(TARGET_INI):
        print(f"[THONG BAO] Chua tim thay {TARGET_INI}. Hay tao project OanKhien (Ngay 9) truoc!")
        return

    with open(TARGET_INI, "r", encoding="utf-8") as f:
        existing = f.read()

    if "OAN KHIEN CONFIG APPLIED" in existing:
        print("[OK] DefaultEngine.ini da duoc cau hinh cho Oan Khien tu truoc.")
        return

    with open(SNIPPET, "r", encoding="utf-8") as f:
        snippet_txt = f.read()

    with open(TARGET_INI, "a", encoding="utf-8") as f:
        f.write("\n\n; === OAN KHIEN CONFIG APPLIED ===\n")
        f.write(snippet_txt)
    print(f"[XONG] Da cap nhat cau hinh Physics + Lumen RTX 4050 vao {TARGET_INI}")


if __name__ == "__main__":
    main()
