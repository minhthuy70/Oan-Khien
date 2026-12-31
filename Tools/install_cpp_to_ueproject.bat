@echo off
echo =======================================================================
echo OAN KHIEN - Copy toan bo Code C++ tu UE_Source_Templates vao UEProject
echo =======================================================================

set SRC=d:\DUANCANHAN\Oan-Khien\UE_Source_Templates
set DST=d:\DUANCANHAN\Oan-Khien\UEProject\Source\OanKhien

if not exist "%DST%" (
    echo [THONG BAO] Chua thay thu muc %DST%.
    echo Hay tao project OanKhien (Ngay 9) va chon Tools -^> New C++ Class trong UE5 truoc!
    pause
    exit /b 1
)

xcopy "%SRC%\*.h" "%DST%\" /Y
xcopy "%SRC%\*.cpp" "%DST%\" /Y
copy /Y "%SRC%\OanKhien.Build.cs" "%DST%\OanKhien.Build.cs"

echo.
echo [XONG] Da copy toan bo C++ vao %DST%.
echo Hay chuot phai vao OanKhien.uproject -^> Generate Visual Studio project files va Build!
pause
