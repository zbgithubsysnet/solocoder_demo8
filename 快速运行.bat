@echo off
echo ========================================
echo MedVision 3D - Quick Run (Python Version)
echo ========================================
echo.
echo [1/3] Checking Python...
python --version
if %errorlevel% neq 0 (
    echo ERROR: Python not found, please install Python 3.8+ first
    pause
    exit /b 1
)
echo.
echo [2/3] Installing dependencies...
pip install pyopengl glfw imgui numpy --quiet
echo.
echo [3/3] Starting program...
echo.
python medvision3d.py
if %errorlevel% neq 0 (
    echo.
    echo Program exited with error, please see message above
    pause
)
