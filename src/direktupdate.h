#pragma once
#include <filesystem>
#include <string>
#include <vector>
#include <functional>

namespace direktupdate {
using Bytes = std::vector<unsigned char>;
struct Paket { std::string url, digest; size_t groesse=0; };
Paket ReleasePruefen(const std::string& json, const std::string& version);
std::string Sha256(const Bytes& bytes);
Bytes ExeAusZip(const Bytes& zip, const std::string& digest);
// Wartet auf den alten Prozess und startet den verifizierten Nachfolger.
void Vorbereiten(const std::string& version, int build);
// Vor dem GUI-Start aufrufen. -1 bedeutet normalen Programmstart.
int HelferStart();
void StartBestaetigen();
bool StartPruefung();
bool MapperOffen();
void MapperErledigt();
bool Zurueckgerollt();

struct Ablauf {
    std::function<bool()> sichern, installieren, starten, bestaetigt;
    std::function<bool()> stoppen, zurueck;
};
enum class Ergebnis { Fertig, Unveraendert, Zurueck, RettungNoetig };
// Dateitausch und Rollback sind dieselbe Zustandsmaschine in Tool und Probe.
inline Ergebnis Tauschen(Ablauf a) {
    auto sicher=[](const std::function<bool()>& f){try{return f();}catch(...){return false;}};
    if (!sicher(a.sichern)) return Ergebnis::Unveraendert;
    if (!sicher(a.installieren)) return sicher(a.zurueck)?Ergebnis::Zurueck:Ergebnis::RettungNoetig;
    if (sicher(a.starten) && sicher(a.bestaetigt)) return Ergebnis::Fertig;
    if (!sicher(a.stoppen)) return Ergebnis::RettungNoetig;
    return sicher(a.zurueck)?Ergebnis::Zurueck:Ergebnis::RettungNoetig;
}
}
