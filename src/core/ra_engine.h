// Auswertung der Achievement-Bedingungen mit rcheevos, der offiziellen
// Bibliothek von RetroAchievements, und Aufbau des Spiels aus den Set-Daten.
#pragma once
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include "json.h"

struct rc_trigger_t;

// RA nennt die Bytes jedes Worts vertauscht: RA-Adresse 0 liegt auf $FF0001.
uint32_t ra_byte_to_phys(uint32_t ra_addr);

// Alle Adressen, die diese Bedingungen brauchen, aufsteigend.
std::vector<uint32_t> collect_addresses(const std::vector<std::string>& memaddrs);

using RamMap = std::unordered_map<uint32_t, int>;

class AchievementRuntime {
public:
    // Liefert das Byte an einer physischen Adresse.
    using Lesen = uint8_t (*)(uint32_t phys, void* ud);

    explicit AchievementRuntime(const std::string& memaddr);

    // Nicht auswertbar: fehlerhaft, ausserhalb des Arbeitsspeichers oder mit
    // Verweis (AddAddress), dessen Ziel erst zur Laufzeit feststeht.
    bool unsupported() const { return trigger_ == nullptr; }

    // Bilder fehlen: Trefferzaehler auf 0. Verglichen wird das naechste Bild
    // weiter mit dem letzten gueltigen.
    void treffer_loeschen();
    // Das naechste Bild dient nur als Ausgangswert.
    void vorgaenger_vergessen() { anfang_ = true; }

    // Je Bild einmal. true = Achievement loest jetzt aus.
    bool update(Lesen lesen, void* ud);
    bool update(const RamMap& ram);

private:
    std::vector<std::max_align_t> puffer_;
    rc_trigger_t* trigger_ = nullptr;
    bool anfang_ = true;
};
struct AchievementInfo {
    long long id = 0;
    std::string title;
    std::string desc;
    int points = 0;
    std::string mem;
    std::string badge;
    bool triggered = false;
    bool owned = false;   // war schon vor Monitor-Start freigeschaltet (RA-Unlocks)
    std::shared_ptr<AchievementRuntime> rt;
    bool unsupported = false;
};

struct Game {
    std::string name;
    long long gameid = 0;
    std::string md5;
    bool no_set = false;
    bool valid = false; // false = Python "None" (kein Patch/keine Daten)
    std::vector<AchievementInfo> achievements;
    std::map<uint32_t, int> addr_map;                 // phys-Adresse -> BRAM-Offset (ungerade, 1,3,5,...)
    std::vector<std::pair<uint32_t, int>> addr_list;   // fuer build_stub: (phys-Adresse, nbytes=1)
    long long raw_core = 0;
    long long n_unsupported = 0;
};

// patch: bereits abgerufene PatchData (z.B. via RaClient::ra_patch). Reine
// Logik, kein Netzwerkzugriff
Game build_game_from_patch(long long gid, const std::string& md5, const std::optional<Json>& patch);
