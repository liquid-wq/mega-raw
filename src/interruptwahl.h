#pragma once
#include <cstdint>
#include <functional>

namespace interruptwahl {
enum class Weg { Warten, VBlank, HBlank, Abbruch };
struct Probe {
    bool gueltig = false;
    uint8_t status = 0, h = 0;
    uint16_t v = 0;
};
class Wahl {
    bool vGesehen_ = false, vorher_ = false;
    Probe alt_;
    uint64_t seit_ = 0, letztesH_ = 0;
    unsigned hSchritte_ = 0;
public:
    Weg Beobachten(const Probe& p, uint64_t ms) {
        if (!p.gueltig) {
            vorher_ = false;
            hSchritte_ = 0;
            return Weg::Warten;
        }
        vGesehen_ |= (p.status & 0x30) != 0;
        if (!vorher_) {
            seit_ = ms; alt_ = p; vorher_ = true;
            return Weg::Warten;
        }
        const bool v = p.v != alt_.v;
        if (p.h != alt_.h) { ++hSchritte_; letztesH_ = ms; }
        alt_ = p;
        vGesehen_ |= v;
        if (v) return Weg::VBlank;
        if (!vGesehen_ && ms - seit_ >= 10000 && hSchritte_ >= 3 && ms - letztesH_ <= 300)
            return Weg::HBlank;
        return Weg::Warten;
    }
};
// Gemeinsame Warteschleife fuer die Einrichtung des Lesewegs.
template<class Lesen, class Uhr, class Pause, class Laeuft>
Weg Warten(Wahl& w, Lesen lesen, Uhr uhr, Pause pause, Laeuft laeuft) {
    while (laeuft()) {
        const Weg weg = w.Beobachten(lesen(), uhr());
        if (!laeuft()) return Weg::Abbruch;
        if (weg != Weg::Warten) return weg;
        pause();
    }
    return Weg::Abbruch;
}
}
