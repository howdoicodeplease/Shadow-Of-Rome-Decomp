// Pl_move_damage_crouch  0x1609c0  (216 B)  from pl_common.cpp
// Damage crouch state machine: g_player_motion_flags = 2; state 0 runs
// com_damage_init and advances, state 1 waits on com_damage_move and
// applies the m382-dependent m14 update (or Pl_wait_param_set).
// Same switch layout as Pl_move_guard_haziki.  Verified byte-exact.

#include "include/recovered_types.h"
extern unsigned int g_player_motion_flags;
extern "C" void com_damage_init(classCHARACTER *, int, int, int, int,
                                signed char);
extern "C" int com_damage_move(classCHARACTER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);
extern "C" void ladder_fall_adjust(classCHARACTER *);

unsigned int Pl_move_damage_crouch(classPLAYER *p)
{
    unsigned int result = 0;
    g_player_motion_flags = 2;
    switch (p->mRno2) {
    default: goto done;
    case 0:
        com_damage_init(p, 7, 0, 60, 10, 0);
        ++*(signed char *)((char *)p + 0x66f);
        ++p->mRno2;
    case 1:
        if (com_damage_move(p)) {
            if (*(short *)((char *)p + 0x382) >= 0)
                *(unsigned int *)((char *)p + 0x14) = p->mRno0 + 0x200;
            else
                *(unsigned int *)((char *)p + 0x14) =
                    p->mRno0 + 0x02004400;
            result = 1;
        }
        break;
    }
done:
    return result;
}
