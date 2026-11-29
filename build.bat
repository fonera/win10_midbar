@echo off
rem win10_midbar - builds src\main.c into bin\ (the folder to ship: win10_midbar.exe + enable.bat + disable.bat).
rem LLVM only, no Windows SDK: import libs are generated from the export lists below into a temporary folder.
rem main.c is built twice: with MIDBAR_HOOK as hook.dll (runs inside explorer), then as win10_midbar.exe,
rem which embeds hook.dll (.incbin), so only the exe is needed.
setlocal
cd /d "%~dp0"
set BIN=C:\Program Files\LLVM\bin
set OBJ=%TEMP%\win10_midbar_build
if exist "%OBJ%" rd /s /q "%OBJ%"
mkdir "%OBJ%" || exit /b 1
if not exist bin mkdir bin

(echo LIBRARY user32.dll& echo EXPORTS& for %%f in (FindWindowW FindWindowExW GetWindowThreadProcessId SetWindowsHookExW UnhookWindowsHookEx CallNextHookEx PostMessageW SendMessageW SendMessageTimeoutW RegisterWindowMessageW GetWindowRect GetClientRect MapWindowPoints SetWindowPos SetWindowRgn GetWindowRgn GetWindow GetClassNameW GetDpiForWindow GetDpiForSystem MonitorFromPoint SetPropW GetPropW SetWindowLongPtrW GetWindowLongPtrW InvalidateRect CallWindowProcW DefWindowProcW GetForegroundWindow IsZoomed BeginPaint EndPaint SetWinEventHook UnhookWinEvent MonitorFromWindow GetMonitorInfoW SystemParametersInfoW SetTimer KillTimer RegisterShellHookWindow DeregisterShellHookWindow PeekMessageW GetMessageW PostThreadMessageW wsprintfA) do @echo %%f) > "%OBJ%\user32.def"
(echo LIBRARY gdi32.dll& echo EXPORTS& for %%f in (CreateRectRgn CombineRgn SetLayout CreateCompatibleDC CreateDIBSection SelectObject BitBlt DeleteDC DeleteObject GdiFlush IntersectClipRect) do @echo %%f) > "%OBJ%\gdi32.def"
(echo LIBRARY oleacc.dll& echo EXPORTS& echo AccessibleObjectFromWindow& echo AccessibleChildren) > "%OBJ%\oleacc.def"
(echo LIBRARY ole32.dll& echo EXPORTS& echo CoInitializeEx& echo CoUninitialize) > "%OBJ%\ole32.def"
(echo LIBRARY oleaut32.dll& echo EXPORTS& echo SysFreeString& echo VariantClear) > "%OBJ%\oleaut32.def"
(echo LIBRARY advapi32.dll& echo EXPORTS& echo RegSetKeyValueW& echo RegGetValueW& echo RegDeleteKeyValueW) > "%OBJ%\advapi32.def"
(echo LIBRARY kernel32.dll& echo EXPORTS& for %%f in (LoadLibraryW GetModuleHandleW VirtualProtect GetProcAddress GetModuleFileNameW GetCurrentThreadId GetCurrentProcessId CreateThread CloseHandle FreeLibraryAndExitThread Sleep MulDiv GetTickCount OpenProcess QueryFullProcessImageNameW TerminateProcess WaitForSingleObject CreateProcessW GetLastError GetCommandLineW AttachConsole CreateFileW WriteFile GetEnvironmentVariableW CreateDirectoryW GetFileAttributesW FindFirstFileW FindNextFileW FindClose DeleteFileW ExitProcess) do @echo %%f) > "%OBJ%\kernel32.def"
for %%l in (user32 gdi32 kernel32 oleacc ole32 oleaut32 advapi32) do "%BIN%\llvm-dlltool.exe" -m i386:x86-64 -d "%OBJ%\%%l.def" -l "%OBJ%\%%l.lib" || goto fail

set FLAGS=-O2 -nostdlib -fno-builtin -mno-stack-arg-probe -Wall
"%BIN%\clang.exe" %FLAGS% -DMIDBAR_HOOK -shared src\main.c -o "%OBJ%\hook.dll" -Wl,/noentry,/noimplib "%OBJ%\user32.lib" "%OBJ%\gdi32.lib" "%OBJ%\kernel32.lib" "%OBJ%\oleacc.lib" "%OBJ%\ole32.lib" "%OBJ%\oleaut32.lib" || goto fail
rem the .incbin "hook.dll" in main.c is found through the include path
"%BIN%\clang.exe" %FLAGS% -I "%OBJ%" src\main.c -o bin\win10_midbar.exe -Wl,/entry:mainEntry,/subsystem:windows "%OBJ%\user32.lib" "%OBJ%\kernel32.lib" "%OBJ%\advapi32.lib" || goto fail
copy /y src\enable.bat bin\ >nul
copy /y src\disable.bat bin\ >nul
rd /s /q "%OBJ%"
echo Built bin\win10_midbar.exe
exit /b 0

:fail
rd /s /q "%OBJ%"
exit /b 1
