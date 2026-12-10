// Pl_move_guard_haziki  0x161950  (160 B)  from pl_common.cpp
// Guard-haziki state machine.  Sets g_player_motion_flags = 2; state 0
// calls com_damage_init(p,15,mRno3,0,0,0) and advances, state 1 waits on
// com_damage_move and, on success, calls Pl_wait_param_set(p,0) and
// returns 1.  Same switch layout as the Pl_move_equip_* family.  Verified
// byte-exact.

#include "include/recovered_types.h"
extern unsigned int g_player_motion_flags;
extern "C" void com_damage_init(classCHARACTER *, int, int, int, int,
                                signed char);
extern "C" int com_damage_move(classCHARACTER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);

unsigned int Pl_move_guard_haziki(classPLAYER *p)
{
    unsigned int result = 0;
    g_player_motion_flags = 2;
    switch (p->mRno2) {
    default: goto done;
    case 0:
        com_damage_init(p, 15, p->mRno3, 0, 0, 0);
        ++p->mRno2;
    case 1:
        if (com_damage_move(p)) {
            Pl_wait_param_set(p, 0);
            result = 1;
        }
        break;
    }
done:
    return result;
}
