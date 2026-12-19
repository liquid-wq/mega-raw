#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <algorithm>

namespace mapperpruefung {
using Bytes=std::vector<uint8_t>;
struct Eintrag {std::string name;uint32_t groesse=0;bool ordner=false;};
enum class Ergebnis { Unbekannt, Gleich, Abweichend };
inline std::string Klein(std::string s) {for(auto&c:s)if(c>='A'&&c<='Z')c+='a'-'A';return s;}
inline std::string Pfad(const std::string& p,const std::string& n){return p=="/"?p+n:p+"/"+n;}
inline std::string Endung(const std::string& n){auto p=n.find_last_of('.');return p==std::string::npos?"":Klein(n.substr(p));}
template<class Liste,class Lesen,class Ausgenommen,class Rom,class Cd>
Ergebnis Pruefen(const Bytes& core,const Bytes& pro,Liste liste,Lesen lesen,Ausgenommen ausgenommen,Rom rom,Cd cd) {
    if(core.empty()||pro.empty())return Ergebnis::Unbekannt;
    std::vector<std::pair<std::string,int>> offen{{"/",0}};bool gesehen=false,komplett=true;int count=0;
    while(!offen.empty()&&count++<3000){
        auto [p,t]=offen.back();offen.pop_back();std::vector<Eintrag> l;
        if(!liste(p,l))return Ergebnis::Unbekannt;
        bool hatCd=false,hatRom=false,hatKern=false;
        for(auto&e:l)if(!e.ordner){hatCd|=cd(Endung(e.name));hatRom|=rom(Endung(e.name));}
        for(auto&e:l){
            if(e.ordner){if(!ausgenommen(p,e.name)){if(t<8)offen.push_back({Pfad(p,e.name),t+1});else komplett=false;}continue;}
            auto n=Klein(e.name);if(hatCd||(n!="mega-core.x25"&&n!="mega-pro.rbf"))continue;
            hatKern=gesehen=true;const auto&soll=n=="mega-core.x25"?core:pro;
            if(e.groesse!=soll.size())return Ergebnis::Abweichend;
            Bytes ist;if(!lesen(Pfad(p,e.name),e.groesse,ist)||ist.size()!=soll.size())return Ergebnis::Unbekannt;
            if(ist!=soll)return Ergebnis::Abweichend;
        }
        if(hatRom&&!hatCd&&!hatKern)return Ergebnis::Abweichend;
    }
    return gesehen&&komplett&&offen.empty()?Ergebnis::Gleich:Ergebnis::Unbekannt;
}
}
