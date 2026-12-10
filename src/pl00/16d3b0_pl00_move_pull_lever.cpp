// pl00_move_pull_lever  0x16d3b0  (160 B)  from pl00.cpp
// g_player_motion_flags = 0; state 0 clears m624 and advances, then
// *breaks* (retail returns with result 0); state 1 calls
// Com_attack_lever_pull, and on success Pl_wait_param_set(p,0) with
// result 1, otherwise ORs 0x20 into m28c.  The break after state 0 is
// required: falling through into state 1 is 8 bytes short.  Verified
// byte-exact.

#include "include/recovered_types.h"
extern unsigned int g_player_motion_flags;
extern "C" int Com_attack_lever_pull(classCHARACTER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);

unsigned int pl00_move_pull_lever(classPLAYER *p)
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
        if (Com_attack_lever_pull(p)) {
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
