// pl00_attack_tuki  0x16c750  (232 B)  from pl00.cpp
// w0/w1 choose mode 1/2/0, always com_attack_init(...,14,...).  The weapon pointers must be loaded before the mAttack_rno1
// test to match retail scheduling; the named mAttack_* members keep p in
// s0.  Verified byte-exact.

#include "include/recovered_types.h"
extern "C" void com_attack_init(classCHARACTER *, int, int, int);
extern "C" int com_attack_move(classCHARACTER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);

unsigned int pl00_attack_tuki(classPLAYER *p)
{
    classWEAPON *w0 = p->mpWeapon[0];
    classWEAPON *w1 = p->mpWeapon[1];
    if (p->mAttack_rno1 == 0) {
        if (p->mAttack_ctrl_flag & 1) {
            if (w0 != 0)
                com_attack_init(p, 14, 1, 0);
            else
                com_attack_init(p, 14, 0, 0);
        } else {
            if (w1 != 0)
                com_attack_init(p, 14, 2, 0);
            else
                com_attack_init(p, 14, 0, 0);
        }
        ++p->mAttack_rno1;
    }
    if (com_attack_move(p)) {
        Pl_wait_param_set(p, 0);
        p->mAttack_ctrl_flag = 0;
        return 1;
    }
    return 0;
}
