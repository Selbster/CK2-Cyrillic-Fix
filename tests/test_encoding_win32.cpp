// Copyright (C) 2026 Selbster
// SPDX-License-Identifier: GPL-3.0-only

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>

int main() {
    int failures = 0;
    auto check = [&](wchar_t input, unsigned expected) {
        char out = 0;
        BOOL lost = FALSE;
        int n = WideCharToMultiByte(1251, WC_NO_BEST_FIT_CHARS, &input, 1, &out, 1, nullptr, &lost);
        if (n != 1 || lost || static_cast<unsigned char>(out) != expected) {
            ++failures;
            fprintf(stderr, "U+%04X: expected %02X, got %02X\n",
                         static_cast<unsigned>(input), expected, static_cast<unsigned char>(out));
        }
    };
    for (unsigned i = 0; i < 64; ++i) check(static_cast<wchar_t>(0x0410 + i), 0xC0 + i);
    check(0x0401, 0xA8); check(0x0451, 0xB8); // Yo
    check(0x0404, 0xAA); check(0x0454, 0xBA); // Ye
    check(0x0406, 0xB2); check(0x0456, 0xB3); // I
    check(0x0407, 0xAF); check(0x0457, 0xBF); // Yi
    check(0x0490, 0xA5); check(0x0491, 0xB4); // Ghe with upturn
    if (!failures) puts("All Windows-1251 checks passed.");
    return failures ? 1 : 0;
}
