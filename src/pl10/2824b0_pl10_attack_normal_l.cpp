// pl10_attack_normal_l  0x2824b0  (224 B)  from pl10.cpp
// One-shot left-hand normal attack.  The mWep_motion_id_wep_lh value 225
// selects com_attack_init(p,29,3,0); otherwise weapon[1] id 199 selects
// mode 1 and 198 selects mode -1.  A switch (case 225/default) is required
// for retail branch layout; an if/else produces the opposite sense.
// Verified byte-exact.

#include "include/recovered_types.h"
extern "C" void com_attack_init(classCHARACTER *, int, int, int);
extern "C" int com_attack_move(classCHARACTER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);

unsigned int pl10_attack_normal_l(classPLAYER *p)
{
    classWEAPON *w = p->mpWeapon[1];
    if (p->mAttack_rno1 == 0) {
        switch (p->mWep_motion_id_wep_lh) {
        case 225:
            com_attack_init(p, 29, 3, 0);
            break;
        default:
            if (w->mId == 199)
                com_attack_init(p, 29, 1, 0);
            else if (w->mId == 198)
                com_attack_init(p, 29, -1, 0);
            break;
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
