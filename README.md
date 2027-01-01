# RAVE-1

Generative acid, trance and techno firmware for the M-VAVE FM-1. Power on at 142 BPM in F minor. Use four knobs to shape energy, acid, melody and variation. Let AUTO change styles, steer tracks in JAM or take over the arrangement in LIVE.

[Website](https://similly.github.io/RAVE-1/) · [Emulator](https://similly.github.io/RAVE-1/emu/) · [Manual](https://similly.github.io/RAVE-1/manual/) · [Installer](https://similly.github.io/RAVE-1/install/)

**Experimental hardware build 2.0.0.** A three-hour AUTO run in the v2.0 host simulator reached track 32. The firmware has not been tested on physical hardware. Back up your work before installing. Turn MASTER down before power-on. Playback starts immediately.

![RAVE-1 display](RAVE-1/screen.png)

## 2.0.0

JAM starts immediately. Choose AUTO on GLO → Playback for a guided set. From Playback turn knob 2 two clicks left for Set director or one click left for Composition.

- Seven journeys, 16 tracks of session history and an optional 30–180 minute timer with a closing fade.
- Nine rhythm profiles, evolving arrangements and recurring themes.
- Rolling bass, gated pads, FM and layered saw leads, reverse swells and drop impacts.

## 1.3.1

MIX brings the new drums and bass back gradually after the breakdown. BREAK and CUT are unchanged.

## 1.3.0

Open GLO → Key movement. JAM moves every 3–5 tracks, AUTO moves by a fifth at each track change and LIVE keeps the current key. Select Adventurous for minor-third jumps on BREAK transitions. The scale stays the same.

## 1.2.0

Press GLO to open Playback. Turn SELECT to browse, knob 1 to change settings and knob 2 to jump pages. EDIT confirms actions. HOME exits. Hold SEL on HOME for the shortcut guide. JAM is the factory default.

## 1.1.0

Hold SEL and tap white key 8 on HOME for MIX, BREAK or CUT. Turn PRESETS to browse styles. Automatic changes use the same transitions. To enable AUTO from startup, hold SEL and tap white key 5 twice.

## 1.0.1

Track transitions preserve the noise level. Muting and unmuting noise restores your setting.

## Development

The [firmware project](RAVE-1/) includes the platform and board sources. See [build prerequisites](RAVE-1/BUILDING.md) and [performance controls](RAVE-1/app/docs/MANUAL.md). No submodule checkout is needed. With Python, Pillow and Emscripten installed, run the following from the repository root.

```sh
cd RAVE-1
./build.sh --host
mkdir -p app/build/check
app/build/host/rave_host tests/rave.amb app/build/check
./build.sh --web
node tests/host/emu_test.mjs app/build/emu/app.wasm
node tests/host/noise_transition.mjs app/build/emu/app.wasm
app/build/host/rave_host tests/presets.amb app/build/check
app/build/host/rave_host tests/transition.amb app/build/check
python3 pages.py
python3 -m http.server 8249 --bind 127.0.0.1 --directory ../docs
```

The site generator uses the existing versioned package and checks its SHA-256 digest. For a hardware rebuild, set JIELI_TOOLCHAIN and AC79_SDK and run `./build.sh --release 2.0.0` inside RAVE-1. Review the new binary and update the package and digest before regenerating the site. GitHub Pages serves the committed docs directory on main.

## Credits

Derived from [HYP-1](https://github.com/RustyPawz/fm1-HYP1) by RedtailWorks and AMB-1 by Charles Vestal. Built on fm1-base and felucca-bsp. See [licensing and credits](RAVE-1/LICENSING.md) and [GPL-3.0-only](RAVE-1/LICENSE).
