# RAVE-1 · 1.0.0 für den M-VAVE FM-1

Entwicklungsbuild 159EFE79 · Paketkennung FM-1_91010000 · GPL-3.0-only

## Sofort ausprobieren

RAVE-1.html in Chrome öffnen und einmal „Switch on“ drücken. Die Datei enthält WASM und AudioWorklet. Falls der Browser lokale Dateien einschränkt, im Paketordner `python3 -m http.server 8249 --bind 127.0.0.1` starten und http://127.0.0.1:8249/RAVE-1.html öffnen. Die HTML-Datei wurde über localhost geprüft. RAVE-1.wav enthält die ersten 19,5 Sekunden eines Simulatorlaufs.

**Am Gerät vor dem Einschalten MASTER niedrig stellen.** Die Musik beginnt direkt in JAM bei 142 BPM, F-Moll, Acid Techno. PLAY stoppt mit ausklingenden Effekten und startet erneut. Im Browser entspricht das der Leertaste. HOME bringt dich zur Jam-Ansicht zurück.

## Die erste Session

1. SELECT bestimmt das Zieltempo von 70 bis 190 BPM. Oben rechts steht das aktuelle Tempo, unten in der Mitte das Ziel. Die Rampe dauert zunächst 16 Takte und läuft in ganzen BPM. Externe MIDI-Clock hat Vorrang.
2. ENERGY steuert Drums, Bass, Rumble und Drive. ACID regelt Pegel, Filter, Resonanz, Akzente und Dichte. MELODY öffnet Pad und Pluck. EVOLVE bestimmt Variation und Bewegung. Null hält die Entwicklung an.
3. PRESETS wählt den nächsten Stil. ALGORITHM variiert Acid und Bass. EDIT erzeugt einen neuen Track im aktuellen Stil. Strukturelle Änderungen werden am Taktende vorbereitet. Die Mutes reagieren direkt.
4. REC hält Arrangement, Akkordwechsel und automatische Mutationen an. Modulation und Effekte laufen weiter.
5. SAVE auf HOME schreibt die Soundparameter und Drum-Patterns des aktuellen Slots. Die Flash-Schreibpause kann hörbar sein. Auf einer Instrumentenseite mit PRESETS zwischen den zehn Slots wechseln. Das ist kein vollständiger Mitschnitt des Generatorzustands. Beim Einschalten hat das Startprofil Vorrang.

### Weiße Tasten auf HOME

| Nr. | Funktion |
|---|---|
| 1–3 | Kick, Rumble-Anteil, Bass |
| 4–6 | Hats, Clap, Percussion |
| 7–9 | Acid, Pad mit Pluck, Noise |
| 10 | Fill halten |
| 11–12 | Acid bzw. Bass variieren |
| 13 | Break |
| 14 | Vier Takte Build mit anschließendem Drop |
| 15 | Im Break den Build starten, im Build vorzeitig droppen |
| 16 | Nächster Stil |

Rumble ist Teil der Kick. Pad und Noise teilen eine Effektgruppe. Die schwarzen Tasten liefern von links nach rechts Repeat, Hochpass, Tiefpass, Echo, Gate, Reverse, Tape Stop, Crush, Fill, schnellen Repeat und langsameres Gate. FX öffnet die vollständige Effektbelegung.

### SEL halten und weiße Taste drücken

- 1 bis 4 schützen Drum-Pattern und Kit, Bassfigur, Acid-Figur oder Pad-Sound vor automatischem Austausch. Harmonie und übergreifende Mixbewegungen bleiben aktiv.
- 5 wechselt JAM → LIVE → AUTO → JAM. Zweimal drücken für AUTO. JAM erzeugt fortlaufend Tracks im gewählten Stil. LIVE hält die Arrangement-Automatik an. AUTO fährt die neun Stile auf und ab und passt das Tempo an.
- 6 wechselt die Rampenlänge zwischen 16, 32, 64, 0, 4 und 8 Takten. Null bedeutet direkt.
- 7 nimmt die letzte Acid-/Bassvariation zurück. Das Undo umfasst einen Schritt innerhalb eines Tracks.

ENV, LFO, ARP, SEQ und GLO führen zu Pad, Bass, Acid, Drums und globalen Einstellungen. Mehrfach drücken für Unterseiten. SEQ halten für den Step-Sequencer. Mit SELECT außerhalb von HOME durch die Seiten blättern. Einige geerbte Hilfetexte und Testfälle beziehen sich auf HYP-1. Für HOME gilt diese Anleitung.

### Arrangement

Die neun Profile sind Hypnotic, Deep Techno, Hardgroove, Acid Techno, Acid Trance, Psy Trance, Hard Trance, Industrial und Hard Techno. Die Tracks dauern 160 bis 256 Takte mit null bis zwei geplanten Breaks. Ab dem dritten Track kehrt alle drei Tracks das Anfangsmotiv in Takt 80 zurück, sofern Acid frei ist. Im AUTO-Outro beginnt 24 Takte vor dem Wechsel die Tempoanpassung. Die Stimmen wechseln gestaffelt mit gemeinsamem Effektweg. Es gibt keine zwei separat mischbaren Decks oder zeitlich festgelegte Set-Länge.

## Hardware und Grenzen

Nur für M-VAVE FM-1. Dieser Build wurde kompiliert und simuliert. Flashen, Audioqualität, Echtzeitlast, USB-MIDI und Speicherung auf einem realen Gerät sind ungeprüft. Vor dem Installieren eigene Daten sichern und die passende Originalfirmware sowie Wiederherstellungsmöglichkeit bereithalten. Keine Installation wurde vorgenommen. Die .fwsc-Datei enthält App und Loader. Nur das Paket verwenden, keine einzelnen Binärdateien. Für den mitgelieferten USB-MIDI-Installer siehe base/tools/fm1_install.py und base/README.md. Er benötigt mido und python-rtmidi. Keine erzwungene Installation bei Modell- oder Flashabweichungen. Die ursprüngliche HYP-1-Website installiert eine andere Firmware.

## Entwicklung und Tests

Upstream [HYP-1](https://github.com/RustyPawz/fm1-HYP1) 825bf72f1748a8f3db25edc12b9147e12799e5a6, fm1-base 3ae2a65ddd02e15bf9ce925b5a7136d5d207ee25 und felucca-bsp f878800967e66e721dfbc9a4f5fe1835772ae8fc sind als Quellkopien enthalten. Lizenztexte und Credits stehen in LICENSING.md und base/LICENSING.md. RAVE-1 ergänzt in app/rave.h die Set-Steuerung, in app/ui.c das Bedienkonzept, in app/dsp/amb.c Bass-Gates, Kick-Delay, Pluck und Motivspeicher. Die Klangprofile teilen Synthesestimmen. Die Musik entsteht lokal.

Die Werkzeugvoraussetzungen stehen in BUILDING.md aus dem Ursprungsprojekt. Der Submodul-Schritt entfällt. Python mit Pillow, für Web Emscripten und für Hardware die JieLi-Toolchain und die drei AC79-SDK-Dateien bereitstellen. Auf macOS benötigt der Firmware-Build Docker. Im RAVE-1-Verzeichnis ausführen.

```sh
./build.sh --host
mkdir -p app/build/check app/build/endless
app/build/host/rave_host tests/rave.amb app/build/check
app/build/host/rave_host tests/endless.amb app/build/endless
./build.sh --web
python3 standalone.py
node tests/host/emu_test.mjs app/build/emu/app.wasm
./build.sh --release 1.0.0
shasum -a 256 -c SHA256SUMS
```

Der letzte Befehl prüft die gelieferten Dateien. Die neu gebaute Firmware liegt in app/build/rave-1.0.0.fwsc. Der Hosttest prüft Start, Stop, Neustart, Tempo, Makro, Mutes, Stil- und Moduswechsel. Der dreistündige AUTO-Lauf erreichte Track 32. Die Tests messen keine CPU-Auslastung auf dem FM-1. Vor dem ersten Live-Einsatz alle Profile und insbesondere gleichzeitige Effekte auf Aussetzer prüfen.
