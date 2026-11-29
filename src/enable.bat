@echo off
rem Starts win10_midbar now and with every Windows sign-in. Optional argument: middle gap in DIPs (default 256).
rem The sign-in start is a scheduled task: it starts right at sign-in, so the bar is centered as the desktop
rem appears. (Programs in the Run key are started by explorer only after its startup delay, about 10 s.)
rem If the task cannot be made, the Run key is used instead.
set "MIDBAR_EXE=%~dp0win10_midbar.exe"
set "MIDBAR_ARGS=%*"
powershell -NoProfile -NonInteractive -ExecutionPolicy Bypass -Command ^
  "try {" ^
  "  $me = [Security.Principal.WindowsIdentity]::GetCurrent().Name;" ^
  "  $act = @{ Execute = $env:MIDBAR_EXE }; if ($env:MIDBAR_ARGS) { $act.Argument = $env:MIDBAR_ARGS };" ^
  "  $set = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -ExecutionTimeLimit (New-TimeSpan -Minutes 10) -Priority 4 -MultipleInstances IgnoreNew;" ^
  "  Register-ScheduledTask -TaskName win10_midbar -Force -ErrorAction Stop -Action (New-ScheduledTaskAction @act) -Trigger (New-ScheduledTaskTrigger -AtLogOn -User $me) -Principal (New-ScheduledTaskPrincipal -UserId $me -LogonType Interactive -RunLevel Limited) -Settings $set | Out-Null" ^
  "} catch { exit 1 }"
if errorlevel 1 goto runkey
reg delete "HKCU\Software\Microsoft\Windows\CurrentVersion\Run" /v win10_midbar /f >nul 2>&1
goto start
:runkey
reg add "HKCU\Software\Microsoft\Windows\CurrentVersion\Run" /v win10_midbar /t REG_SZ /d "\"%~dp0win10_midbar.exe\" %*" /f >nul
:start
"%~dp0win10_midbar.exe" %*
