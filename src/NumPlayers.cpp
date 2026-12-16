#include "p1change/P1Change.h"
#include "layout_sys/AnimLayout.h"

namespace p1change
{
    // include mario in selection menu
    tPatch32u(0x02559104, li(R::r0, 0)); // forward
    tPatch32u(0x0255912C, blt(0x38));    // reverse

    tPatch32u(0x02555184,
        li(R::r11, 0),
        li(R::r6, 0)
    );

    tPatch32u(0x02555240, li(R::r4, 0));

    tPatch32u(0x02555248,
        li(R::r12, 0),
        li(R::r25, 0)
    );

    // changing p1: press B, exit num players menu, hold B
    tPatch32u(0x0255585C, lwz(R::r0, R::r6, -0x4EC8));

    tPatch32u(0x025594FC,
        andi(R::r8, R::r8, 3),
        mulli(R::r0, R::r8, 0x194),
        add(R::r12, R::r31, R::r0),
        bne(0x8),
        addi(R::r12, R::r12, 4),
        lwz(R::r0, R::r12, 0xF44)
    );

    // prevent closing while P1 has no character selected
    tPatch32u(0x02555868,
        lbz(R::r0, R::r31, 0x5A44),
        cmpwi(R::r0, 0),
        beq(0x1C),
        lis(R::r4, 0x1021),
        addi(R::r3, R::r31, 0x10),
        addi(R::r4, R::r4, -0x2BCC),
        bl(0x029C4AF0 - 0x02555880),
        b(0x100)
    );

}
