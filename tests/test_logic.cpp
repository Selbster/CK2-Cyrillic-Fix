// Copyright (C) 2026 Selbster
// SPDX-License-Identifier: GPL-3.0-only

#include "letters.h"
#include "lifecycle.h"
#include <iostream>

static int failures = 0;
static void check(bool result, const char* name) {
    if (!result) {
        ++failures;
        std::cerr << "FAIL: " << name << '\n';
    }
}

int main() {
    // All four Shift/Caps Lock combinations, only for the Ukrainian layout.
    for (bool shift : {false, true}) {
        for (bool caps : {false, true}) {
            unsigned expected = shift != caps ? 0xA5 : 0xB4;
            check(altLetter(0x422, 'U', true, false, shift, caps) == expected, "Ukrainian AltGr");
            check(!altLetter(0x422, 'U', false, false, shift, caps), "plain key");
            check(!altLetter(0x422, 'U', true, true, shift, caps), "blocked modifier");
            check(!altLetter(0x422, 'I', true, false, shift, caps), "unrelated key");
            check(!altLetter(0x419, 'U', true, false, shift, caps), "Russian layout");
            check(!altLetter(0x409, 'U', true, false, shift, caps), "English layout");
        }
    }

    check(!sessionDone(false, false, true, false, true), "direct launch in progress");
    check(!sessionDone(false, false, true, true, false), "launcher still running");
    check(!sessionDone(false, false, false, false, false), "launcher handoff");
    check(sessionDone(false, false, false, true, false), "launcher cancelled/timed out");
    check(sessionDone(false, false, false, false, true), "direct process exited before detection");
    check(!sessionDone(true, true, false, true, false), "game survives launcher");
    check(!sessionDone(true, true, true, true, true), "game running");
    check(sessionDone(true, false, false, false, true), "game closed");
    check(sessionDone(true, false, true, false, false), "game closed with launcher open");

    if (!failures) std::cout << "All logic checks passed.\n";
    return failures ? 1 : 0;
}
