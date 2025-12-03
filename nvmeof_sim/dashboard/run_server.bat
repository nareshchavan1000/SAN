@echo off
REM NVMe-oF Dashboard Server Launcher
REM This script starts the Python Flask backend server

echo.
echo ============================================
echo NVMe-oF Storage Dashboard Server
echo ============================================
echo.

REM Check if Python is installed
python --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: Python is not installed or not in PATH
    echo Please install Python from https://www.python.org
    echo And make sure to check "Add Python to PATH" during installation
    pause
    exit /b 1
)

REM Check if Flask is installed
python -m pip show flask >nul 2>&1
if errorlevel 1 (
    echo Installing required packages...
    echo.
    python -m pip install flask flask-cors
    if errorlevel 1 (
        echo ERROR: Failed to install Flask
        pause
        exit /b 1
    )
)

echo [OK] Python and Flask are installed
echo.
echo Starting server...
echo.

REM Run the Flask app
cd /d "%~dp0"
python app.py

pause
