// Copyright (C) 2026 Selbster
// SPDX-License-Identifier: GPL-3.0-only

#pragma once
#include <stdint.h>

// No game seen yet: let the original launcher run, plus a short handoff
// interval after it exits. Once CK2 has been identified, its exit ends the fix.
constexpr bool sessionDone(bool gameSeen,bool gameAlive,bool launcherAlive,
                           bool graceExpired,bool directGame){
    if(gameSeen) return !gameAlive;
    if(launcherAlive) return false;
    return directGame || graceExpired;
}
static_assert(!sessionDone(false,false,true,false,false));
static_assert(!sessionDone(false,false,false,false,false));
static_assert(sessionDone(false,false,false,true,false));
static_assert(sessionDone(false,false,false,false,true));
static_assert(!sessionDone(true,true,false,true,false));
static_assert(sessionDone(true,false,true,false,false));
