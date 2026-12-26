# MEGA-RAW

**RetroAchievements on the original Mega Drive — no emulator, no ROM patch.**

One of four tools for RetroAchievements on real hardware:
NES · Super Nintendo · Mega Drive · Saturn → [all projects](https://liquid-wq.github.io/)

MEGA-RAW brings RetroAchievements to the original Mega Drive console. The game
runs on the real console, the Mega EverDrive simply takes the place of the
cartridge. A custom FPGA core on the EverDrive identifies the game by itself,
shows your achievements right on the TV and brings its own in-game save state
menu along.

**Project page: https://liquid-wq.github.io/mega-raw/**

![An achievement popping up on the TV while the game runs](https://raw.githubusercontent.com/liquid-wq/mega-raw/198f48a670048f26907401fd8e25bb06912daf56/docs/megaraw_popup.gif)

*An achievement popping up on the console's own picture.*

![Detecting the running cartridge](docs/megaraw_uebersicht.gif)

*Log in, start a game, and it identifies itself.*

*Deutsche Fassung weiter unten.*

---

## What's new in 2.2.5

* **Improved achievement engine.** Achievements are evaluated with an improved
  engine, and more kinds of achievements are supported.
* **Options at a glance.** The options are now a simple drop-down menu: popup,
  language and more, one click each.
* **Messages in your language.** News inside MEGA-RAW can now appear in all seven
  languages.

## What's new in 2.2.4

* **Updates from within the tool.** Because of the current update frequency,
  updating is now built into MEGA-RAW. When a new version is out, the notice
  offers "Update now": MEGA-RAW downloads the new version, checks it, replaces
  itself and restarts. Nothing has to be downloaded from GitHub by hand any
  more; settings and login are kept. If the core on the SD card needs an
  update, MEGA-RAW asks you to set up the mapper.
* **Achievements unlock reliably.** Achievements with alternative
  conditions are supported, for example "Sliding Professional" in Gunstar Heroes.
* **RAM monitoring starts in time.** The RAM monitoring starts right at the
  beginning of the game, for example in Michael Jackson's Moonwalker.

Tested on the Mega EverDrive CORE.

## What's new in 2.2.2

* **RAM monitoring starts reliably.** MEGA-RAW waits until the game is running
  and then starts the RAM monitoring. Until then the log shows "Value readout: waiting
  for the game to run ...". Tested on the Mega EverDrive CORE; on the PRO this
  is still experimental.

## What's new in 2.2.1

* **Games keep running.** New core for demanding games, for example Comix Zone.
* **Sega CD games start normally.** Folders with Sega CD games stay free of the
  MEGA-RAW core, and a core that was already placed there is removed when you
  set up the SD card again.
* **Mega EverDrive PRO:** new core for the PRO, please report how it works for
  you. The MEGA-RAW in-game menu is not available on the PRO yet.

After updating, run **Set up mapper on SD card** once so the new core is on
your SD card.

## What's new in 2.2.0

**Popups via the OSSC with [RAW-BEAM](https://liquid-wq.github.io/raw-beam/).** With an
OSSC running RAW-BEAM and a USB-Blaster on its JTAG port, your achievements appear
right in the OSSC picture, without pausing the game.

* **Achievement list, live in-game.** Press OK on the OSSC remote and the
  achievement list of the current game opens on top of the picture. Scroll
  through it, open the details, see what is unlocked. BACK closes it.
* **Choose your popup.** Options → "Popup": via the OSSC
  (RAW-BEAM), in the game via the EverDrive (CORE only, for everyone without an
  OSSC), or off. Only one is active, so nothing pops up twice. After the update MEGA-RAW
  asks you once.
* **Clear status.** A coloured dot shows at a glance whether the EverDrive and
  the OSSC are connected. If the USB-Blaster has the wrong driver, MEGA-RAW
  says so. The log only notes changes.

## What's new in 2.1.0

**The highlight: your achievements now appear right in the game.** No more looking at the PC
or the tool while you play.

* **Achievement popup in the game.** When you unlock an achievement, a banner
  with its title flies in on the console's own picture. The game holds for about
  three seconds and then carries on by itself. The popup waits for a calm
  moment, so it does not interrupt a jump. If you'd rather not have it, you can
  switch it under Options → "Popup".
* **Starts by itself.** Connect the EverDrive, start a game, and MEGA-RAW
  detects it and starts monitoring. No button to press.
* **SD card setup over USB.** The SD card stays in the EverDrive. MEGA-RAW
  finds the right folders by itself, shows them for confirmation and only
  touches folders where the core is missing or outdated.

## How it works

A custom FPGA core on the Mega EverDrive takes the place of the standard
mapper. While you play, it hands the values the achievements need to your PC
over USB, and MEGA-RAW checks the RetroAchievements conditions there.

- **Nothing is patched.** The game runs unmodified, and nothing is written
  back into it.
- **Automatic detection.** The game is recognised by itself, no ROM folder and
  no manual selection needed.
- **Achievement popup** on the TV, in the same look in every game.
- **Save state menu** — replacing the cartridge mapper normally costs you the
  EverDrive's in-game menu. MEGA-RAW brings its own along instead, built from
  scratch: it saves the complete state of the console and puts it back exactly
  as it was. Start + Down opens it over the running game: CONTINUE, SAVE, LOAD,
  EXIT. Four slots per game, stored as files on the SD card, so they survive
  switching the console off.

### Known limits

A few games cannot open the menu, and sound is not part of a save state.

Some games use the Start button themselves. If **Continue** does not react in
the menu, confirm with **C** instead.

## Requirements

- Mega EverDrive CORE (Krikzz) — this is what MEGA-RAW is developed and tested on.
- Mega EverDrive PRO — experimental. Achievements work there according to
  tester feedback; the in-game menu and the popup are not available on the PRO
  yet. Feedback is welcome as a
  [GitHub Issue](https://github.com/liquid-wq/mega-raw/issues).
- Other models are untested.
- Original Mega Drive / Genesis hardware
- USB connection between EverDrive and PC
- Windows
- A free RetroAchievements account
- Optional, for popups via the OSSC: an OSSC with
  [RAW-BEAM](https://liquid-wq.github.io/raw-beam/) and a USB-Blaster on its
  JTAG port (driver libusb-win32, e.g. installed with Zadig)

## Setup

1. Download the latest release, unpack it and start `mega-raw.exe`.
2. The first-run setup asks for your language and how achievements should
   appear on your TV, then offers **Set up mapper on SD card**. Switch the console on, leave it in the EverDrive menu and connect
   the EverDrive by USB. MEGA-RAW then sets up the SD card by itself. Without a
   USB connection it asks for the SD card in a card reader instead. This can
   also be done later from the main window.
3. Log in with your RetroAchievements account. With **Stay logged in** the
   program signs you in by itself next time; your password is not stored.
4. Start a game from the EverDrive menu. MEGA-RAW detects it and starts
   monitoring.

**Updating from 2.1.0:** replace `mega-raw.exe` with the new one and start it.
The SD card stays as it is.

**Updating from 2.0.0:** start the new `mega-raw.exe` and run **Set up mapper
on SD card** once. The popup needs the new core on the SD card.

## Hardcore mode

Hardcore is planned, but not active yet. RetroAchievements only counts Hardcore
unlocks from clients it has approved, and a client has to be publicly available
for at least six months before it can be considered. MEGA-RAW is still too new
for that, and it also has to pass a set of checks by RetroAchievements. Until
then, every unlock is recorded as Softcore.

The groundwork is already in place: MEGA-RAW checks your setup before and during
a session. If the EverDrive's in-game menu or cheats are enabled, it says so and
stays in Softcore.

## Older versions

The Qt version (1.x) and the first version from July 2026, which worked with
patched ROMs, are kept in the `legacy` folder and in the older releases. They
are no longer developed.

## License

MEGA-RAW is free to use. The source is public to read and audit, but it is not
open source — see [LICENSE](LICENSE).

Third-party components are listed in
[THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt).

## Related

There are counterparts for the NES, the Super Nintendo and the Saturn:
[RAW-NES](https://github.com/liquid-wq/raw-nes),
[RAW-SNES](https://github.com/liquid-wq/raw-snes) and
[RAW-TURN](https://github.com/liquid-wq/raw-turn).

Built by [Liqui](https://github.com/liquid-wq).

---

# MEGA-RAW (deutsch)

**RetroAchievements auf dem originalen Mega Drive — kein Emulator, kein
ROM-Patch.**

Eines von vier Werkzeugen für RetroAchievements auf echter Hardware:
NES · Super Nintendo · Mega Drive · Saturn → [alle Projekte](https://liquid-wq.github.io/)

MEGA-RAW bringt RetroAchievements auf die originale Mega-Drive-Konsole. Das
Spiel läuft auf der echten Konsole, das Mega EverDrive nimmt einfach den Platz
der Kassette ein. Ein eigener FPGA-Kern auf dem EverDrive erkennt das Spiel
selbst, zeigt Achievements direkt im Fernsehbild und bringt ein eigenes
Ingame-Menü für Speicherstände mit.

**Projektseite: https://liquid-wq.github.io/mega-raw/**

## Neu in 2.2.5

* **Verbesserte Achievement-Engine.** Achievements werden mit einer verbesserten
  Engine ausgewertet, und mehr Arten von Achievements werden unterstützt.
* **Optionen auf einen Blick.** Die Optionen sind jetzt ein einfaches
  Aufklappmenü: Popup, Sprache und mehr, jeweils mit einem Klick.
* **Nachrichten in deiner Sprache.** Neuigkeiten in MEGA-RAW können jetzt in allen
  sieben Sprachen erscheinen.

## Neu in 2.2.4

* **Updates direkt im Tool.** Wegen der aktuellen Update-Häufigkeit ist die
  Update-Möglichkeit jetzt in MEGA-RAW eingebaut. Ist eine neue Version
  erschienen, bietet der Hinweis „Jetzt aktualisieren“ an: MEGA-RAW lädt die
  neue Version herunter, prüft sie, ersetzt sich selbst und startet neu. Von
  GitHub muss nichts mehr von Hand geladen werden; Einstellungen und Login
  bleiben erhalten. Braucht der Kern auf der SD-Karte ein Update, bittet
  MEGA-RAW darum, den Mapper einzurichten.
* **Achievements werden zuverlässig freigeschaltet.** Achievements mit
  alternativen Bedingungen werden unterstützt, zum Beispiel „Sliding
  Professional“ in Gunstar Heroes.
* **RAM-Überwachung startet rechtzeitig.** Die RAM-Überwachung startet gleich zu
  Spielbeginn, zum Beispiel bei Michael Jackson's Moonwalker.

Getestet auf dem Mega EverDrive CORE.

## Neu in 2.2.2

* **RAM-Überwachung startet zuverlässig.** MEGA-RAW wartet, bis das Spiel läuft,
  und startet dann die RAM-Überwachung. Bis dahin steht im Log „Werte-Auslesung:
  warte, bis das Spiel läuft ...“. Getestet auf dem Mega EverDrive CORE; auf dem
  PRO ist das noch experimentell.

## Neu in 2.2.1

* **Spiele laufen durch.** Neuer Kern für anspruchsvolle Spiele, zum Beispiel
  Comix Zone.
* **Sega-CD-Spiele starten normal.** Ordner mit Sega-CD-Spielen bleiben ohne
  MEGA-RAW-Kern; ein dort schon liegender Kern wird beim erneuten Einrichten
  entfernt.
* **Mega EverDrive PRO:** neuer Kern für den PRO, bitte meldet, wie er bei euch
  läuft. Das MEGA-RAW-Ingame-Menü gibt es auf dem PRO noch nicht.

Nach dem Update einmal **Mapper auf SD-Karte einrichten** ausführen, damit der
neue Kern auf der SD-Karte liegt.

## Neu in 2.2.0

**Popups über das OSSC mit [RAW-BEAM](https://liquid-wq.github.io/raw-beam/).** Mit einem
OSSC mit RAW-BEAM und einem USB-Blaster an dessen JTAG-Anschluss erscheinen deine
Achievements direkt im Bild des OSSC, ohne dass das Spiel anhält.

* **Achievement-Liste, live im Spiel.** OK auf der OSSC-Fernbedienung öffnet die
  Achievement-Liste des laufenden Spiels über dem Bild. Durchblättern,
  Einzelheiten öffnen, sehen, was freigeschaltet ist. BACK schließt sie.
* **Popup-Weg wählen.** Optionen → „Popup": über
  das OSSC (RAW-BEAM), im Spiel über das EverDrive (nur CORE, für alle ohne
  OSSC) oder aus. Es ist immer nur einer aktiv, nichts erscheint doppelt. Nach dem Update
  fragt MEGA-RAW einmal nach.
* **Klare Anzeige.** Ein farbiger Punkt zeigt auf einen Blick, ob EverDrive und
  OSSC verbunden sind. Hat der USB-Blaster den falschen Treiber, sagt MEGA-RAW
  das. Das Log nennt nur noch Änderungen.

## Neu in 2.1.0

**Das Highlight: Deine Achievements erscheinen jetzt direkt im Spiel.** Kein Blick mehr auf
den PC oder das Tool nötig, während du spielst.

* **Achievement-Popup im Spiel.** Bei einer Freischaltung fliegt ein Banner
  mit dem Titel ins Bild der Konsole. Das Spiel hält dafür etwa drei Sekunden
  an und läuft dann von selbst weiter. Das Popup wartet auf einen ruhigen
  Moment und unterbricht keinen Sprung. Wer es nicht möchte, kann es unter
  Optionen → „Popup" umstellen.
* **Startet von selbst.** EverDrive anschließen, Spiel starten – MEGA-RAW
  erkennt es und startet die Überwachung. Kein Knopfdruck nötig.
* **SD-Karte über USB einrichten.** Die Karte bleibt im EverDrive. MEGA-RAW
  findet die richtigen Ordner selbst, zeigt sie zur Bestätigung und ändert nur
  Ordner, in denen der Kern fehlt oder veraltet ist.

## Wie es funktioniert

Ein eigener FPGA-Kern auf dem Mega EverDrive ersetzt den Standard-Mapper.
Während du spielst, gibt er die Werte, die die Achievements brauchen, per USB
an den PC weiter, und MEGA-RAW prüft dort die Bedingungen von
RetroAchievements.

- **Nichts wird gepatcht.** Das Spiel läuft unverändert, und es wird nichts
  hineingeschrieben.
- **Automatische Erkennung.** Das Spiel wird von selbst erkannt, kein
  ROM-Ordner und keine Auswahl von Hand nötig.
- **Achievement-Popup** im Fernsehbild, in jedem Spiel gleich.
- **Speicherstand-Menü** — wer den Kassetten-Mapper ersetzt, verliert damit
  normalerweise das Ingame-Menü des EverDrive. MEGA-RAW bringt deshalb ein
  eigenes mit, komplett selbst gebaut: Es sichert den vollständigen Zustand der
  Konsole und stellt ihn exakt wieder her. Start + Runter öffnet es über dem
  laufenden Spiel: CONTINUE, SAVE, LOAD, EXIT. Vier Slots je Spiel, als Dateien
  auf der SD-Karte, sie überleben also das Ausschalten.

### Bekannte Einschränkungen

Bei einigen wenigen Spielen lässt sich das Menü nicht öffnen, und der Ton ist
nicht Teil eines Speicherstands.

Manche Spiele belegen die Start-Taste selbst. Reagiert **CONTINUE** im Menü
nicht, stattdessen mit **C** bestätigen.

## Voraussetzungen

- Mega EverDrive CORE (Krikzz) — darauf wird entwickelt und getestet.
- Mega EverDrive PRO — testweise. Achievements funktionieren dort laut
  Rückmeldung eines Testers; Ingame-Menü und Popup gibt es auf dem PRO noch
  nicht. Rückmeldungen gern als
  [GitHub Issue](https://github.com/liquid-wq/mega-raw/issues).
- Andere Modelle sind ungetestet.
- Original Mega Drive / Genesis
- USB-Verbindung zwischen EverDrive und PC
- Windows
- Ein kostenloses RetroAchievements-Konto
- Optional, für Popups über das OSSC: ein OSSC mit
  [RAW-BEAM](https://liquid-wq.github.io/raw-beam/) und ein USB-Blaster an
  dessen JTAG-Anschluss (Treiber libusb-win32, z. B. mit Zadig)

## Einrichtung

1. Die aktuelle Fassung herunterladen, entpacken und `mega-raw.exe` starten.
2. Die Ersteinrichtung fragt nach der Sprache und danach, wie Achievements auf
   dem Fernseher erscheinen sollen, und bietet dann **Mapper auf SD-Karte
   einrichten** an. Konsole einschalten, im EverDrive-Menü lassen und das
   EverDrive per USB verbinden – MEGA-RAW richtet die Karte dann selbst ein.
   Ohne USB-Verbindung fragt es stattdessen nach der SD-Karte im Kartenleser.
   Das geht auch später im Hauptfenster.
3. Mit dem RetroAchievements-Konto anmelden. Mit **Eingeloggt bleiben** meldet
   sich das Programm beim nächsten Start selbst an; das Passwort wird nicht
   gespeichert.
4. Ein Spiel im EverDrive-Menü starten. MEGA-RAW erkennt es und startet die
   Überwachung.

**Update von 2.1.0:** `mega-raw.exe` durch die neue ersetzen und starten. Die
SD-Karte bleibt, wie sie ist.

**Update von 2.0.0:** die neue `mega-raw.exe` starten und einmal **Mapper auf
SD-Karte einrichten** ausführen. Das Popup braucht den neuen Kern auf der Karte.

## Hardcore-Modus

Hardcore ist geplant, aber noch nicht aktiv. RetroAchievements wertet
Hardcore-Freischaltungen nur von Programmen, die es freigegeben hat, und ein
Programm muss dafür mindestens sechs Monate öffentlich verfügbar sein. Dafür ist
MEGA-RAW noch zu neu, außerdem muss es eine Reihe von Prüfungen durch
RetroAchievements bestehen. Bis dahin wird jede Freischaltung als Softcore gebucht.

Die Grundlage ist schon vorhanden: MEGA-RAW prüft die Einrichtung vor und während
einer Sitzung. Sind das Ingame-Menü oder Cheats des EverDrive eingeschaltet, weist
MEGA-RAW darauf hin und bleibt bei Softcore.

## Ältere Fassungen

Die Qt-Fassung (1.x) und die erste Fassung vom Juli 2026, die mit gepatchten
ROMs arbeitete, liegen im Ordner `legacy` und in den älteren Releases. Sie
werden nicht mehr weiterentwickelt.

## Lizenz

MEGA-RAW ist kostenlos nutzbar. Der Quelltext ist öffentlich einsehbar und
prüfbar, aber nicht Open Source — siehe [LICENSE](LICENSE).

Fremde Bestandteile sind in
[THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt) aufgeführt.

## Verwandte Projekte

Gegenstücke gibt es für NES, Super Nintendo und Saturn:
[RAW-NES](https://github.com/liquid-wq/raw-nes),
[RAW-SNES](https://github.com/liquid-wq/raw-snes) und
[RAW-TURN](https://github.com/liquid-wq/raw-turn).

Gebaut von [Liqui](https://github.com/liquid-wq).
