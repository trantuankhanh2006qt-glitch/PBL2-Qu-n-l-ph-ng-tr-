@echo off
setlocal
cd /d "%~dp0"

if not exist "main.cpp" (
    echo LOI: Hay dat BienDich_PBL2.bat cung thu muc voi main.cpp.
    pause
    exit /b 1
)

where g++ >nul 2>&1
if errorlevel 1 (
    echo LOI: Windows chua tim thay g++.
    echo Hay them thu muc bin cua MinGW-w64 vao PATH roi chay lai.
    pause
    exit /b 1
)

echo Dang bien dich PBL2 Quan ly phong tro...
g++ -std=c++11 -Wall -Wextra -Wpedantic main.cpp Models\*.cpp DAL\*.cpp BLL\*.cpp UI\*.cpp -o QuanLyPhongTro.exe -mwindows -static-libgcc -static-libstdc++ -lcomctl32 -lgdi32 -luser32 -lcomdlg32

if errorlevel 1 (
    echo.
    echo BIEN DICH THAT BAI. Hay xem dong bao loi o phia tren.
    pause
    exit /b 1
)

echo.
echo THANH CONG: Da bien dich QuanLyPhongTro.exe tu ma nguon.
pause