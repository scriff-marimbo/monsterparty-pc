Monster Party: Let's Go Again
=============================

Monster Party (NES) for Linux and Windows.


What you need
-------------

Your own copy of the game. No ROMs are included.

    Monster Party (USA)
        Required. A .nes file; any file name will do.
        CRC32:  fe202c44
        SHA-1:  f01328b8f142e0db2579691b5ef0f5fda5b5376c
        Without the 16-byte header (this is what the game checks):
        CRC32:  02b9e7c2
        SHA-1:  216a5b83111c2936998af147e19a8a8cd73d8870

    Parody World - Monster Party (Japan) (Proto)
        Optional: the unreleased Japanese prototype, playable too.
        CRC32:  dd7b44d6
        SHA-1:  cea3ff8896a88e829e08011182b05cbc92942f95
        Without the 16-byte header:
        CRC32:  21e28f50
        SHA-1:  f1ac6a76223a63545fae93e6f33520bac8ee5691


How to run it
-------------

1. Start the game: double-click monsterparty.exe (Windows) or monsterparty (Linux), or
   from a terminal in this folder:

       Linux:    ./monsterparty
       Windows:  .\monsterparty.exe

   (If Windows SmartScreen warns about an unknown program: More info > Run anyway.)

2. The first time, choose your Monster Party (USA) file when it asks. The game keeps
   its own copy. (Or put the file next to the program before you start it.)

3. Press START in the menu. A gamepad, the keyboard or the mouse all work there.

"Add ROM..." in the menu adds the Japanese prototype.


Controls
--------

                Keyboard          Gamepad (Xbox names)
    Move        Arrow keys        D-pad or left stick
    A (jump)    X                 B
    B (bat)     Z                 A
    Turbo B     A                 X
    Select      Right Shift       Back
    Start       Enter             Start

    Esc         pauses the game and asks whether to quit (back to the menu)
    Alt+Enter   fullscreen or window
    F10         reset
    F12         back to the menu, without asking
    Tab         fast forward on/off

"Controls..." in the menu changes them.


Your files
----------

Settings, leaderboards and the copy of your ROM are kept in:

    Linux:    ~/.local/share/monsterparty/
    Windows:  %APPDATA%\monsterparty\

Your own SoundFonts (.sf2) and colour palettes (.pal) can go in its soundfonts and
palettes folders. (Version 1.0.0's folder is moved there by itself.)


Needs 64-bit Linux (X11 or Wayland) or 64-bit Windows 10 or 11. Shaders and 3D mode need
OpenGL.

Licence: LICENSE.txt. The libraries, SoundFont and shaders have their own: see the licenses,
soundfonts and shaders folders. This is an unofficial fan project, not affiliated with or
endorsed by Bandai Namco Entertainment.
