// pl10_attack_normal_r  0x282590  (120 B)  from pl10.cpp
// Same one-shot attack wrapper as the pl00 family: com_attack_init(p,29,2,0)
// once mAttack_rno1 is clear, then com_attack_move; on success wait, clear
// mAttack_ctrl_flag and return 1.  Verified byte-exact.

#include "include/recovered_types.h"
extern "C" void com_attack_init(classCHARACTER *, int, int, int);
extern "C" int com_attack_move(classCHARACTER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);

unsigned int pl10_attack_normal_r(classPLAYER *p)
{
    if (p->mAttack_rno1 == 0) {
        com_attack_init(p, 29, 2, 0);
        ++p->mAttack_rno1;
    }
    if (com_attack_move(p)) {
        Pl_wait_param_set(p, 0);
        p->mAttack_ctrl_flag = 0;
        return 1;
    }
    return 0;
}
