# MouseFocus

A simple Windows application written in C (Win32 API) that **activates the window under the mouse pointer upon launch and immediately exits**.
It does not display any windows or consoles.

If launched without administrator privileges, it will request a restart with administrator privileges (UAC elevation).

## Overview

- Retrieves the mouse pointer position upon launch.
- Gets the top-level window under the pointer.
- Restores the window if it is minimized, then executes `SetForegroundWindow`.
- Exits the program immediately after.

## Build

### MinGW-w64 (gcc)

```powershell
C:\msys64\usr\bin\bash.exe -lc 'export PATH=/ucrt64/bin:$PATH; cd /e/git/pointer-switch-active-window; gcc -O2 -Wall -Wextra -mwindows -o mouse-focus.exe mouse-focus.c -luser32 -lkernel32 -lshell32'
```

## Usage

```powershell
.\mouse-focus.exe
```

## License

[MIT License](LICENSE)
