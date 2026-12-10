// Recovered from pl_common.cpp: Pl_move_damage_low_common at 0x160d60, 616 bytes.
// group3 clean C

#ifndef RECOVERED_PL_MOVE_DAMAGE_LOW_COMMON_CPP
#define RECOVERED_PL_MOVE_DAMAGE_LOW_COMMON_CPP

// Pl_move_damage_low_common at 0x160d60, 616 bytes (pl_common.cpp).

#include "include/recovered_types.h"

extern unsigned int g_player_motion_flags;
extern "C" void com_damage_init(classCHARACTER *, int, int, int, int, signed char);
extern "C" int com_damage_move(classCHARACTER *);
extern "C" int com_damage_stun_time_get(classCHARACTER *, int);
extern "C" void Pl_wait_param_set(classPLAYER *, int);
extern "C" void ladder_fall_adjust(classCHARACTER *);
extern "C" int Dir_base_get(float (*)[4], int);
extern "C" int Dir_base_get2(float (*)[4], int, int);

unsigned int Pl_move_damage_low_common(classPLAYER *p)
{
    unsigned int result;
    g_player_motion_flags = 2;
    result = 0;
    switch (p->mRno2) {
    default: goto done;
    case 0:
        if (p->mCondition_old & 0x20)
            ladder_fall_adjust(p);
        switch (p->mRno1) {
        case 52:
            com_damage_init(p, 0, Dir_base_get(*(float (**)[4])((char *)p + 0xe0), *(unsigned short *)((char *)p + 0x468)) ^ 1, 0, 10, 0);
            break;
        case 53:
            com_damage_init(p, 1, Dir_base_get2(*(float (**)[4])((char *)p + 0xe0), *(unsigned short *)((char *)p + 0x468), *(unsigned char *)((char *)p + 0x46e)) ^ 1, 0, 10, 0);
            break;
        case 62:
            com_damage_init(p, 11, 0, com_damage_stun_time_get(p, 0), 10, 0);
            break;
        case 63:
            com_damage_init(p, 18, 0, 0, -1, 0);
            break;
        case 65:
            com_damage_init(p, 13, p->mRno3, 0, 10, 0);
            break;
        case 66:
            com_damage_init(p, 14, 0, 240, 10, 0);
            break;
        case 64:
            com_damage_init(p, 12, 0, 0, 10, 0);
            break;
        }
        ++*(signed char *)((char *)p + 0x66f);
        ++p->mRno2;
    case 1:
        if (com_damage_move(p)) {
            if (*(short *)((char *)p + 0x382) >= 0)
                Pl_wait_param_set(p, 0);
            else
                *(unsigned int *)((char *)p + 0x14) = p->mRno0 + 0x01004400;
            *(unsigned char *)((char *)p + 0x66f) = 0;
            result = 1;
            *(unsigned char *)((char *)p + 0x4d0) = 60;
        }
        break;
    }
done:
    return result;
}

#endif
