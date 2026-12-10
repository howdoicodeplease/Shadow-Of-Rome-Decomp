// Recovered from om44.cpp: Om44_SE_Controler at 0x3e2720, 308 bytes.

// Om44_SE_Controler at 0x3e2720, 308 bytes.

#ifndef RECOVERED_OM44_SE_CONTROLER_CPP
#define RECOVERED_OM44_SE_CONTROLER_CPP

#include "include/vu0.h"

class classPLAYER;
class classWORK_MAN;

class classOM {
public:
    unsigned char _pad_0[0x3a6];
    short mSecall_check; // +0x3a6
};

extern int DAT_004e69e0 __attribute__((section(".data")));

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void Se_kill(unsigned int, unsigned int);
extern "C" float Fpu_distance(float *, float *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int,
                        signed char, unsigned char);

void Om44_SE_Controler(classOM * pOm, unsigned char rno)
{
    classPLAYER * pPl;
    float distance;
    sceVu0FVECTOR pl_pos;

    get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);

    if (rno == 0) {
        pOm->mSecall_check &= ~0x4000;
        Se_kill(0x10020c00, (unsigned int)pOm);
    }

    pPl = *(classPLAYER **)0x507e20;
    sceVu0CopyVector(pl_pos, (const float *)pPl);
    pl_pos[3] = 1.0f;
    distance = Fpu_distance(pl_pos, (float *)((char *)pOm + 0x90));

    if (distance < 700.0f) {
        if (pOm->mSecall_check & 0x4000) {
            se_call(0x10020c00, (unsigned int)pOm,
                    (float *)((char *)pOm + 0x90), 4, 0, 0);
        } else {
            se_call(0x10020c00, (unsigned int)pOm,
                    (float *)((char *)pOm + 0x90), 0, 0, 0);
            pOm->mSecall_check |= 0x4000;
        }
    } else {
        Se_kill(0x10020c00, (unsigned int)pOm);
        pOm->mSecall_check &= ~0x4000;
    }
}

#endif
