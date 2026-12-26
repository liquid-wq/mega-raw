#include "ra_engine.h"

#include <cctype>
#include <fstream>

#include "rc_adressen.h"

uint32_t ra_byte_to_phys(uint32_t ra_addr) {
    return 0xFF0000u + ((ra_addr & 0xFFFF) ^ 1);
}

namespace {

struct Lesezugriff {
    AchievementRuntime::Lesen lesen;
    void* ud;
};

uint32_t RC_CCONV Speicher(uint32_t adresse, uint32_t bytes, void* ud) {
    const auto* z = static_cast<const Lesezugriff*>(ud);
    uint32_t wert = 0;
    for (uint32_t i = 0; i < bytes; ++i) {
        const uint32_t a = adresse + i;
        if (a <= 0xFFFF) wert |= (uint32_t)z->lesen(ra_byte_to_phys(a), z->ud) << (8 * i);
    }
    return wert;
}

struct Sammler {
    std::set<uint32_t> noetig;
    bool ausserhalb = false;
};

void Sammeln(uint32_t adresse, uint32_t bytes, uint32_t, void* ud) {
    auto* s = static_cast<Sammler*>(ud);
    for (uint32_t i = 0; i < bytes; ++i) {
        const uint32_t a = adresse + i;
        if (a > 0xFFFF) { s->ausserhalb = true; return; }
        s->noetig.insert(ra_byte_to_phys(a));
    }
}

// Ein Doppelpunkt steht nur hinter dem Kennbuchstaben einer Bedingung.
bool HatVerweis(const std::string& mem) {
    return mem.find("I:") != std::string::npos || mem.find("i:") != std::string::npos;
}

rc_trigger_t* TriggerLesen(const std::string& mem, std::vector<std::max_align_t>& puffer, Sammler& s) {
    if (mem.find_first_not_of(" \t\r\n") == std::string::npos || HatVerweis(mem)) return nullptr;
    const int n = rc_trigger_size(mem.c_str());
    if (n < 0) return nullptr;
    puffer = std::vector<std::max_align_t>((size_t)n / sizeof(std::max_align_t) + 1);
    rc_trigger_t* t = rc_parse_trigger(puffer.data(), mem.c_str(), nullptr, 0);
    if (!t) return nullptr;
    rawnes_trigger_adressen(t, &Sammeln, &s);
    return s.ausserhalb ? nullptr : t;
}

uint8_t AusRamMap(uint32_t phys, void* ud) {
    const auto* ram = static_cast<const RamMap*>(ud);
    const auto it = ram->find(phys);
    return it != ram->end() ? (uint8_t)it->second : 0;
}

} // namespace

std::vector<uint32_t> collect_addresses(const std::vector<std::string>& memaddrs) {
    std::set<uint32_t> alle;
    for (const auto& mem : memaddrs) {
        std::vector<std::max_align_t> puffer;
        Sammler s;
        if (TriggerLesen(mem, puffer, s)) alle.insert(s.noetig.begin(), s.noetig.end());
    }
    return {alle.begin(), alle.end()};
}

AchievementRuntime::AchievementRuntime(const std::string& memaddr) {
    Sammler s;
    trigger_ = TriggerLesen(memaddr, puffer_, s);
}

void AchievementRuntime::treffer_loeschen() {
    if (trigger_) rawnes_treffer_loeschen(trigger_);
}

bool AchievementRuntime::update(Lesen lesen, void* ud) {
    if (!trigger_) return false;
    Lesezugriff z{lesen, ud};
    if (!anfang_) return rc_evaluate_trigger(trigger_, &Speicher, &z, nullptr) == RC_TRIGGER_STATE_TRIGGERED;
    // Erstes Bild: Werte uebernehmen, sonst gilt der erste Wert als Aenderung.
    // Danach nur feststellen, ob die Bedingung schon erfuellt ist.
    const auto vorher = trigger_->state;
    rc_evaluate_trigger(trigger_, &Speicher, &z, nullptr);
    rawnes_treffer_loeschen(trigger_);
    trigger_->state = vorher;
    if (rc_evaluate_trigger(trigger_, &Speicher, &z, nullptr) == RC_TRIGGER_STATE_TRIGGERED)
        trigger_->state = RC_TRIGGER_STATE_ACTIVE;
    rawnes_treffer_loeschen(trigger_);
    anfang_ = false;
    return false;
}

bool AchievementRuntime::update(const RamMap& ram) {
    return update(&AusRamMap, const_cast<RamMap*>(&ram));
}
namespace {
std::string json_get_string(const Json& obj, const std::string& key, const std::string& def) {
    const Json* v = obj.find(key);
    if (!v || v->is_null() || v->type() != Json::Type::String) return def;
    return v->as_string();
}
long long json_get_int(const Json& obj, const std::string& key, long long def) {
    const Json* v = obj.find(key);
    if (!v || v->is_null() || v->type() != Json::Type::Int) return def;
    return v->as_int();
}
std::string to_lower(const std::string& s) {
    std::string r = s;
    for (auto& c : r) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return r;
}
bool json_truthy(const std::optional<Json>& j) {
    if (!j.has_value() || j->is_null()) return false;
    if (j->type() == Json::Type::Object && j->entries().empty()) return false;
    if (j->type() == Json::Type::Array && j->items().empty()) return false;
    return true;
}
} // namespace

Game build_game_from_patch(long long gid, const std::string& md5, const std::optional<Json>& patch_opt) {
    Game g;
    if (!json_truthy(patch_opt)) return g; // valid=false -> Python None

    const Json& patch = *patch_opt;
    std::string title = json_get_string(patch, "Title", "#" + std::to_string(gid));

    if (to_lower(title).find("unsupported game version") != std::string::npos) {
        g.valid = true;
        g.name = title; g.gameid = gid; g.md5 = md5; g.no_set = true;
        g.raw_core = 0; g.n_unsupported = 0;
        return g;
    }

    std::vector<AchievementInfo> achs;
    long long raw_core = 0, n_unsupported = 0;
    const Json* achs_json = patch.find("Achievements");
    if (achs_json && achs_json->type() == Json::Type::Array) {
        for (const auto& ac : achs_json->items()) {
            long long flags = json_get_int(ac, "Flags", -1); // fehlt -> nie ==3
            long long id = json_get_int(ac, "ID", 0);
            if (flags != 3 || id >= 101000000) continue;
            raw_core += 1;
            std::string mem = json_get_string(ac, "MemAddr", "");
            auto rt = std::make_shared<AchievementRuntime>(mem);
            if (rt->unsupported()) {
                n_unsupported += 1;
                std::ofstream dbg("ra_debug.txt", std::ios::app);
                if (dbg) dbg << "UNSUPPORTED [" << id << "] "
                             << json_get_string(ac, "Title", "") << ": " << mem << "\n";
            }
            AchievementInfo ai;
            ai.id = id;
            ai.title = json_get_string(ac, "Title", "");
            ai.desc = json_get_string(ac, "Description", "");
            ai.points = static_cast<int>(json_get_int(ac, "Points", 0));
            ai.mem = mem;
            ai.badge = json_get_string(ac, "BadgeName", "");
            ai.triggered = false;
            ai.rt = rt;
            ai.unsupported = rt->unsupported();
            achs.push_back(std::move(ai));
        }
    }

    std::vector<std::string> mems;
    for (const auto& a : achs) mems.push_back(a.mem);
    auto phys = collect_addresses(mems);

    std::map<uint32_t, int> addr_map;
    std::vector<std::pair<uint32_t, int>> addr_list;
    int b = 1;
    for (uint32_t a : phys) {
        addr_map[a] = b;
        b += 2;
        addr_list.emplace_back(a, 1);
    }

    g.valid = true;
    g.name = title; g.gameid = gid; g.md5 = md5;
    g.achievements = std::move(achs);
    g.addr_map = std::move(addr_map);
    g.addr_list = std::move(addr_list);
    g.raw_core = raw_core;
    g.n_unsupported = n_unsupported;
    return g;
}
