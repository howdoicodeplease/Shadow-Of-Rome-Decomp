// Recovered from c_physics.cpp: get_hit_pos at 0x32c2c0, 72 bytes.
// EE quadword copy through include/vu0.h sceVu0CopyVector

#ifndef RECOVERED_GET_HIT_POS_CPP
#define RECOVERED_GET_HIT_POS_CPP

#include "include/vu0.h"
struct PHYSICS_JNT { char pad[124]; int hit_power; sceVu0FVECTOR hit_pos; char pad2[2]; unsigned short hit_flag; char pad3[160-148]; };
class classPHYSICS { public: char pad[12]; PHYSICS_JNT* pJnt; unsigned char get_hit_pos(unsigned int jnt_no, float* hit_pos); };
unsigned char classPHYSICS::get_hit_pos(unsigned int jnt_no, float* hit_pos)
{
    PHYSICS_JNT* p = &pJnt[jnt_no];
    if (p->hit_flag) {
        sceVu0CopyVector(hit_pos, p->hit_pos);
        return p->hit_power;
    }
    return 0;
}

#endif
