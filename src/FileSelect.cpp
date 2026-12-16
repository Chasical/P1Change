#include "p1change/P1Change.h"

namespace p1change
{
    // show character selection menus in story mode for p1 -> 0x02986930
    tPatch32u(0x029867B8, 0x48000178u); // GamePad
    tPatch32u(0x02986910, b(0x20u)); // Wii Remote

    // hacky but these fix gamepad input when we force the wiimote selector
    tPatch32u(0x025787A8,
        blt(-0x10),
        li(R::r11, 1),
        lbz(R::r3, R::r28, 0x1E),
        andi(R::r3, R::r3, 1),
        mulli(R::r3, R::r3, 0x650),
        addis(R::r3, R::r3, 6),
        add(R::r3, R::r3, R::r27),
        lwz(R::r3, R::r3, 0x38AC)
    );

    tPatch32u(0x025787E0, blt(0x60));

    tPatch32u(0x025788F8,
        stb(R::r11, R::r29, 0),
        mr(R::r4, R::r3),
        addis(R::r3, R::r27, 4),
        addi(R::r3, R::r3, -0x1FF4),
        li(R::r5, 0),
        bl(0x029F3F84 - 0x0257890C)
    );

    tPatch32u(0x02568C70, b(0x6C));

    tPatch32u(0x02568CD8,
        b(-0x28),
        cmpwi(R::r4, 0),
        bne(0x14),
        lwz(R::r12, R::r30, 0x140),
        lwz(R::r12, R::r12, 0x168),
        cmpwi(R::r12, 4),
        beq(-0x1C),
        bl(0x02513AFC - 0x02568CF4),
        b(-0x84)
    );

    // character select table
    tPatch32u(0x100CA484, 1, 2, 3, 0); // forward
    tPatch32u(0x100CA4AC, 3, 0, 1, 2); // reverse

    // ^ portrait animation table
    tPatch32u(0x100CA2F4, 21, 22, 23, 20, 15, 16, 17, 14); // forward
    tPatch32u(0x100CA394, 17, 14, 15, 16, 11,  8,  9, 10); // reverse

    // fixes backing out in wiimote route
    tPatchNop(0x0256BB8C);

    // fixes character preview
    tPatch32u(0x0257B3A8, li(R::r24, 0x0));

    // clears follower data for game to reset
    tPatch32u(0x0257B474,
        stb(R::r24, R::r31, 0x5C),
        stb(R::r24, R::r31, 0xA4),
        stb(R::r24, R::r31, 0xEC),
        b(0x8)
    );


}
