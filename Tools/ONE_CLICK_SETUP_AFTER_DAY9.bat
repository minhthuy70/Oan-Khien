@echo off
echo ============================================================================
echo OAN KHIEN — THIET LAP TU DONG SAU KHI TAO PROJECT UE5 (NGAY 9)
echo ============================================================================

echo [1/4] Ap dung cau hinh RTX 4050 Lumen, PhysicalSurface & Phim dieu khien...
python -B "d:\DUANCANHAN\Oan-Khien\Tools\apply_ue5_configs.py"

echo.
echo [2/4] Copy ma nguon C++ (neu ban da bat Source/OanKhien trong UE5)...
if exist "d:\DUANCANHAN\Oan-Khien\UEProject\Source\OanKhien" (
    xcopy "d:\DUANCANHAN\Oan-Khien\UE_Source_Templates\*.h" "d:\DUANCANHAN\Oan-Khien\UEProject\Source\OanKhien\" /Y
    xcopy "d:\DUANCANHAN\Oan-Khien\UE_Source_Templates\*.cpp" "d:\DUANCANHAN\Oan-Khien\UEProject\Source\OanKhien\" /Y
    copy /Y "d:\DUANCANHAN\Oan-Khien\UE_Source_Templates\OanKhien.Build.cs" "d:\DUANCANHAN\Oan-Khien\UEProject\Source\OanKhien\OanKhien.Build.cs"
) else (
    echo [BO QUA] Chua thay Source\OanKhien — chay Tools\install_cpp_to_ueproject.bat sau khi tao C++ Class!
)

echo.
echo [3/4] Kiem tra & xuat FBX Blender (neu da cai Blender)...
if exist "D:\Blender\blender.exe" (
    call "d:\DUANCANHAN\Oan-Khien\Tools\auto_export_all_fbx.bat"
) else (
    echo [BO QUA] Chua cai Blender tai D:\Blender — chay Tools\auto_export_all_fbx.bat sau Ngay 15!
)

echo.
echo [4/4] Kiem dinh toan ven du an...
python -B "d:\DUANCANHAN\Oan-Khien\Tools\validate_project_assets.py"
pause
