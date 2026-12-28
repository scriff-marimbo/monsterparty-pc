#include "romfile.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include <cstdio>
#include "platform.h"

static const Uint64 ROM_FILE_SIZE = 16 + 0x20000 + 0x20000;   // iNES header + PRG + CHR

std::vector<std::string> rom_dirs(const std::string& extra) {
    std::vector<std::string> dirs = {"roms/"};
    if (const char* base = SDL_GetBasePath()) {
        dirs.push_back(std::string(base) + "roms/");
        dirs.push_back(base);
    }
    const std::string config = mp_config_dir();
    if (!config.empty()) dirs.push_back(config + "roms/");
    if (!extra.empty()) dirs.push_back(extra);
    return dirs;
}

static SDL_EnumerationResult SDLCALL add_candidate(void* out, const char* dir, const char* name) {
    const std::string path = std::string(dir) + name;   // (SDL gives the folder with its separator)
    SDL_PathInfo info;
    if (SDL_GetPathInfo(path.c_str(), &info) && info.type == SDL_PATHTYPE_FILE && info.size == ROM_FILE_SIZE)
        static_cast<std::vector<std::string>*>(out)->push_back(path);
    return SDL_ENUM_CONTINUE;
}

std::string find_rom(const std::vector<std::string>& dirs, Game g, std::string& why) {
    why.clear();
    const std::string usual_name = rom_info(g).file;
    for (const auto& d : dirs) {
        const std::string usual = d + usual_name;
        std::string err;
        if (SDL_GetPathInfo(usual.c_str(), nullptr)) {
            if (check_rom(usual, g, err)) return usual;
            if (why.empty()) why = err;   // the right name but the wrong file: worth telling the player
        }
        std::vector<std::string> files;
        SDL_EnumerateDirectory(d.c_str(), add_candidate, &files);   // (a missing folder just gives nothing)
        std::sort(files.begin(), files.end());
        for (const auto& f : files) if (check_rom(f, g, err)) return f;
    }
    if (why.empty()) why = "\"" + usual_name + "\" wasn't found.";
    return "";
}

std::string import_rom(const std::string& from, Game g, std::string& err) {
    if (!check_rom(from, g, err)) return "";
    const std::string config = mp_config_dir();
    std::vector<unsigned char> data;
    if (config.empty() || !mp_read_file(from, data)) return from;
    const std::string dir = config + "roms/", to = dir + rom_info(g).file, tmp = to + ".tmp";
    SDL_CreateDirectory(dir.c_str());
    FILE* f = mp_fopen(tmp, "wb");
    if (!f) return from;
    bool ok = std::fwrite(data.data(), 1, data.size(), f) == data.size();
    ok = std::fclose(f) == 0 && ok;
    if (ok && mp_rename(tmp, to)) return to;
    mp_remove(tmp);
    return from;
}
