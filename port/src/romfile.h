// Finding the player's ROM files: by content (size and CRC32), so any file name will do.
#pragma once
#include <string>
#include <vector>
#include "nes.h"

// Where ROMs are looked for, in order: roms/ in the current folder, roms/ next to the executable, the
// executable's own folder, roms/ in the settings folder (where import_rom puts them), then `extra` if
// it isn't empty (the repository's roms/ in a development build).
std::vector<std::string> rom_dirs(const std::string& extra = "");

// The path of game g's ROM in the first of these folders that has it, or "" (why says what was wrong).
// The usual name (rom_info(g).file) is tried first, then every file of the right size. Subfolders
// aren't searched.
std::string find_rom(const std::vector<std::string>& dirs, Game g, std::string& why);

// Checks that `from` is game g's ROM and copies it to the settings folder's roms/, so it's found from
// then on. Returns the path to load: the copy, or `from` itself if it couldn't be copied; "" (and err)
// if it isn't the right ROM.
std::string import_rom(const std::string& from, Game g, std::string& err);
