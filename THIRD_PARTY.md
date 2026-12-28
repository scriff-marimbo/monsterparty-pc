# Third-party software and data

None of this is stored in the repository: CMake downloads it when the port is built.

| Project | Used for | Licence | In a release |
|---|---|---|---|
| [SDL3](https://github.com/libsdl-org/SDL) | window, input, sound | zlib | compiled in |
| [Dear ImGui](https://github.com/ocornut/imgui) | settings window | MIT | compiled in |
| [TinySoundFont](https://github.com/schellingb/TinySoundFont) | MIDI music | MIT | compiled in |
| [stb_image](https://github.com/nothings/stb) | shader textures | MIT / public domain | compiled in |
| [MinGW-w64](https://www.mingw-w64.org/) runtime, GCC's libstdc++ and libgcc | C/C++ runtime | MIT-style and others; GPL 3 with the GCC Runtime Library Exception | compiled in (MinGW-w64: Windows only) |
| [GeneralUser GS](https://github.com/mrbumpy409/GeneralUser-GS) by S. Christian Collins | the bundled SoundFont | its own licence, free to use and redistribute | `soundfonts/`, with its licence |
| [libretro glsl-shaders](https://github.com/libretro/glsl-shaders) | the optional shaders | per file, many GPL 2+ | `shaders/`, as source, read at run time |
| [Catch2](https://github.com/catchorg/Catch2) | unit tests | BSL 1.0 | no |

The disassembly was started with [retrodisasm](https://github.com/retroenv/retrodisasm) and is
assembled with [cc65](https://cc65.github.io/); neither is part of the port.
