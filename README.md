# win10_midbar

A small tool that gives Windows 10 a centered taskbar, with the clock in the middle.

https://github.com/user-attachments/assets/2113065d-c0e3-4dbd-980d-bd304b98868b

## What it does

The normal Windows 10 taskbar has Start on one end and the clock on the other.
win10_midbar moves everything toward the middle of the bar:

```
[ open apps ... ][ Start ]     clock     [ volume, network, other icons ... ]
```

- The **clock** sits in the center.
- **Start** and your **open/pinned apps** are on the left of the clock.
- The **tray icons** (volume, network, and so on) are on the right of the clock.
- Both sides grow outward as you open more apps or more icons appear, so Start and the
  clock never jump around.
- The empty parts of the bar at both ends are cut away, so you see your desktop there.
- Maximized windows use the whole screen and go under the bar.
- The Start menu and the pop-ups for the clock, volume, network etc. open centered on
  what you clicked, right next to the bar.
- Works with the taskbar on any edge of the screen (top, bottom, left or right).
- A left or right bar gets its normal narrow width at sign-in, also when your screens use different
  scaling (Windows itself makes it too wide there until you move it).

It uses almost no resources: it only does something when the taskbar changes.

## Download

Go to the **[Releases page](../../releases/latest)** and pick one:

| Download                               | Who it is for                                             |
|----------------------------------------|-----------------------------------------------------------|
| **`win10_midbar.zip`** (the program)   | Most people. Ready to use, nothing to build.              |
| **Source code** (zip or tar.gz)        | Only if you want to look at or change the code.           |

Direct link to the program: **[win10_midbar.zip](../../releases/latest/download/win10_midbar.zip)**

## How to use it

1. Unzip `win10_midbar.zip`. You get three files:

   | File               | What it is for                                              |
   |--------------------|-------------------------------------------------------------|
   | `win10_midbar.exe` | The program itself                                          |
   | `enable.bat`       | Turns it on now **and** every time you sign in to Windows   |
   | `disable.bat`      | Turns it off and removes it from Windows startup            |

2. Move the folder to where you want to keep it for good (for example `C:\Tools\win10_midbar`).
   **Not** your Downloads folder or a temporary folder you might clean up later.
   See [Where to keep the files](#where-to-keep-the-files) for why.

3. **Turn it on:** double-click `enable.bat`.

4. **Turn it off:** double-click `disable.bat`. Your normal taskbar comes back.

If you just want to try it once without adding it to startup, double-click
`win10_midbar.exe` instead. It stays on until you sign out, restart, or restart Explorer.

### Changing the size of the middle part

The middle part (where the clock is) is 256 wide by default. You can change it by
giving a number, for example from a Command Prompt in the program folder:

```
enable.bat 400
```

To change it while it is already running, turn it off first, then on again with the new number.

### Where to keep the files

`enable.bat` does **not** copy the program anywhere. It only tells Windows
"start `win10_midbar.exe` from this folder when I sign in". So:

- **Keep the folder.** If you delete or move `win10_midbar.exe`, the centered taskbar
  will not come back the next time you sign in (Windows just finds nothing to start).
- **Moved the folder anyway?** Run `enable.bat` again from the new place. It updates the startup entry.
- **Unzipped a new version?** Run `disable.bat` from the old folder, replace the files,
  then run `enable.bat` again.

The program also puts a few small things on your PC by itself:

| What                                    | Where                                  | Why                                                   |
|-----------------------------------------|----------------------------------------|-------------------------------------------------------|
| A small helper file `hook-....dll`      | `%LOCALAPPDATA%\win10_midbar`          | Windows needs it as a separate file to change the taskbar. Made again automatically if deleted. |
| Startup task `win10_midbar`             | Task Scheduler (Task Scheduler Library) | Only added by `enable.bat`. Removed by `disable.bat`. Starts it right at sign-in, so the bar is centered as soon as the desktop shows. If the task cannot be made, `enable.bat` uses the registry `HKCU\...\CurrentVersion\Run` instead (that one starts about 10 seconds later). |
| Two small settings                      | Registry: `HKCU\Software\win10_midbar` | Remembers your tray icon setting and that the first-run setup was done. |

You do not need to back up or look after any of these.

### Removing it completely

1. Double-click `disable.bat` (the taskbar goes back to normal and it no longer starts with Windows).
2. Delete the program folder.
3. Optional: delete the folder `%LOCALAPPDATA%\win10_midbar`
   (paste that into the Explorer address bar to open it).
4. Optional: delete the registry key `HKCU\Software\win10_midbar`.
   If you leave it, installing again later will **not** change your taskbar settings again.

### Command line

```
win10_midbar.exe          turn on (middle part 256 wide)
win10_midbar.exe 400      turn on with a wider middle part
win10_midbar.exe off      turn off and restore the normal taskbar
```

## Things to know before you start

**The first time you run it**, it changes some of your taskbar settings to the ones it was
made for, and restarts Explorer once (the taskbar disappears for a few seconds, that is normal).
These settings are:

- taskbar at the **top** of the screen, not auto-hidden, and locked
- small taskbar buttons, always combined, no labels
- no search box, no Task View button, no Cortana button, no People button
- no News and Interests, no Windows Ink or touch keyboard buttons
- no taskbar animations and no badges on buttons
- taskbar only on the main screen
- no seconds on the clock
- **notification pop-ups (toasts) turned off**

This only happens once. After that you can change any of these back in the normal
Windows taskbar settings, and win10_midbar will leave them alone.
Turning win10_midbar off does **not** undo these settings, so change them back yourself
if you want.

**While it is on**, all tray icons are always shown (there is no `^` arrow to hide some of them).
When you turn it off, this goes back to how you had it.

## Requirements

- Windows 10, 64-bit
- No installer, no extra downloads

It works by loading a small piece of code into Explorer (the program that draws the
taskbar). Because of this, some antivirus programs may warn about it.

---

## Building from source

You only need this if you want to change the code. To just use the program, see
[Download](#download) above.

1. Download the **Source code** from the [Releases page](../../releases/latest), or clone this repository.
2. Install [LLVM](https://github.com/llvm/llvm-project/releases) to `C:\Program Files\LLVM`.
3. Double-click `build.bat`.

The finished files (`win10_midbar.exe`, `enable.bat`, `disable.bat`) appear in the `bin` folder.
No Visual Studio or Windows SDK is needed. All the code is in `src\main.c`.
