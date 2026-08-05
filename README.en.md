# ResFade — change screen resolution with smooth fade-out

![Platform](https://img.shields.io/badge/Windows-10%20%2F%2011-blue)
![Language](https://img.shields.io/badge/Language-C-lightgrey)
![Build](https://img.shields.io/badge/Build-GCC-brightgreen)

**ResFade** is a small console utility for Windows that lets you quickly and easily change the screen resolution and refresh rate. The key feature: when switching, the screen smoothly fades to black (fade-out), then turns back on with the new resolution — no harsh flicker.

## Features

- 📺 Detects all connected monitors
- 🖥️ Lists available resolutions and refresh rates (from 800×600 and up)
- 🌫️ Smooth screen fade-out before applying a new resolution
- 💾 Applies settings and saves them system-wide (`CDS_UPDATEREGISTRY`)
- 🚫 Filters duplicate resolutions

## Build

Requires [MinGW GCC](https://www.mingw-w64.org/).

```
gcc 1.c -o 1.exe -lgdi32
```

## Usage

1. Run `1.exe`
2. Select a monitor number
3. Select a resolution number
4. The screen fades to black and turns back on with the new resolution

## Requirements

- OS: Windows 10 / 11 (also works on older Windows versions)
- Compiler: GCC (MinGW) to build from source

## License

Distributed freely. Use at your own risk.
