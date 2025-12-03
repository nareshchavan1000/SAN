#!/usr/bin/env pwsh
# NVMe-oF Dashboard Server Launcher
# This script starts the Python Flask backend server

Write-Host ""
Write-Host "============================================" -ForegroundColor Cyan
Write-Host "NVMe-oF Storage Dashboard Server" -ForegroundColor Cyan
Write-Host "============================================" -ForegroundColor Cyan
Write-Host ""

# Check if Python is installed
$pythonCheck = python --version 2>&1
if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: Python is not installed or not in PATH" -ForegroundColor Red
    Write-Host "Please install Python from https://www.python.org" -ForegroundColor Yellow
    Write-Host "And make sure to check 'Add Python to PATH' during installation" -ForegroundColor Yellow
    Read-Host "Press Enter to exit"
    exit 1
}

Write-Host "✓ Python found: $pythonCheck" -ForegroundColor Green

# Check if Flask is installed
$flaskCheck = python -m pip show flask 2>&1
if ($LASTEXITCODE -ne 0) {
    Write-Host ""
    Write-Host "Installing required packages..." -ForegroundColor Yellow
    Write-Host ""
    python -m pip install flask flask-cors
    if ($LASTEXITCODE -ne 0) {
        Write-Host "ERROR: Failed to install Flask" -ForegroundColor Red
        Read-Host "Press Enter to exit"
        exit 1
    }
}

Write-Host "✓ Flask is installed" -ForegroundColor Green
Write-Host ""
Write-Host "Starting server..." -ForegroundColor Green
Write-Host ""
Write-Host "🚀 Dashboard will be available at: http://localhost:5000" -ForegroundColor Cyan
Write-Host "📊 Press Ctrl+C to stop the server" -ForegroundColor Cyan
Write-Host ""

# Run the Flask app
Set-Location $PSScriptRoot
python app.py
