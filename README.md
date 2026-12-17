# Ghost Exposure

Photograph both spirits inside their outlines at the flash. Finish all six shots and center both ghosts for gold.

One brake, two ghosts. The arrows show their landing spots if you let go now. Park both arrows on the bright bars before the timer runs out.

![Title screen](cabinet/screenshots/01.png) ![Gameplay](cabinet/screenshots/02.png) ![Later gameplay](cabinet/screenshots/03.png)

## How to play

- Start begins the roll.
- Hold A to stop the top ghost or B to stop the bottom one. Release to glide.
- Select restarts a live shot.
- Press A after a photo to retry or advance.

## Build and test

This Game Boy Color prototype targets the ModRetro Chromatic. Use [GBDK-2020 4.5.0](https://github.com/gbdk-2020/gbdk-2020/releases/tag/4.5.0), Make and Python 3.10 or newer. Set GBDK_HOME to the compiler root containing bin/lcc, or use the ModRetro toolchain on macOS.

Run the following from a fresh checkout. The build verifies the exact ROM digest before placing it under dist/development/. The tests use PyBoy with controller input and no battery files.

    make
    python3 -m venv .venv
    .venv/bin/python -m pip install -r requirements.txt
    make check PYTHON=.venv/bin/python

The source and original gameplay captures live here. Compiled ROMs and saves stay local. To use [The Cabinet](https://github.com/chrisbremmer/the-cabinet), build once and add the project folder to its watched folders. To check the manifest, set CABINET_VALIDATOR to the trusted cabinet-validate executable and run make validate.

[Verification](TESTING.md) · [Development status](STATUS.md) · [Changes](CHANGELOG.md)
