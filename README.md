# CK2 Cyrillic Fix

A lightweight Windows utility that fixes Russian and Ukrainian keyboard input in Crusader Kings II. Switch your layout normally and type in the in-game chat, search fields and other text boxes.

[Українська](README.uk.md) · [Русский](README.ru.md) · [Download / Releases](../../releases) · [Report an issue](../../issues/new/choose)

| | |
| --- | --- |
| Version | 1.2 |
| Platform | Windows x64, Steam |
| Tested game version | CK2 3.3.5.1 (SOHY), with a Cyrillic localization |
| Languages | Russian and Ukrainian |
| License | [GPL-3.0-only](LICENSE) |

## Features

- Automatic Cyrillic input when switching keyboard layouts.
- Supports Russian and Ukrainian, including **Ёё, Єє, Іі, Її, Ґґ** (depending on the game's font).
- Uses the original Steam launch command and exits automatically after CK2 closes.
- No additional game hotkeys, Windows Startup entry or administrator privileges.
- No changes to the game executable, assets, saves or translation files.
- An optional tray icon with an Exit command.

## Install

1. Download `CK2Cyr-1.2.zip` from the [latest release](../../releases/latest).
2. Close CK2 and any previous CK2Cyr instance.
3. In Steam, open CK2's installed files (Manage → Browse local files).
4. Create a folder named `CK2Cyr` inside the game directory and extract the ZIP into it. Keep the original `CK2game.exe` where it is.

```text
Crusader Kings II/
├── CK2game.exe
└── CK2Cyr/
    ├── CK2Cyr.exe
    └── Setup.cmd
```

5. Run `Setup.cmd` once. It checks the folder, removes the Startup shortcut created by older releases (if present), and copies the Steam launch option.
6. Open CK2 **Properties → General → Launch Options** and paste the copied line. Back up any existing launch options first. Example:

```text
"D:\SteamLibrary\steamapps\common\Crusader Kings II\CK2Cyr\CK2Cyr.exe" %command%
```

7. Click **Play** in Steam as usual. Switch keyboard layouts using your usual Windows shortcuts.

If copying fails, use the line displayed by Setup. Regular game arguments can follow `%command%`. If you move your game folder, run Setup again and update the Steam launch option. For Ukrainian ґ, use right Alt + Г (U); add Shift for Ґ with Caps Lock off.

## Uninstall

Close the game. Remove the CK2Cyr launch option (or restore your previous options), exit CK2Cyr if still running, and delete the CK2Cyr folder. If you manually added a Startup shortcut for a previous version, remove that shortcut as well.

## How it works

The original keyboard input observed in CK2 appears to truncate Cyrillic Unicode code points to a single byte. For example, U+0430 (а) becomes 0x30 (0).

CK2Cyr uses a Windows low-level keyboard hook while the CK2 game window is active. It resolves the active keyboard layout, converts supported Cyrillic letters to Windows-1251 and posts the resulting character to CK2 using `WM_CHAR`. It has a special case for Ukrainian AltGr + Г. English input and common Ctrl/Alt shortcuts pass through.

The utility is launched as a wrapper around Steam's original game command. It tracks the game process, unhooks when CK2 loses focus and shuts down after the game exits. If the stock launcher exits before CK2 is found, the wrapper allows up to 30 seconds for the game to start.

## Privacy and limitations

- The keyboard handler checks the foreground game window and does not record, save or transmit keystrokes. There are no network requests in the utility.
- The hook applies to the whole active CK2 window, including game commands, rather than detecting individual text boxes. Use the English layout for gameplay shortcuts if needed.
- Clipboard paste is not converted. Glyph availability depends on the active localization/font; the program does not add glyphs.
- Run the game and utility with ordinary user permissions. The same privilege level is required.
- The helper is an independent, unsigned utility. It is not affiliated with Paradox Interactive or Valve. No game files are distributed.
- The author confirmed version 1.2 working in their CK2 setup. Other Windows configurations and multiplayer/localization combinations have not been comprehensively tested.

## Build from source

Requirements: Windows, Visual Studio 2022 with Desktop development with C++, Windows SDK, and CMake 3.20+.

From the repository root:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
cmake --install build --config Release --prefix stage
```

The staged folder contains the executable, setup script, original instructions and sources. To install, copy the contents of `stage` into the CK2Cyr folder next to the game.

You can also run the platform-independent logic tests on Linux:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The workflow in `.github/workflows/build.yml` builds and tests on Windows and produces a downloadable CI artifact. CI does not publish releases automatically.

See [CHANGELOG.md](CHANGELOG.md) for version history and [CONTRIBUTING.md](CONTRIBUTING.md) for test guidance.

## License

Copyright (C) 2026 Selbster. This project is distributed under the GNU General Public License, version 3 only (GPL-3.0-only). See [LICENSE](LICENSE) for the full text. It is provided without warranty. Crusader Kings II and Steam are separate products; no game code or assets are included.
