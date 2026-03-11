@echo off
echo ========================================
echo   Compiling C Projects
echo ========================================
echo.

REM Check for GCC (MinGW)
where gcc >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo Using GCC compiler...
    echo.
    
    echo Compiling Project 1...
    gcc -Wall -Wextra -std=c99 project1_student_record.c -o project1.exe
    if %ERRORLEVEL% EQU 0 (
        echo [SUCCESS] Project 1 compiled successfully
    ) else (
        echo [ERROR] Project 1 compilation failed
    )
    echo.
    
    echo Compiling Project 2...
    gcc -Wall -Wextra -std=c99 project2_text_intelligence.c -o project2.exe
    if %ERRORLEVEL% EQU 0 (
        echo [SUCCESS] Project 2 compiled successfully
    ) else (
        echo [ERROR] Project 2 compilation failed
    )
    echo.
    
    echo Compiling Project 3...
    gcc -Wall -Wextra -std=c99 project3_device_monitoring.c -o project3.exe
    if %ERRORLEVEL% EQU 0 (
        echo [SUCCESS] Project 3 compiled successfully
    ) else (
        echo [ERROR] Project 3 compilation failed
    )
    echo.
    
    goto :end
)

REM Check for MSVC
where cl >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo Using Microsoft Visual C++ compiler...
    echo.
    
    echo Compiling Project 1...
    cl /W4 project1_student_record.c /Fe:project1.exe
    if %ERRORLEVEL% EQU 0 (
        echo [SUCCESS] Project 1 compiled successfully
    ) else (
        echo [ERROR] Project 1 compilation failed
    )
    echo.
    
    echo Compiling Project 2...
    cl /W4 project2_text_intelligence.c /Fe:project2.exe
    if %ERRORLEVEL% EQU 0 (
        echo [SUCCESS] Project 2 compiled successfully
    ) else (
        echo [ERROR] Project 2 compilation failed
    )
    echo.
    
    echo Compiling Project 3...
    cl /W4 project3_device_monitoring.c /Fe:project3.exe
    if %ERRORLEVEL% EQU 0 (
        echo [SUCCESS] Project 3 compiled successfully
    ) else (
        echo [ERROR] Project 3 compilation failed
    )
    echo.
    
    goto :end
)

echo [ERROR] No C compiler found!
echo.
echo Please install one of the following:
echo   - MinGW (GCC for Windows): https://www.mingw-w64.org/
echo   - Microsoft Visual Studio (MSVC): https://visualstudio.microsoft.com/
echo.
echo Or use an online compiler:
echo   - https://www.onlinegdb.com/
echo   - https://replit.com/
echo.

:end
echo.
echo ========================================
pause
