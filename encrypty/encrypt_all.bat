@echo off
echo ========================================
echo Encrypting all files simultaneously...
echo ========================================
echo.

REM Change to the script's directory
cd /d "%~dp0"

REM Build the program if needed
if not exist encrypt_all.exe (
    echo Building encrypt_all program...
    g++ -std=gnu++17 -g -Wall -I. -Isrc/app/encryptDecrypt -Isrc/app/fileHandling -Isrc/app/processes -c encrypt_all.cpp -o encrypt_all.o
    if errorlevel 1 (
        echo Build failed! Please check your compiler setup.
        pause
        exit /b 1
    )
    g++ -std=gnu++17 -g -Wall -I. -Isrc/app/encryptDecrypt -Isrc/app/fileHandling -Isrc/app/processes encrypt_all.o src/app/processes/ProcessManagement.o src/app/fileHandling/IO.o src/app/fileHandling/ReadEnv.o src/app/encryptDecrypt/Cryption.o -o encrypt_all.exe
    if errorlevel 1 (
        echo Linking failed!
        pause
        exit /b 1
    )
)

REM Run the program (defaults to test directory, or use first argument)
if "%1"=="" (
    echo Running encryption on all files in test directory...
    encrypt_all.exe
) else (
    echo Running encryption on all files in: %1
    encrypt_all.exe %1
)

pause

