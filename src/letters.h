// Copyright (C) 2026 Selbster
// SPDX-License-Identifier: GPL-3.0-only

#pragma once
constexpr unsigned altLetter(unsigned lang,unsigned key,bool rightAlt,bool blocked,bool shift,bool caps){
    return lang==0x422 && key=='U' && rightAlt && !blocked ? (shift!=caps?0xA5:0xB4) : 0;
}
static_assert(altLetter(0x422,'U',true,false,false,false)==0xB4,"small");
static_assert(altLetter(0x422,'U',true,false,true,false)==0xA5,"capital");
static_assert(altLetter(0x422,'U',true,false,false,true)==0xA5,"caps");
static_assert(altLetter(0x422,'U',true,false,true,true)==0xB4,"shift caps");
static_assert(!altLetter(0x419,'U',true,false,false,false),"Russian");
static_assert(!altLetter(0x422,'U',false,false,false,false),"plain");
static_assert(!altLetter(0x422,'U',true,true,false,false),"blocked");
static_assert(!altLetter(0x422,'I',true,false,false,false),"other");
