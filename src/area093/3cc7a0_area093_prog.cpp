// Recovered from area093.cpp: area093_prog at 0x3cc7a0, 1240 bytes.
// group3 clean C

#ifndef RECOVERED_AREA093_PROG_CPP
#define RECOVERED_AREA093_PROG_CPP

// area093_prog at 0x3cc7a0, 1240 bytes (area093.cpp).
// Area 093: on entry, in scene 3 it brings the progress flags up to stage 67
// and starts the area's ambient sounds (also in scene 5), then arms the
// falling sound and the kill floor. While running in scene 3, it shows the
// intro message once, sets the clear flag when every enemy is down, and
// plays the falling scream when the player drops below -1000.

#include "include/vu0.h"

class classAREA {
public:
    unsigned char m0;                 // +0x00
};

class classPLAYER {
public:
    char pad0[0x90];
    float mPos[4];                    // +0x90
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int mode, float (*pPos)[4]);
};

class classSAVEDATA {
public:
    unsigned short get_scene_no(unsigned short);
};

class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
};

class classENEMY_MAN {
public:
    int scene_set_num_get(int);
    int scene_kill_cnt_get(int);
};

extern classWORK_MAN DAT_004e69e0;
extern classSAVEDATA DAT_00551c00;
extern classMESSAGE DAT_004f0830;
extern classENEMY_MAN DAT_004e7ce0;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern volatile unsigned int DAT_00552234;
extern unsigned int DAT_004ea16c;
extern float DAT_00485110[];
extern float DAT_00485120[];
extern unsigned char DAT_004b1fb4 __attribute__((section(".sdata")));

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Kill_floor_set(float *, float *, int);

void area093_prog(classAREA *pArea, int rno)
{
    classPLAYER *pPl;
    sceVu0FVECTOR pos;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    pos[0] = 1897.0f;
    pos[1] = -192.0f;
    pos[2] = -2933.0f;
    pos[3] = 1.0f;
    if (rno == 0) {
        switch (DAT_00551c00.get_scene_no(DAT_004be2e8)) {
        case 3:
            if (DAT_00552505 < 67) {
                DAT_00552504 = 0;
                DAT_00552505 = 67;
                DAT_00552234 &= ~0x100000;
                DAT_00552234 &= ~0x200000;
                DAT_00552234 &= ~0x400000;
                DAT_00552234 &= ~0x800000;
                DAT_00552234 &= ~0x1000000;
                DAT_00552234 &= ~0x2000000;
            } else if (DAT_00552505 == 67 && DAT_00552504 < 0) {
                DAT_00552504 = 0;
                DAT_00552234 &= ~0x2000000;
            }
            if (DAT_00552505 < 67) {
                DAT_00552505 = 67;
                DAT_00552504 = 1;
                DAT_00552234 &= ~0x100000;
                DAT_00552234 &= ~0x200000;
                DAT_00552234 &= ~0x400000;
                DAT_00552234 &= ~0x800000;
                DAT_00552234 &= ~0x1000000;
                DAT_00552234 &= ~0x2000000;
            } else if (DAT_00552505 == 67 && DAT_00552504 <= 0) {
                DAT_00552504 = 1;
                DAT_00552234 &= ~0x2000000;
            }
            se_call(0x250c00, 2352, 0, 0, 0, 0);
            se_call(0x30c00, 2305, pos, 0, 0, 0);
            break;
        case 5:
            se_call(0x250c00, 2352, 0, 0, 0, 0);
            se_call(0x30c00, 2305, pos, 0, 0, 0);
            break;
        }
        DAT_004b1fb4 = 1;
        Kill_floor_set(DAT_00485110, DAT_00485120, 0);
    } else {
        switch (DAT_00551c00.get_scene_no(DAT_004be2e8)) {
        case 3:
            if (!pArea->m0) {
                pArea->m0++;
            } else if (pArea->m0 == 1) {
                pArea->m0++;
                DAT_004f0830.set(33, 255, 0);
            }
            if (DAT_004e7ce0.scene_set_num_get(1) == DAT_004e7ce0.scene_kill_cnt_get(1)) {
                DAT_004ea16c |= 0x8000;
            }
            se_call(0x30c00, 2305, pos, 4, 0, 0);
            if (DAT_004b1fb4 != 0 && pPl->mPos[1] < -1000.0f) {
                se_call(0x14060800, (unsigned int)pPl, pPl->mPos, 0, 0, 0);
                DAT_004b1fb4 = 0;
            }
            break;
        case 5:
            se_call(0x30c00, 2305, pos, 4, 0, 0);
            break;
        }
    }
}

#endif
