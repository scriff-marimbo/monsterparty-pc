#include "platform.h"
#include <SDL3/SDL.h>
#include <cctype>
#include <cstdlib>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <io.h>

static std::wstring wide(const std::string& s) {
    if (s.empty()) return std::wstring();
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0);
    std::wstring w(size_t(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), &w[0], n);
    return w;
}

FILE* mp_fopen(const std::string& path, const char* mode) {
    return _wfopen(wide(path).c_str(), wide(mode).c_str());
}

bool mp_rename(const std::string& from, const std::string& to) {
    return MoveFileExW(wide(from).c_str(), wide(to).c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
}

bool mp_remove(const std::string& path) { return _wremove(wide(path).c_str()) == 0; }

bool mp_is_absolute(const std::string& p) {
    if (p.size() >= 3 && std::isalpha(static_cast<unsigned char>(p[0])) && p[1] == ':' && (p[2] == '\\' || p[2] == '/')) return true;
    return p.size() >= 2 && (p[0] == '\\' || p[0] == '/') && (p[1] == '\\' || p[1] == '/');   // \\server\share
}

std::string mp_file_name(const std::string& p) {
    const size_t s = p.find_last_of("/\\");
    return s == std::string::npos ? p : p.substr(s + 1);
}

void mp_open_folder(const std::string& dir) { SDL_OpenURL(dir.c_str()); }   // ShellExecute opens folders in Explorer

// One standard stream: if it already goes somewhere (redirected to a file or pipe, or a console
// program), leave it; a GUI program started from a console gets that console; otherwise the log.
static void reopen_stream(DWORD which, FILE* stream, bool have_console, const std::wstring& log, bool& log_open) {
    HANDLE h = GetStdHandle(which);
    if (h != nullptr && h != INVALID_HANDLE_VALUE) return;
    if (have_console) {
        if (_wfreopen(L"CONOUT$", L"w", stream)) return;
    }
    if (log.empty()) return;
    // the first stream truncates the log, the second appends to it
    if (_wfreopen(log.c_str(), log_open ? L"a" : L"w", stream)) {
        log_open = true;
        setvbuf(stream, nullptr, _IONBF, 0);   // unbuffered: the two streams share a file, and a crash keeps the log
    }
}

void mp_setup_console() {
    const bool out_set = [] { HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE); return h != nullptr && h != INVALID_HANDLE_VALUE; }();
    const bool err_set = [] { HANDLE h = GetStdHandle(STD_ERROR_HANDLE); return h != nullptr && h != INVALID_HANDLE_VALUE; }();
    if (out_set && err_set) return;
    const bool have_console = AttachConsole(ATTACH_PARENT_PROCESS) != 0;
    std::wstring log;
    if (!have_console) {
        const std::string dir = mp_config_dir();
        if (!dir.empty()) {
            SDL_CreateDirectory(dir.c_str());
            log = wide(dir + "monsterparty.log");
        }
    }
    bool log_open = false;
    reopen_stream(STD_OUTPUT_HANDLE, stdout, have_console, log, log_open);
    reopen_stream(STD_ERROR_HANDLE, stderr, have_console, log, log_open);
}

#else  // ---------------------------------------------------------------- Linux and other POSIX systems

FILE* mp_fopen(const std::string& path, const char* mode) { return std::fopen(path.c_str(), mode); }
bool mp_rename(const std::string& from, const std::string& to) { return std::rename(from.c_str(), to.c_str()) == 0; }
bool mp_remove(const std::string& path) { return std::remove(path.c_str()) == 0; }
bool mp_is_absolute(const std::string& p) { return !p.empty() && p[0] == '/'; }

std::string mp_file_name(const std::string& p) {
    const size_t s = p.find_last_of('/');
    return s == std::string::npos ? p : p.substr(s + 1);
}

void mp_open_folder(const std::string& dir) { SDL_OpenURL(("file://" + dir).c_str()); }
void mp_setup_console() {}

#endif

bool mp_read_file(const std::string& path, std::vector<unsigned char>& out) {
    FILE* f = mp_fopen(path, "rb");
    if (!f) return false;
    out.clear();
    unsigned char buf[65536];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof buf, f)) > 0) out.insert(out.end(), buf, buf + n);
    const bool ok = !std::ferror(f);
    std::fclose(f);
    return ok;
}

#ifdef _WIN32
static std::string appdata() {   // %APPDATA%\, without making any folder (SDL_GetPrefPath makes it)
    const wchar_t* w = _wgetenv(L"APPDATA");
    if (!w || !*w) return "";
    int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
    std::string s(size_t(n > 0 ? n - 1 : 0), '\0');
    if (n > 1) WideCharToMultiByte(CP_UTF8, 0, w, -1, &s[0], n, nullptr, nullptr);
    return s + "\\";
}
std::vector<std::string> mp_drives() {
    std::vector<std::string> out;
    const DWORD mask = GetLogicalDrives();
    for (int i = 0; i < 26; i++) if (mask & (1u << i)) out.push_back(std::string(1, char('A' + i)) + ":\\");
    return out;
}
#else
std::vector<std::string> mp_drives() { return {"/"}; }
#endif

static std::string env_config_dir() {   // $MP_CONFIG_HOME/monsterparty/, or ""
    const char* m = std::getenv("MP_CONFIG_HOME");
    if (!m || !*m) return "";
    std::string dir = m;
    if (dir.back() != '/' && dir.back() != '\\') dir += '/';
    return dir + "monsterparty/";
}

std::string mp_config_dir() {
    std::string dir = env_config_dir();
    if (!dir.empty()) return dir;
#ifdef _WIN32
    dir = appdata();
    if (!dir.empty()) return dir + "monsterparty\\";
#else
    if (const char* x = std::getenv("XDG_DATA_HOME"); x && *x == '/') return std::string(x) + "/monsterparty/";
    if (const char* h = std::getenv("HOME"); h && *h) return std::string(h) + "/.local/share/monsterparty/";
#endif
    if (char* p = SDL_GetPrefPath(nullptr, "monsterparty")) { dir = p; SDL_free(p); }   // a last resort
    return dir;
}

std::string mp_old_config_dir() {
    if (!env_config_dir().empty()) return "";
#ifdef _WIN32
    const std::string dir = appdata();
    return dir.empty() ? "" : dir + "NESdsm\\monsterparty\\";
#else
    if (const char* x = std::getenv("XDG_CONFIG_HOME"); x && *x) return std::string(x) + "/monsterparty/";
    if (const char* h = std::getenv("HOME"); h && *h) return std::string(h) + "/.config/monsterparty/";
    return "";
#endif
}

bool mp_migrate_config(const std::string& from, const std::string& to) {
    if (from.empty() || to.empty() || from == to) return false;
    const std::string src = from.substr(0, from.size() - 1), dst = to.substr(0, to.size() - 1);
    SDL_PathInfo info;
    if (!SDL_GetPathInfo(src.c_str(), &info) || info.type != SDL_PATHTYPE_DIRECTORY) return false;
    if (SDL_GetPathInfo(dst.c_str(), nullptr)) return false;   // already there: never touched
    SDL_CreateDirectory(dst.substr(0, dst.find_last_of("/\\")).c_str());
    return SDL_RenamePath(src.c_str(), dst.c_str());
}
