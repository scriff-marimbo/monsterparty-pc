# Monster Party: Let's Go Again (PC port)

A disassembly of the NES game Monster Party (US release) and the unreleased Japanese prototype
(*Parody World - Monster Party*), plus a native desktop port: the game's 6502 code translated to
C++ and run on a small NES layer behind SDL3.

**Playable from start to finish.** Ready-made downloads for Linux and Windows are on the
[Releases page](https://github.com/scriff-marimbo/monsterparty-pc/releases).

![game screen](https://i.imgur.com/bxIdC6d.png)

## Features

- **Custom widescreen:** a 16:9 mode that draws more of each room, not a stretched picture.
- **Randomizer (Remix Mode):** shuffles the boss doors and enemies across rounds, with seeds you can share.
- **Gamepad support**, with remappable controls, as well as the keyboard.
- Difficulty levels, trainers, and local leaderboards.
- An experimental 3D mode, shaders, colour palettes, and MIDI music through a SoundFont.
- Plays the unreleased Japanese prototype too (optional, needs its ROM), with each game's text in English or Japanese.

## Getting started

1. Download the file for your computer (`...-linux-x86_64.tar.gz` or `...-windows-x64.zip`) and unpack it.
2. Run `monsterparty` (`monsterparty.exe` on Windows) and choose your own *Monster Party (USA)* `.nes` file. It only asks once, and any file name will do.
3. Press START in the menu.

No ROMs are included: you need your own copy of the game.

## Commands

From the top of the repository, on Linux. You need CMake, a C++17 compiler, Python 3 and git; the
rest is downloaded, except the development packages listed in
[`port/DEVELOPMENT.md`](port/DEVELOPMENT.md). The tests need your ROMs in `roms/`, named
`Monster Party (USA).nes` and `Parody World - Monster Party (Japan) (Proto).nes` (tests whose ROM
isn't there are skipped).

```sh
# build the debug executable (and the tests)
cmake -S port -B port/build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build port/build-debug -j "$(nproc)"

# run the tests: the quick ones, then all of them (slow in a debug build: 10 minutes or more)
./port/build-debug/monsterparty_tests "~[game]"
./port/build-debug/monsterparty_tests

# run the debug executable
./port/build-debug/monsterparty

# build the releases for Linux and Windows, into port/build-release/ (needs Docker)
./port/release.sh
```

## What's in this repository

- `port/`: the game for Linux and Windows. [`README.md`](port/README.md) is for players, [`DEVELOPMENT.md`](port/DEVELOPMENT.md) covers building it, every option and how it works.
- `monsterparty/`, `monsterparty_jp/`: the disassembly (ca65), rebuilt byte-for-byte by `build.sh` from your own ROM.
- `tools/`: scripts for names, text and level formats, and notes on how the disassembly was made.

## Legal

This is an unofficial fan project. It is not affiliated with, endorsed by or connected to Bandai
(now Bandai Namco Entertainment) or any other rights holder of Monster Party. *Monster Party*, its
characters, graphics, music and code belong to their owners.

The port's own code, tools and documentation are under the [MIT licence](LICENSE), which doesn't
cover the game, the disassembly or the code translated from it. Third-party software and data are
listed in [THIRD_PARTY.md](THIRD_PARTY.md).
