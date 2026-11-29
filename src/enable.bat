@echo off
rem Starts win10_midbar now and with every Windows sign-in. Optional argument: middle gap in DIPs (default 256).
reg add "HKCU\Software\Microsoft\Windows\CurrentVersion\Run" /v win10_midbar /t REG_SZ /d "\"%~dp0win10_midbar.exe\" %*" /f >nul
"%~dp0win10_midbar.exe" %*
