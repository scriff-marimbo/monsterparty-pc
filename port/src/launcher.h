// Monster Party native port: the menu shown before the game (Dear ImGui), in the game's own window.
// Everything in it works with a gamepad alone (d-pad, A = choose, B = back, Start = START), or with
// the keyboard or mouse.
#pragma once
#include <functional>
#include <string>
#include <SDL3/SDL.h>
#include "nes.h"
#include "settings.h"

// The size the menu is laid out for (window coordinates); it's scaled to whatever the window is.
constexpr int MENU_W = 1120, MENU_H = 690;

// The menu: edits s in place. window/renderer are the game's, and stay open.
// proto_ok: the Japanese prototype's ROM was found and checks out (else proto_why says why not),
// which enables the "play the prototype" checkbox. Without it the menu can add it (import_rom):
// look for it again afterwards.
// Returns true for START, false if the player quit.
bool run_launcher(SDL_Window* window, SDL_Renderer* renderer, Settings& s, bool proto_ok, std::string proto_why);

// The first start without a ROM: asks for it with a file browser until it's the right file (copied to
// the data folder, see import_rom) or the player quits. why = what was wrong. Returns its path, "" = quit.
std::string run_rom_screen(SDL_Window* window, SDL_Renderer* renderer, Game g, const std::string& why);

// A message with an OK button (instead of a system message box, which a gamepad can't close).
void run_message_screen(SDL_Window* window, SDL_Renderer* renderer, const std::string& title, const std::string& text);

// Esc in the game: "Are you sure you want to quit?" over the paused game. renderer is null when the game
// draws with OpenGL (its context must be current). present draws the game's last frame, calls the function
// it's given to draw the prompt on top, and shows the result. Returns true for OK, false for Cancel.
bool run_quit_prompt(SDL_Window* window, SDL_Renderer* renderer,
                     const std::function<void(const std::function<void()>& overlay)>& present);
