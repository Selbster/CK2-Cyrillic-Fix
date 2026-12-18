# Changelog

## 1.2

- Starts from Steam using a launch-command wrapper.
- Removes the previous utility-created Windows Startup shortcut during setup.
- Follows the CK2 process and exits when the game closes.
- Keeps the automatic Windows-1251 input handler from 1.1.
- No additional game hotkeys.

## 1.1

- Automatically detects keyboard layout.
- Removes manual activation and saved pause state.
- Keeps Russian and Ukrainian keyboard support, including AltGr.

## 1.0

- Adds a tray icon, automatic foreground detection and an optional Windows Startup shortcut (superseded by 1.2).

## Earlier prototypes

- Tests WM_CHAR and SendInput. WM_CHAR is retained after in-game testing.
- Adds CP1251 conversion and Ukrainian AltGr support.
