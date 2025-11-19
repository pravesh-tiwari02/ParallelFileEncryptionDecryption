@echo off
echo ========================================
echo Decrypting all files simultaneously...
echo ========================================
echo.

REM Change to the script's directory
cd /d "%~dp0"

REM Build the program if needed
if not exist decrypt_all.exe (
    echo Building decrypt_all program...
    make decrypt_all
    if errorlevel 1 (
        echo Build failed! Please check your Makefile and compiler setup.
        pause
        exit /b 1
    )
)

REM Run the program (defaults to test directory, or use first argument)
if "%1"=="" (
    echo Running decryption on all files in test directory...
    decrypt_all.exe
) else (
    echo Running decryption on all files in: %1
    decrypt_all.exe %1
)

pause

