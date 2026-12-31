@echo off
echo ============================================================
echo OAN KHIEN - Tu dong chay ca 5 Script Blender xuat toan bo FBX
echo ============================================================

set BLENDER_EXE=D:\Blender\blender.exe
if not exist "%BLENDER_EXE%" (
    set BLENDER_EXE=C:\Program Files\Blender Foundation\Blender 5.3\blender.exe
)
if not exist "%BLENDER_EXE%" (
    echo [LOI] Chua tim thay blender.exe tai D:\Blender\ hoac C:\Program Files\Blender Foundation\
    echo Hay cai Blender vao D:\Blender (Ngay 15) roi chay lai file nay!
    pause
    exit /b 1
)

set SCRIPTS=d:\DUANCANHAN\Oan-Khien\Blender_Scripts
"%BLENDER_EXE%" --background --python "%SCRIPTS%\build_props_ch1_nha_cap_4.py"
"%BLENDER_EXE%" --background --python "%SCRIPTS%\build_props_ch2_ngoai_troi.py"
"%BLENDER_EXE%" --background --python "%SCRIPTS%\build_props_nghi_le_than_ran.py"
"%BLENDER_EXE%" --background --python "%SCRIPTS%\build_props_ch3_cong_mieu_va_hom.py"
"%BLENDER_EXE%" --background --python "%SCRIPTS%\build_props_vietnam_90s.py"
"%BLENDER_EXE%" --background --python "%SCRIPTS%\build_architecture_kit.py"

echo.
echo [XONG] Da xuat toan bo model .fbx vao d:\DUANCANHAN\Oan-Khien\UE_Imports\Meshes_FBX\
pause
