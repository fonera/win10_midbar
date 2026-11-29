@echo off
rem Restores the normal taskbar and removes win10_midbar from Windows startup (the task, or the older Run entry).
schtasks /Delete /TN win10_midbar /F >nul 2>&1
reg delete "HKCU\Software\Microsoft\Windows\CurrentVersion\Run" /v win10_midbar /f >nul 2>&1
"%~dp0win10_midbar.exe" off
