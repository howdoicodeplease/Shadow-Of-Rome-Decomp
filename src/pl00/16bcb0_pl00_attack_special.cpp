// pl00_attack_special  0x16bcb0  (224 B)  from pl00.cpp
// mode 23/22 when mAttack_ctrl_flag bit 0 and weapon0 bit 51, else 24.  The weapon pointers must be loaded before the mAttack_rno1
// test to match retail scheduling; the named mAttack_* members keep p in
// s0.  Verified byte-exact.

#include "include/recovered_types.h"
extern "C" void com_attack_init(classCHARACTER *, int, int, int);
extern "C" int com_attack_move(classCHARACTER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);

unsigned int pl00_attack_special(classPLAYER *p)
{
    classWEAPON *w = p->mpWeapon[0];
    if (p->mAttack_rno1 == 0) {
        if (p->mAttack_ctrl_flag & 1) {
            if (w != 0 && (w->mWep_equip_flag & 0x0008000000000000ULL))
                com_attack_init(p, 23, 0, 0);
            else
                com_attack_init(p, 22, 0, 0);
        } else {
            com_attack_init(p, 24, 0, 0);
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
