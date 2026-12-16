#pragma once

#include <red/registry/Registrar.h>

#include "player/PlayerEnum.h"
#include "player/PlayerModelMgr.h"
#include "telkin/Assembly.h"
#include "telkin/Hooks.h"
#include <game/FieldGame.h>

using namespace tk::ppc;

// missing instruction helpers (backported from latest Telkin source)

consteval u32 mulli(R rt, R ra, s16 value)
{
    return internal::D_form(7, u8(rt), u8(ra), value);
}

consteval u32 lwzu(R rt, R ra, s16 offset)
{
    return internal::D_form(33, u8(rt), u8(ra), offset);
}

consteval u32 rlwimi(R ra, R rs, u8 sh, u8 mb, u8 me)
{
    return internal::M_form(
        20, u8(rs), u8(ra), sh, mb, me, false
    );
}

