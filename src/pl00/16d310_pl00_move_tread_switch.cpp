// pl00_move_tread_switch  0x16d310  (160 B)  from pl00.cpp
// Same state machine as pl00_move_pull_lever with Com_attack_switch_tread
// as the state-1 callee.  State 0 clears m624 and breaks after advancing;
// state 1 sets m28c bit 0x20 on failure.  Verified byte-exact.

#include "include/recovered_types.h"
extern unsigned int g_player_motion_flags;
extern "C" int Com_attack_switch_tread(classCHARACTER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);

unsigned int pl00_move_tread_switch(classPLAYER *p)
{
    unsigned int result = 0;
    g_player_motion_flags = 0;
    switch (p->mRno2) {
    default: goto done;
    case 0:
        ((unsigned char *)p)[0x624] = 0;
        ++p->mRno2;
        break;
    case 1:
        if (Com_attack_switch_tread(p)) {
            Pl_wait_param_set(p, 0);
            result = 1;
        } else {
            *(int *)((char *)p + 0x28c) |= 0x20;
        }
        break;
    }
done:
    return result;
}
