// Recovered from c_physics.cpp: physics_jnt_enable at 0x32c640, 188 bytes.
// the debug string is pinned with --rodata

#ifndef RECOVERED_PHYSICS_JNT_ENABLE_CPP
#define RECOVERED_PHYSICS_JNT_ENABLE_CPP

#include "include/vu0.h"

extern "C" int printf(const char* format, ...);

struct PHYSICS_JNT {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    unsigned char _pad_4[0x40 - 4];
    sceVu0FVECTOR speed;
    sceVu0FVECTOR rot_speed;
    unsigned char _pad_60[0x7c - 0x60];
    int m7C;
    unsigned char _pad_80[0x90 - 0x80];
    short m90;
    short m92;
    unsigned char _pad_94[0xa0 - 0x94];
};

struct PHYSICS_DATA {
    unsigned char _pad_0[0x6a];
    unsigned short jnt_num;
};

class classPHYSICS {
public:
    PHYSICS_DATA* pData;
    unsigned char _pad_4[0xc - 4];
    PHYSICS_JNT* pJnt;
    void physics_jnt_enable(unsigned int jnt_no, float* speed, float* rot_speed);
};

void classPHYSICS::physics_jnt_enable(unsigned int jnt_no, float* speed, float* rot_speed)
{
    PHYSICS_JNT* pJnt;
    if (jnt_no >= pData->jnt_num) {
        return;
    }
    printf("[PHYSICS] enable jnt=%d\n", jnt_no);
    pJnt = &this->pJnt[jnt_no];
    pJnt->m0 = 1;
    pJnt->m3 = 1;
    pJnt->m1 = 0;
    pJnt->m2 = 0;
    pJnt->m7C = 0;
    pJnt->m90 = 0;
    pJnt->m92 = 0;
    sceVu0CopyVector(pJnt->speed, speed);
    pJnt->speed[3] = 0.0f;
    sceVu0CopyVector(pJnt->rot_speed, rot_speed);
    pJnt->rot_speed[3] = 0.0f;
}

#endif
