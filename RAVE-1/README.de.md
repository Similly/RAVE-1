# RAVE-1 · 2.0.0 für den M-VAVE FM-1

Entwicklungsbuild 31063053 · Paketkennung FM-1_91020000 · GPL-3.0-only

## Sofort ausprobieren

RAVE-1.html in Chrome öffnen und einmal „Switch on“ drücken. Die Datei enthält WASM und AudioWorklet. Falls der Browser lokale Dateien einschränkt, im Paketordner `python3 -m http.server 8249 --bind 127.0.0.1` starten und http://127.0.0.1:8249/RAVE-1.html öffnen. Die HTML-Datei wurde über localhost geprüft. RAVE-1.wav enthält die ersten 19,5 Sekunden eines Simulatorlaufs.

**Am Gerät vor dem Einschalten MASTER niedrig stellen.** Die Musik beginnt direkt in JAM bei 142 BPM, F-Moll, Acid Techno. PLAY stoppt mit ausklingenden Effekten und startet erneut. Im Browser entspricht das der Leertaste. HOME bringt dich zur Jam-Ansicht zurück.

## Die erste Session

1. SELECT bestimmt das Zieltempo von 70 bis 190 BPM. Das Display zeigt das aktuelle Tempo groß an. Die Rampe dauert zunächst 16 Takte und läuft in ganzen BPM. Externe MIDI-Clock hat Vorrang.
2. ENERGY steuert Drums, Bass, Rumble und Drive. ACID regelt Pegel, Filter, Resonanz, Akzente und Dichte. MELODY öffnet Pad und Pluck. EVOLVE bestimmt Variation und Bewegung. Null hält die Entwicklung an.
3. PRESETS wählt den nächsten Stil. ALGORITHM variiert Acid und Bass. EDIT → New track → EDIT erzeugt einen neuen Track im aktuellen Stil. Strukturelle Änderungen werden am Taktende vorbereitet. Die Mutes reagieren direkt.
4. REC hält Arrangement, Akkordwechsel und automatische Mutationen an. Modulation und Effekte laufen weiter.
5. SAVE öffnet Favorites. Slot auswählen, Save here oder Load markieren und zweimal EDIT drücken. Die Flash-Schreibpause kann hörbar sein. Auf einer Instrumentenseite mit PRESETS zwischen den zehn Slots wechseln. Das ist kein vollständiger Mitschnitt des Generatorzustands. Beim Einschalten hat das Startprofil Vorrang.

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

### Tonartwechsel

GLO → Key movement. Für JAM, AUTO und LIVE separat einstellen. Fixed hält den Grundton, Subtle wechselt alle 3–5 Tracks und Harmonic geht bei jedem Track eine Quinte aufwärts oder abwärts. Adventurous nutzt bei BREAK eine kleine Terz. Die Skala bleibt erhalten. Root legt den aktuellen Grundton und den Startwert fest.

### Einstellungen

GLO öffnet Playback. SELECT wählt eine Zeile, Regler 1 ändert den Wert und Regler 2 blättert. EDIT bestätigt Aktionen. HOME führt zurück. Warte vor dem Ausschalten, bis SAVING verschwindet. Device → Panel guide erklärt die Tasten.

### Auf HOME SEL halten und weiße Taste drücken

- 1 bis 4 schützen Drum-Pattern und Kit, Bassfigur, Acid-Figur oder Pad-Sound vor automatischem Austausch. Harmonie und übergreifende Mixbewegungen bleiben aktiv.
- 5 wechselt JAM → LIVE → AUTO → JAM. Zweimal drücken für AUTO. JAM erzeugt fortlaufend Tracks im gewählten Stil. LIVE hält die Arrangement-Automatik an. AUTO wählt passende Folgetracks und passt das Tempo an.
- 6 wechselt die Rampenlänge zwischen 16, 32, 64, 0, 4 und 8 Takten. Null bedeutet direkt.
- 7 nimmt die letzte Acid-/Bassvariation zurück. Das Undo umfasst einen Schritt innerhalb eines Tracks.
- 8 wechselt zwischen MIX (4, 8 oder 16 Takte), BREAK (ein Takt Break, vier Takte Build, Drop in Takt sechs) und CUT (nächste Eins). PRESETS wartet 350 ms nach dem letzten Drehimpuls.

ENV, LFO, ARP, SEQ und GLO führen zu Sounds, Modulation, Melodie und Acid, Drums und Bass sowie Einstellungen. Mehrfach drücken für Unterseiten. SEQ halten für den Step-Sequencer. Mit SELECT außerhalb von HOME durch die Seiten blättern. Einige geerbte Hilfetexte und Testfälle beziehen sich auf HYP-1. Für HOME gilt diese Anleitung.

### Arrangement

Die neun Profile sind Hypnotic, Deep Techno, Hardgroove, Acid Techno, Acid Trance, Psy Trance, Hard Trance, Industrial und Hard Techno. Die Tracks dauern 160 bis 256 Takte mit null bis zwei geplanten Breaks. In AUTO wird der nächste Track 24 Takte vor dem Wechsel vorbereitet.

## Set Director und Komposition

GLO öffnen und Regler 2 zwei Schritte nach links drehen. Set director bietet sieben Verläufe für AUTO. Waves ist voreingestellt. Free folgt der bisherigen Stilreihenfolge. Diversity begrenzt Wiederholungen und Continuity bevorzugt ähnliche Tempi und Energie. Der Verlauf der letzten 16 Tracks bleibt für die laufende Session im Speicher.

Set length gilt auch für JAM und LIVE. Endless läuft unbegrenzt. Die Zeitwahl von 30 bis 180 Minuten zählt ab Wiedergabestart. PLAY pausiert die Uhr. REC lässt die Zeit weiterlaufen. Die letzten 24 Sekunden bilden das Outro. Nach SET END beginnt PLAY ein neues Set.

Von Playback führt ein Schritt nach links zu Composition. Stiltreue, Komplexität, Motivgedächtnis und Arrangement wirken ab dem nächsten Track. Die Einstellungen bleiben beim Neustart erhalten.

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
./build.sh --release 2.0.0
shasum -a 256 -c SHA256SUMS
```

Der letzte Befehl prüft die gelieferten Dateien. Die neu gebaute Firmware liegt in app/build/rave-2.0.0.fwsc. Der Hosttest prüft Start, Stop, Neustart, Tempo, Makro, Mutes, Stil- und Moduswechsel. Der dreistündige AUTO-Lauf erreichte Track 32. Die Tests messen keine CPU-Auslastung auf dem FM-1. Vor dem ersten Live-Einsatz alle Profile und insbesondere gleichzeitige Effekte auf Aussetzer prüfen.
