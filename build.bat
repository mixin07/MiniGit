@echo off
REM Windows build script for Mini Git
REM Compiles all .cpp files in src/ to build/mygit.exe

setlocal enabledelayedexpansion

if not exist build mkdir build

cd src

echo Compiling Mini Git...
g++ -std=c++17 ^
    -Wall -Wextra -O2 ^
    main.cpp ^
    CommandParser.cpp ^
    Repository.cpp ^
    StagingArea.cpp ^
    Commit.cpp ^
    FileUtils.cpp ^
    DiffEngine.cpp ^
    -o ../build/mygit.exe

if %ERRORLEVEL% EQU 0 (
    cd ..
    echo.
    echo ============================================
    echo Build successful!
    echo Executable: build\mygit.exe
    echo ============================================
    echo.
    echo Quick start:
    echo   build\mygit.exe init
    echo   build\mygit.exe add filename.txt
    echo   build\mygit.exe commit "message"
    echo   build\mygit.exe log
    echo   build\mygit.exe status
    echo.
) else (
    cd ..
    echo.
    echo Build FAILED!
    exit /b 1
)
