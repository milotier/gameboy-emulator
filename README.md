# Gameboy emulator

This is a gameboy emulator I wrote a while back in C.
It isn't feature-complete, but has enough functionality to be able to play Tetris (without sound).
It uses the X11 API (and thus is not cross-platform) and directly draws the emulator's framebuffer to the window.

## Building

To build, simply run `./build.sh` in this directory.
As dependencies it has: a C compiler, a standard library with POSIX extensions, and the X11 library including headers.

## Running

To run, simply use `./emu <ROM file>` in this directory.
For legal reasons, this repository does not include any game ROMs.
It does however have the gameboy boot rom, in `dmg_boot.bin` which is automatically loaded on startup.

The emulator is controlled via the keyboard:
- w, a, s, d for the d-pad controls
- enter for the start button and backslash for the select button
- j for the b button and k for the a button
- q to quit the application
