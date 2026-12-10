// Recovered from area022.cpp: area022_main at 0x3e0f30, 456 bytes.

#ifndef RECOVERED_AREA022_MAIN_CPP
#define RECOVERED_AREA022_MAIN_CPP

// Recovered area022_main at 0x3e0f30, 456 bytes.
// Area 022 main loop. When the action check fires, shows the wear-check
// message (window type 4 or 1); otherwise handles a pending area jump. Then,
// after a cooldown, a dart hit on weapon 161 or 164 starts a flower shower
// above the weapon, facing away from it. Always keeps the area ambience SE.

#include "include/vu0.h"

class classACT_ATR;
class classMESSAGE;
class ACT_ATR_PARAM;

class classWEAPON {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
};

struct A022_FREE {
    signed char mWear_no;           // +0x0
    unsigned char _pad_1[3];
    classWEAPON *pWep;              // +0x4
    int mTimer;                     // +0x8
};

class classAREA {
public:
    unsigned char _pad_0[16];
    signed char mFree[12];          // +0x10 (A022_FREE)
    unsigned char _pad_1c[0x38];
    int mJump_no;                   // +0x54
};

extern int DAT_004e8080 __attribute__((section(".data")));
extern int DAT_004f0830 __attribute__((section(".data")));
extern int DAT_00567850 __attribute__((section(".data")));
extern unsigned char DAT_0055140f __attribute__((section(".data")));
extern unsigned char DAT_00552527 __attribute__((section(".data")));
extern unsigned char DAT_00552512 __attribute__((section(".data")));
extern short DAT_004f5740 __attribute__((section(".data")));
extern "C" ACT_ATR_PARAM *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" short area022_wear_check(signed char);
extern "C" int queue(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" classWEAPON *area022_dart_hit_check(classAREA *, unsigned int, unsigned char);
extern "C" unsigned int Set_flower_shower(float *, unsigned short, unsigned short, float, unsigned int, unsigned int, float, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void area022_main(classAREA *pArea)
{
    A022_FREE *pAf = (A022_FREE *)pArea->mFree;
    short mess_id;
    classWEAPON *pWep;
    sceVu0FVECTOR center;

    if (act_atr_check((classACT_ATR *)&DAT_004e8080, 1, 5, 0, 255)) {
        mess_id = area022_wear_check(pArea->mFree[0]);
        if (mess_id >= 0) {
            queue((classMESSAGE *)&DAT_004f0830, mess_id, DAT_0055140f ? 4 : 1, 0);
        }
    } else if (DAT_00552527) {
        DAT_00552527 = 0;
        pArea->mJump_no = DAT_004f5740;
        if (DAT_00552512 > 0 && DAT_00552512 < 12) {
            area_jump_req_set(pArea, 4, 14, 0, DAT_00552512);
        }
    }
    if (pAf->mTimer > 0) {
        pAf->mTimer--;
    } else {
        pWep = area022_dart_hit_check(pArea, 161, 4);
        if (pWep == 0) {
            pWep = area022_dart_hit_check(pArea, 164, 7);
        }
        if (pWep != 0) {
            pAf->pWep = pWep;
            pAf->mTimer = 60;
            sceVu0CopyVector(center, pWep->mPos);
            center[1] = 280.0f;
            Set_flower_shower(center, 0xfe80, pWep->mDir_y + 2048, 10.0f, 48, 1, 0.0f, 32);
        }
    }
    se_call(0x30c00, 544, (float *)&DAT_00567850, 4, 0, 0);
}

#endif
