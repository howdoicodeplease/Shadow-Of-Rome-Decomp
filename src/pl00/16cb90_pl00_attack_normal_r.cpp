// Recovered from pl00.cpp: pl00_attack_normal_r at 0x16cb90, 520 bytes.
// group3 clean C

#ifndef RECOVERED_PL00_ATTACK_NORMAL_R_CPP
#define RECOVERED_PL00_ATTACK_NORMAL_R_CPP

// pl00_attack_normal_r at 0x16cb90, 520 bytes (pl00.cpp).

#include "include/recovered_types.h"
extern "C" void com_attack_init(classCHARACTER *, int, int, int);
extern "C" int com_attack_move(classCHARACTER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);

unsigned int pl00_attack_normal_r(classPLAYER *p)
{
    if (p->mAttack_rno1 == 0) {
        switch (*(unsigned char *)((char *)p + 0x4e3)) {
        case 1:
            switch (*((unsigned char *)p->mpWeapon[0] + 2)) {
            case 2:
            case 213:
            case 43:
            case 160:
                com_attack_init(p, 4, 0, 0);
                break;
            case 1:
            case 212:
                com_attack_init(p, 3, 0, 0);
                break;
            default:
                com_attack_init(p, 2, 0, 0);
                break;
            }
            break;
        case 2:
            switch (*((unsigned char *)p->mpWeapon[0] + 2)) {
            case 3:
            case 214:
            case 176:
                com_attack_init(p, 6, 0, 0);
                break;
            default:
                com_attack_init(p, 8, 0, 0);
                break;
            }
            break;
        case 3:
            com_attack_init(p, 12, 0, 0);
            break;
        case 8:
            com_attack_init(p, 5, 0, 0);
            break;
        case 11:
            com_attack_init(p, 10, 0, 0);
            break;
        default:
            com_attack_init(p, 0, 0, 0);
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

#endif
