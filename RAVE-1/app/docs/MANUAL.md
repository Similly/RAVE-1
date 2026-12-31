# RAVE-1 field manual

## First session

Turn MASTER down before you switch on. RAVE-1 starts playing Acid Techno in F minor at 142 BPM in JAM mode. Bring the volume up slowly. Press PLAY to stop and again to restart. Effects ring out after stopping.

In the emulator, click Switch on and use Space for PLAY. Drag a knob vertically or use the scroll wheel. Hold Shift while clicking a button to latch it, then click again to release. Press Esc to return HOME.

## Shape the groove

On HOME, turn SELECT to change the target tempo between 70 and 190 BPM. The current BPM is at the top right. The lower display shows the bar, target tempo and track length. By default, tempo changes take 16 bars in whole BPM steps. External MIDI clock takes priority.

- **Energy** controls drums, bass, rumble and drive.
- **Acid** sets the acid level, filter, resonance, accents and density.
- **Melody** brings in pads and a plucked arpeggio.
- **Evolve** controls variation and motion. Turn it to zero to hold the groove.

Try reducing Melody, raising Acid and turning Energy down before a break. Press white key 13, then 14 when you want a four-bar build into the drop.

## Performance keys

Count the white keys from the left on HOME. In the emulator use Q through I for keys 1–8 and A through K for 9–16.

- **1–3** toggle kick, kick rumble and bass.
- **4–6** toggle hats, clap and percussion.
- **7–9** toggle pad and pluck on 8, acid on 7 and noise on 9. The pad and noise share an effects group.
- **10** plays a fill while held.
- **11 and 12** queue acid and bass variations.
- **13** cues a breakdown.
- **14** starts a four-bar build and drop.
- **15** starts a build during a break or drops early during a build.
- **16** queues the next style.

Hold black keys for effects. From left to right they trigger repeat, high-pass, low-pass, echo throw, gate, reverse, tape stop, crush, fill, fast repeat and slow gate. Press FX for the full effects layout.

## Set modes and locks

Hold SEL and tap white key 5 to cycle from JAM to LIVE to AUTO and back. From power-on, tap twice while holding SEL for AUTO.

- **JAM** keeps generating tracks in your style.
- **LIVE** pauses automatic arrangement changes. Patterns can still evolve.
- **AUTO** moves through nine profiles and adjusts tempo across transitions. Each track lasts 160–256 bars with up to two planned breaks. The tempo transition begins 24 bars before the end.

Hold SEL and tap white keys 1–4 to lock the drums, bass figure, acid pattern or pad sound respectively. These locks allow shared harmony and mix changes. SEL with key 6 cycles through 16, 32, 64, 0, 4 and 8 bars of tempo smoothing. Zero changes tempo directly. SEL with key 7 undoes the last acid or bass variation within the current track.

## Track controls

On HOME, PRESETS selects a style, ALGORITHM queues a variation and EDIT cues another track in the same style. REC holds automatic arrangement, chord changes and pattern mutations. Modulation continues. Tap REC again to release.

The styles are Hypnotic, Deep Techno, Hardgroove, Acid Techno, Acid Trance, Psy Trance, Hard Trance, Industrial and Hard Techno. JAM lets you keep the tempo when changing styles.

## Sound editing and saving

Use ENV for pad, LFO for bass, ARP for acid, SEQ for drums and GLO for global settings. Repeated presses open subpages. Hold SEQ to edit drum steps. Outside HOME, SELECT navigates pages and PRESETS selects a piece slot.

SAVE on HOME writes sound parameters and drum patterns to the current slot. Writing flash can briefly interrupt playback. Save between performances. The ten slots store settings rather than an exact performance or generator state. The startup profile takes priority at power-on. Browser saves are local to the current browser.

## Installation and recovery

This experimental build has been tested in simulation only. Before installing, verify that your unit is an M-VAVE FM-1, back up your work and keep the original firmware available. Connect directly with a USB data cable. Close other MIDI apps. Open the installer in desktop Chrome or Edge and allow MIDI access when prompted. Check the detected model and package before confirming. Keep power and USB connected throughout the update.

If the device is missing, check the cable and MIDI permissions before retrying. Never force a mismatched package. The installer includes an option to restore the manufacturer's firmware on a responding device. Restoring can erase saved data. Consult the platform recovery documentation in the source repository if the unit no longer responds.
