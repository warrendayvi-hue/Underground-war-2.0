@echo off
REM Build script for Marble Kingdoms (Windows)

echo ========================================
echo    Marble Kingdoms - Build Script
echo ========================================
echo.

REM Check for g++ (MinGW)
where g++ >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo [OK] Found g++ compiler
    echo.
    echo Compiling Marble Kingdoms...
    echo Compiler: g++ (MinGW)
    echo Standard: C++11
    echo.
    
    g++ -std=c++11 -Wall -Wextra -O2 -o marble_kingdoms.exe main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp
    
    if %ERRORLEVEL% EQU 0 (
        echo [OK] Compilation successful!
        echo.
        echo Run the game with: marble_kingdoms.exe
        echo.
        pause
        marble_kingdoms.exe
    ) else (
        echo [ERROR] Compilation failed!
        pause
        exit /b 1
    )
    goto :end
)

REM Check for cl (MSVC)
where cl >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo [OK] Found cl compiler (MSVC)
    echo.
    echo Compiling Marble Kingdoms...
    echo Compiler: cl (MSVC)
    echo Standard: C++11
    echo.
    
    cl /EHsc /std:c++11 /O2 main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp /Fe:marble_kingdoms.exe
    
    if %ERRORLEVEL% EQU 0 (
        echo [OK] Compilation successful!
        echo.
        echo Run the game with: marble_kingdoms.exe
        echo.
        pause
        marble_kingdoms.exe
    ) else (
        echo [ERROR] Compilation failed!
        pause
        exit /b 1
    )
    goto :end
)

echo [ERROR] No C++ compiler found!
echo Please install MinGW (g++) or Visual Studio (cl)
echo.
pause
exit /b 1

:end
