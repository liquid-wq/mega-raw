#pragma once
// Fortlaufende Build-Nummer; die Update-Pruefung vergleicht nur diese Zahl.
// Niemals Nummern wiederverwenden.
// 1-29: Qt-Fassung (1.0.0 bis 1.3.0).
// 30: 2.0.0, eigenstaendige Exe ohne Qt.
// 31: 2.1.0, Achievement-Einblendung im Spiel (CORE).
// 32: 2.2.0, RAW-BEAM ueber USB-Blaster (Popups, Achievement-Liste), Statusanzeige.
// 33: 2.2.1, Kern 142 (Neustart z. B. Comix Zone), Sega-CD-Ordner ohne Kern, Hauptspiel bei Zusatzset-Hash.
// 34: 2.2.2, Werte-Auslesung erst, wenn das Spiel Bilder liefert.
// 35: nicht vergeben.
// 36: 2.2.3, Achievements mit Alternativen ohne Grundbedingung loesen aus; Update-Hinweis nennt die Version.
// 37: 2.2.4, Update per Klick.
// 41: 2.2.5, weitere Achievement-Bedingungen, Optionen als Aufklappmenue, Nachrichten in sieben Sprachen.
#define MEGA_RAW_CPP_BUILD 41
#define MEGA_RAW_VERSION "2.2.5"
