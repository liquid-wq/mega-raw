#include "direktupdate.h"
#include "json.h"
#include "version.h"
#include "miniz.h"
#include <windows.h>
#include <shellapi.h>
#include <winhttp.h>
#include <bcrypt.h>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <algorithm>

namespace direktupdate {
namespace fs=std::filesystem;
namespace {
constexpr size_t kMaxZip=64*1024*1024, kMaxExe=48*1024*1024;
void Bedarf(bool b,const char* s) { if(!b)throw std::runtime_error(s); }
struct H { HANDLE p=nullptr; ~H(){if(p&&p!=INVALID_HANDLE_VALUE)CloseHandle(p);} };
struct W { HINTERNET p=nullptr; ~W(){if(p)WinHttpCloseHandle(p);} };
fs::path Eigen() { std::wstring s(32768,0); DWORD n=GetModuleFileNameW(nullptr,s.data(),DWORD(s.size())); Bedarf(n&&n<s.size(),"path");s.resize(n);return s; }
std::wstring Breit(const std::string& s) { int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s.data(),int(s.size()),nullptr,0); Bedarf(n>0,"utf8"); std::wstring r(n,0);MultiByteToWideChar(CP_UTF8,0,s.data(),int(s.size()),r.data(),n);return r; }
std::string Eng(const std::wstring& s) { int n=WideCharToMultiByte(CP_UTF8,0,s.data(),int(s.size()),nullptr,0,nullptr,nullptr);std::string r(n,0);WideCharToMultiByte(CP_UTF8,0,s.data(),int(s.size()),r.data(),n,nullptr,nullptr);return r; }
std::wstring Q(const std::wstring& s) { std::wstring r=L"\"";unsigned sl=0;for(auto c:s){if(c==L'\\'){++sl;continue;}if(c==L'"')r.append(sl*2+1,L'\\');else r.append(sl,L'\\');sl=0;r+=c;}r.append(sl*2,L'\\');return r+L'"'; }
Bytes Lesen(const fs::path& p) {std::ifstream f(p,std::ios::binary|std::ios::ate);Bedarf(bool(f),"read");auto n=f.tellg();Bedarf(n>0&&n<=kMaxZip,"size");Bytes b(size_t(n),0);f.seekg(0);Bedarf(bool(f.read((char*)b.data(),b.size())),"read");return b;}
void Schreiben(const fs::path& p,const Bytes& b) {
    H h{CreateFileW(p.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr)};
    Bedarf(h.p!=INVALID_HANDLE_VALUE,"create");DWORD n=0;
    Bedarf(WriteFile(h.p,b.data(),DWORD(b.size()),&n,nullptr)&&n==b.size()&&FlushFileBuffers(h.p),"write");
}
void Marker(const fs::path& p,const std::string& s) { if(!fs::exists(p))Schreiben(p,Bytes(s.begin(),s.end())); }
bool Verschieben(const fs::path& a,const fs::path& b) { for(int i=0;i<30;i++){if(MoveFileExW(a.c_str(),b.c_str(),MOVEFILE_WRITE_THROUGH))return true;Sleep(100);}return false; }
bool Prozess(const fs::path& exe,const std::wstring& args,PROCESS_INFORMATION& pi,bool sichtbar) {
    std::wstring cmd=Q(exe.wstring())+L" "+args;
    STARTUPINFOW si{};si.cb=sizeof(si);si.dwFlags=STARTF_USESHOWWINDOW;si.wShowWindow=sichtbar?SW_SHOWNORMAL:SW_HIDE;
    return CreateProcessW(exe.c_str(),cmd.data(),nullptr,nullptr,FALSE,0,nullptr,exe.parent_path().c_str(),&si,&pi)!=FALSE;
}
Bytes Get(std::wstring url,size_t limit) {
    W session{WinHttpOpen(L"MEGA-RAW-Updater",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,0)};
    Bedarf(session.p,"network");WinHttpSetTimeouts(session.p,10000,10000,15000,15000);
    const auto anfang=GetTickCount64();
    for(int redirects=0;redirects<6;redirects++) {
        URL_COMPONENTS u{};u.dwStructSize=sizeof(u);u.dwHostNameLength=u.dwUrlPathLength=u.dwExtraInfoLength=DWORD(-1);
        Bedarf(WinHttpCrackUrl(url.c_str(),0,0,&u)&&u.nScheme==INTERNET_SCHEME_HTTPS&&u.nPort==443,"url");
        std::wstring host(u.lpszHostName,u.dwHostNameLength),path(u.lpszUrlPath,u.dwUrlPathLength);
        std::transform(host.begin(),host.end(),host.begin(),::towlower);
        Bedarf(host==L"api.github.com"||host==L"github.com"||host==L"release-assets.githubusercontent.com"||host==L"objects.githubusercontent.com","host");
        if(u.dwExtraInfoLength)path.append(u.lpszExtraInfo,u.dwExtraInfoLength);
        W con{WinHttpConnect(session.p,host.c_str(),443,0)};Bedarf(con.p,"network");
        W req{WinHttpOpenRequest(con.p,L"GET",path.c_str(),nullptr,WINHTTP_NO_REFERER,WINHTTP_DEFAULT_ACCEPT_TYPES,WINHTTP_FLAG_SECURE)};Bedarf(req.p,"network");
        DWORD policy=WINHTTP_OPTION_REDIRECT_POLICY_NEVER;Bedarf(WinHttpSetOption(req.p,WINHTTP_OPTION_REDIRECT_POLICY,&policy,sizeof(policy)),"redirect");
        Bedarf(WinHttpSendRequest(req.p,L"Accept: application/vnd.github+json\r\nX-GitHub-Api-Version: 2022-11-28\r\n",DWORD(-1),nullptr,0,0,0)&&WinHttpReceiveResponse(req.p,nullptr),"network");
        DWORD code=0,len=sizeof(code);Bedarf(WinHttpQueryHeaders(req.p,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,nullptr,&code,&len,nullptr),"status");
        if(code==301||code==302||code==303||code==307||code==308){
            wchar_t next[16384];len=sizeof(next);Bedarf(WinHttpQueryHeaders(req.p,WINHTTP_QUERY_LOCATION,nullptr,next,&len,nullptr),"redirect");url=next;continue;
        }
        Bedarf(code==200,"http");Bytes out;unsigned char block[16384];
        for(;;){DWORD n=0;Bedarf(GetTickCount64()-anfang<180000,"timeout");Bedarf(WinHttpReadData(req.p,block,sizeof(block),&n),"network");if(!n)break;Bedarf(out.size()+n<=limit,"size");out.insert(out.end(),block,block+n);}
        return out;
    }
    throw std::runtime_error("redirect");
}
std::string Text(const Json& j,const char* key) {auto p=j.find(key);Bedarf(p&&p->type()==Json::Type::String,"metadata");return p->as_string();}
bool Bool(const Json& j,const char* key) {auto p=j.find(key);Bedarf(p&&p->type()==Json::Type::Bool,"metadata");return p->as_bool();}
bool Hex(const std::string& s) {return s.size()==64&&std::all_of(s.begin(),s.end(),[](char c){return(c>='0'&&c<='9')||(c>='a'&&c<='f');});}
bool Version(const std::string& s) {return !s.empty()&&s.size()<=16&&s.front()!='.'&&s.back()!='.'&&s.find("..") == std::string::npos&&std::all_of(s.begin(),s.end(),[](char c){return(c>='0'&&c<='9')||c=='.';});}
void Identitaet(const fs::path& exe,int build,const std::string& version) {
    HMODULE h=LoadLibraryExW(exe.c_str(),nullptr,LOAD_LIBRARY_AS_DATAFILE|LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    Bedarf(h!=nullptr,"image");
    HRSRC r=FindResourceW(h,MAKEINTRESOURCEW(400),RT_RCDATA);
    HGLOBAL g=r?LoadResource(h,r):nullptr;const char* p=g?(const char*)LockResource(g):nullptr;
    std::string id=p?std::string(p,SizeofResource(h,r)):std::string();FreeLibrary(h);
    Bedarf(id=="MEGA-RAW|"+std::to_string(build)+"|"+version,"version");
}
std::wstring readyEvent;
bool ack=false;
}

std::string Sha256(const Bytes& b) {
    BCRYPT_ALG_HANDLE alg=nullptr;BCRYPT_HASH_HANDLE hash=nullptr;
    Bedarf(BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,0)==0,"sha256");
    unsigned char digest[32];NTSTATUS s=BCryptCreateHash(alg,&hash,nullptr,0,nullptr,0,0);
    if(s==0)s=BCryptHashData(hash,const_cast<PUCHAR>(b.data()),ULONG(b.size()),0);
    if(s==0)s=BCryptFinishHash(hash,digest,sizeof(digest),0);
    if(hash)BCryptDestroyHash(hash);BCryptCloseAlgorithmProvider(alg,0);Bedarf(s==0,"sha256");
    std::string out;const char* hex="0123456789abcdef";for(auto c:digest){out+=hex[c>>4];out+=hex[c&15];}return out;
}
Paket ReleasePruefen(const std::string& json,const std::string& version) {
    Bedarf(Version(version),"version");auto j=Json::parse(json);Bedarf(!Bool(j,"draft")&&!Bool(j,"prerelease")&&Text(j,"tag_name")=="fpga-v"+version,"release");
    auto a=j.find("assets");Bedarf(a&&a->type()==Json::Type::Array,"assets");Paket out;int treffer=0;
    const std::string name="MEGA-RAW-"+version+".zip";
    for(auto& x:a->items())if(Text(x,"name")==name){
        ++treffer;auto n=x.find("size");Bedarf(n&&n->type()==Json::Type::Int&&n->as_int()>0&&n->as_int()<=kMaxZip,"size");out.groesse=size_t(n->as_int());
        Bedarf(Text(x,"state")=="uploaded","asset");out.digest=Text(x,"digest");Bedarf(out.digest.substr(0,7)=="sha256:"&&Hex(out.digest.substr(7)),"digest");out.digest.erase(0,7);
        out.url=Text(x,"browser_download_url");Bedarf(out.url=="https://github.com/liquid-wq/mega-raw/releases/download/fpga-v"+version+"/"+name,"asset url");
    }
    Bedarf(treffer==1,"asset count");return out;
}
Bytes ExeAusZip(const Bytes& zip,const std::string& digest) {
    Bedarf(Hex(digest)&&Sha256(zip)==digest,"digest");mz_zip_archive z{};
    Bedarf(mz_zip_reader_init_mem(&z,zip.data(),zip.size(),0),"zip");
    struct End {mz_zip_archive* z;~End(){mz_zip_reader_end(z);}} end{&z};
    int exe=-1;unsigned count=mz_zip_reader_get_num_files(&z);Bedarf(count<=64,"zip entries");
    for(unsigned i=0;i<count;i++){
        mz_zip_archive_file_stat s{};Bedarf(mz_zip_reader_file_stat(&z,i,&s),"zip stat");std::string n=s.m_filename;
        Bedarf(!n.empty()&&n.find('/')==std::string::npos&&n.find('\\')==std::string::npos&&n.find(':')==std::string::npos&&n!="..","zip path");
        if(n=="mega-raw.exe"){Bedarf(exe<0&&s.m_uncomp_size>64&&s.m_uncomp_size<=kMaxExe,"exe size");exe=int(i);}
    }
    Bedarf(exe>=0,"exe missing");size_t n=0;void* p=mz_zip_reader_extract_to_heap(&z,exe,&n,0);Bedarf(p,"extract");
    Bytes b((unsigned char*)p,(unsigned char*)p+n);mz_free(p);
    Bedarf(b.size()>64&&b[0]=='M'&&b[1]=='Z',"exe");return b;
}

void Vorbereiten(const std::string& version,int build) {
    Bedarf(build>MEGA_RAW_CPP_BUILD&&Version(version),"version");
    auto meta=Get(Breit("https://api.github.com/repos/liquid-wq/mega-raw/releases/tags/fpga-v"+version),2*1024*1024);
    auto paket=ReleasePruefen(std::string(meta.begin(),meta.end()),version);
    auto zip=Get(Breit(paket.url),kMaxZip);Bedarf(zip.size()==paket.groesse,"size");auto exe=ExeAusZip(zip,paket.digest);
    auto target=Eigen();
    std::wstring id=std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64());
    fs::path stage=target.parent_path()/(L".mega-update-"+id);
    Bedarf(fs::create_directory(stage),"directory");
    Schreiben(stage/L"new.exe",exe);Identitaet(stage/L"new.exe",build,version);
    auto helper=stage/L"runner.exe";Bedarf(CopyFileW(target.c_str(),helper.c_str(),TRUE),"helper");
    auto hash=Sha256(exe);std::wstring event=L"Local\\MegaRaw-"+id;
    H ready{CreateEventW(nullptr,TRUE,FALSE,event.c_str())};Bedarf(ready.p,"event");
    PROCESS_INFORMATION pi{};
    const auto args=L"--apply-update "+Q(target.wstring())+L" "+std::to_wstring(GetCurrentProcessId())+L" "+Q(event)+L" "+Breit(hash);
    Bedarf(Prozess(helper,args,pi,false),"helper launch");H process{pi.hProcess},thread{pi.hThread};
    HANDLE waits[]={ready.p,process.p};
    if(WaitForMultipleObjects(2,waits,FALSE,10000)!=WAIT_OBJECT_0){TerminateProcess(process.p,3);throw std::runtime_error("helper ready");}
}
int HelferStart() {
    int argc=0;LPWSTR* argv=CommandLineToArgvW(GetCommandLineW(),&argc);if(!argv)return -1;
    std::vector<std::wstring> a(argv,argv+argc);LocalFree(argv);
    if(argc==3&&a[1]==L"--update-ready") {readyEvent=a[2];SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX|SEM_NOOPENFILEERRORBOX);return -1;}
    if(argc<2||a[1]!=L"--apply-update")return -1;
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX|SEM_NOOPENFILEERRORBOX);
    try {
        Bedarf(argc==6,"args");auto helper=Eigen(), stage=helper.parent_path();fs::path target=a[2];
        Bedarf(target.is_absolute()&&target.parent_path()==stage.parent_path()&&helper.filename()==L"runner.exe"&&stage.filename().wstring().find(L".mega-update-")==0,"layout");
        Bedarf(Hex(Eng(a[5]))&&Sha256(Lesen(stage/L"new.exe"))==Eng(a[5]),"digest");
        H parent{OpenProcess(SYNCHRONIZE|PROCESS_QUERY_LIMITED_INFORMATION,FALSE,std::stoul(a[3]))};Bedarf(parent.p,"parent");
        wchar_t parentPath[32768];DWORD n=32768;Bedarf(QueryFullProcessImageNameW(parent.p,0,parentPath,&n)&&fs::equivalent(parentPath,target),"parent image");
        H ready{OpenEventW(EVENT_MODIFY_STATE,FALSE,a[4].c_str())};Bedarf(ready.p&&SetEvent(ready.p),"ready");
        Bedarf(WaitForSingleObject(parent.p,60000)==WAIT_OBJECT_0,"parent timeout");
        H updateLock{CreateFileW((target.parent_path()/L".mega-update.lock").c_str(),GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_HIDDEN,nullptr)};
        Bedarf(updateLock.p!=INVALID_HANDLE_VALUE,"update busy");
        Bedarf(Sha256(Lesen(target))==Sha256(Lesen(helper)),"installed version changed");
        const auto backup=stage/L"previous.exe", failed=stage/L"failed.exe";
        const auto event=a[4]+L"-new";H started{CreateEventW(nullptr,TRUE,FALSE,event.c_str())};Bedarf(started.p,"event");
        PROCESS_INFORMATION pi{};bool newStarted=false;
        std::vector<fs::path> kernSicherungen;
        kernSicherungen.reserve(2);
        auto stop=[&](){if(!newStarted)return true;if(WaitForSingleObject(pi.hProcess,0)==WAIT_OBJECT_0)return true;return TerminateProcess(pi.hProcess,4)&&WaitForSingleObject(pi.hProcess,10000)==WAIT_OBJECT_0;};
        auto back=[&](){
            if(fs::exists(target)&&!Verschieben(target,failed))return false;
            bool ok=true;
            for(auto& p:kernSicherungen) if(!Verschieben(stage/p.filename(),p))ok=false;
            return Verschieben(backup,target)&&ok;
        };
        Ablauf steps{
            [&]{return Verschieben(target,backup);},
            [&]{
                // Alte externe Kerne duerfen die neuen Ressourcen nicht verdecken.
                for(const auto* name:{L"mega-core.x25",L"mega-pro.rbf"}) {
                    auto p=target.parent_path()/name;
                    if(fs::exists(p)) {
                        kernSicherungen.push_back(p);
                        if(!Verschieben(p,stage/name)){kernSicherungen.pop_back();return false;}
                    }
                }
                return Verschieben(stage/L"new.exe",target);
            },
            [&]{newStarted=Prozess(target,L"--update-ready "+Q(event),pi,true);return newStarted;},
            [&]{HANDLE waits[]={pi.hProcess,started.p};if(WaitForMultipleObjects(2,waits,FALSE,60000)!=WAIT_OBJECT_0+1)return false;return WaitForSingleObject(pi.hProcess,2000)==WAIT_TIMEOUT;},
            stop,back
        };
        auto result=Tauschen(steps);
        if(newStarted){CloseHandle(pi.hThread);CloseHandle(pi.hProcess);}
        if(result==Ergebnis::Fertig){Marker(target.parent_path()/L".mapper-pruefen","pending");Marker(stage/L"result.txt","success");return 0;}
        Marker(stage/L"result.txt",result==Ergebnis::RettungNoetig?"manual recovery":"rolled back");
        Marker(target.parent_path()/L".update-zurueck","rollback");
        if(result!=Ergebnis::RettungNoetig){PROCESS_INFORMATION old{};if(Prozess(target,L"",old,true)){CloseHandle(old.hThread);CloseHandle(old.hProcess);}}
        return 2;
    }catch(...){return 3;}
}
void StartBestaetigen() { if(ack||readyEvent.empty())return;H e{OpenEventW(EVENT_MODIFY_STATE,FALSE,readyEvent.c_str())};if(e.p){ack=SetEvent(e.p)!=FALSE;} }
bool StartPruefung(){return !readyEvent.empty()&&!ack;}
bool MapperOffen(){return fs::exists(Eigen().parent_path()/L".mapper-pruefen");}
void MapperErledigt(){std::error_code e;fs::remove(Eigen().parent_path()/L".mapper-pruefen",e);}
bool Zurueckgerollt(){auto p=Eigen().parent_path()/L".update-zurueck";if(!fs::exists(p))return false;std::error_code e;fs::remove(p,e);return true;}
}
