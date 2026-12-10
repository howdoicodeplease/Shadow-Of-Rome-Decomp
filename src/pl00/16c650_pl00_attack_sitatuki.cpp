// pl00_attack_sitatuki  0x16c650  (120 B)  from pl00.cpp
// One-shot attack wrapper: if mAttack_rno1 is clear, com_attack_init(p,21,0,0)
// and increment; then com_attack_move, and on success Pl_wait_param_set(p,0),
// clear mAttack_ctrl_flag and return 1.  The named members are required:
// raw 0x6c5/0x6cc casts force a second saved pointer (48-byte frame, 29 words
// off); the member access keeps p in s0.  Verified byte-exact.

#include "include/recovered_types.h"
extern "C" void com_attack_init(classCHARACTER *, int, int, int);
extern "C" int com_attack_move(classCHARACTER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);

unsigned int pl00_attack_sitatuki(classPLAYER *p)
{
    if (p->mAttack_rno1 == 0) {
        com_attack_init(p, 21, 0, 0);
        ++p->mAttack_rno1;
    }
    if (com_attack_move(p)) {
        Pl_wait_param_set(p, 0);
        p->mAttack_ctrl_flag = 0;
        return 1;
    }
    return 0;
}
