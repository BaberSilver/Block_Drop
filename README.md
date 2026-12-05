<img src="assets/icon.png" alt="Block Drop icon" width="96">

# Block Drop

A falling-block puzzle game written in C++17 with [SFML 3](https://www.sfml-dev.org/), with saved games, a hold piece, changeable keys, mouse play and several themes.

This is a personal learning project. It is a recreation of a classic game, shared for free and not for sale.

## Download

Get the ZIP for your system from the [Releases page](https://github.com/BaberSilver/-Block_Drop/releases), unzip it and keep the `assets` folder next to the program.

| System | How to start |
|---|---|
| Windows | Double-click `BlockDrop.exe` |
| Linux | Run `./BlockDrop` from the unzipped folder |

## Features

- Hold piece, next-piece preview and ghost piece
- All seven shapes are dealt before any set repeats
- Your unfinished game is saved, so you can continue it later
- Rebindable keys and optional mouse play
- Three themes and three block styles
- Three music tracks, sound effects and separate volume settings
- Selectable start level, with speed increasing as you clear lines

## Controls

| Action | Default key | Mouse (turn on **Mouse Play** in Options) |
|---|---|---|
| Move | Left / Right | Move the pointer over the board |
| Rotate | Up | Right click |
| Soft drop | Down | Scroll down |
| Hard drop | Space | Left click on the board |
| Hold | C | Middle click |
| Pause | P | Left click outside the board |
| Menu | Esc | Right click while paused |
| Mute | M | |

Game keys can be changed under **Options → Change Keys**. Esc, Enter and M are reserved. Menus can always be used with the mouse.

## Scoring

| Rows cleared at once | Points (multiplied by the level) |
|---|---|
| 1 | 100 |
| 2 | 300 |
| 3 | 500 |
| 4 | 800 |

The level goes up every 10 cleared rows.

## Saved data

| System | Folder |
|---|---|
| Linux | `~/.local/share/BlockDrop/` (or `$XDG_DATA_HOME/BlockDrop/`) |
| Windows | `%APPDATA%\BlockDrop\` |

## Build from source

You need Git, CMake 3.28 or newer and a C++17 compiler. CMake downloads and builds SFML, so the first build takes a while.

On Ubuntu or Debian, install the libraries SFML needs:

```bash
sudo apt update
sudo apt install libxrandr-dev libxcursor-dev libxi-dev libudev-dev libfreetype-dev \
    libflac-dev libvorbis-dev libgl1-mesa-dev libegl1-mesa-dev libharfbuzz-dev \
    libmbedtls-dev libssh2-1-dev
```

Then build and run:

```bash
git clone https://github.com/BaberSilver/-Block_Drop.git BlockDrop
cd BlockDrop
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/bin/BlockDrop
```

With Visual Studio on Windows, the program is at `build\bin\Release\BlockDrop.exe`.

To create a ZIP for sharing:

```bash
cd build
cpack -C Release
```

## Project layout

| Path | Contents |
|---|---|
| `src/Match.*`, `src/Board.*` | Game rules and the grid |
| `src/Game*.cpp` | Game flow, input and menu handling |
| `src/Renderer.*`, `src/Theme.h` | Drawing and designs |
| `src/Audio.*` | Music and sound effects |
| `src/Settings.*`, `src/Storage.*`, `src/Controls.h` | Preferences, key bindings and saving |
| `assets/` | Font, shapes, audio and window icon |
| `resources/` | Windows program icon |
| `tools/` | Scripts that regenerate the audio and icons |

## Possible improvements

- Android version with touch controls
- Installers for Windows and Linux

## Credits and license

- Code license: see [LICENSE.md](LICENSE.md)
- Library: [SFML](https://www.sfml-dev.org/) (zlib/png license)
- Font: [Orbitron](https://fonts.google.com/specimen/Orbitron) ([SIL Open Font License](assets/OFL.txt))
- Music: public-domain melodies ("Korobeiniki", "Ode to Joy", Minuet in G), synthesized by the included script
- Project setup started from the [SFML CMake template](https://github.com/SFML/cmake-sfml-project)

This is an unofficial fan project. It is not affiliated with or endorsed by The Tetris Company. Tetris is their trademark.
