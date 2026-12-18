# Contributing

1. Open an issue describing the problem or proposed change.
2. Keep changes focused and include steps to reproduce input problems.
3. Build using CMake and run CTest (see README).
4. When changing the Win32 input code, test in CK2 with English, Russian and Ukrainian layouts, AltGr, Shift and Caps Lock. Check that the input hook does nothing outside CK2. Also verify game and utility shutdown.
5. Do not commit the game executable, assets, translation mods, build outputs or personal Steam data.

Automated tests cover encoding and lifecycle logic. Real Steam/CK2 behavior requires manual testing on Windows.
