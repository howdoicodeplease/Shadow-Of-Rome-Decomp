// Recovered from ctrl02.cpp: ctrl02_move_init at 0x2a6480, 1296 bytes.

// Recovered from ctrl02.cpp: ctrl02_move_init at 0x2a6480, 1296 bytes.
// Sets up the training-ground controller: picks the course mode from the
// stage number, decides how many dummies there are and how they are laid out,
// creates each dummy controller from the mode's table (number, colour and
// kind; kinds 0 and 2 get the 0xf0 marker and become the tracked dummy),
// places them along the course and links them back. On mode 5 the first one
// is moved to its own spot; below mode 5 an enemy is also set.

#ifndef RECOVERED_CTRL02_MOVE_INIT_CPP
#define RECOVERED_CTRL02_MOVE_INIT_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classENEMY_MAN;
class classCHARACTER;
class classCTRL;

struct ENEMY_SET_INFO {
    unsigned char no;
    unsigned char kind;
    unsigned char attr;
    unsigned char pad[0x90 - 3];
};

struct CTRL02_CHILD_FREE {
    classCTRL *mpParent;            // +0x00
    unsigned char _pad_4[0x29];
    unsigned char mNo;              // +0x2d
    unsigned char m2e;              // +0x2e
    unsigned char m2f;              // +0x2f
    unsigned char _pad_30[0x16];
    short m46;                      // +0x46
    signed char m48;                // +0x48
    unsigned char _pad_49[3];
    int m4c;                        // +0x4c
    unsigned char _pad_50[9];
    unsigned char m59;              // +0x59
};

class classCTRL {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char mFree1;           // +0x19
    unsigned char _pad_1a[0x76];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir;                     // +0xb2
    unsigned char _pad_b4[0x2f0];
    void *mpFree;                   // +0x3a4
};

struct CTRL02_FREE {
    classCTRL *mpObj[8];            // +0x00
    classCHARACTER *mpChara;        // +0x20
    unsigned char _pad_24[0x10];
    int m34;                        // +0x34
    signed char mNum;               // +0x38
    signed char m39;                // +0x39
    unsigned char _pad_3a;
    unsigned char m3b;              // +0x3b
    short m3c;                      // +0x3c
    unsigned char _pad_3e[4];
    unsigned char m42;              // +0x42
    unsigned char m43;              // +0x43
    classCTRL *mpTarget;            // +0x44
    unsigned char _pad_48;
    unsigned char m49;              // +0x49
    unsigned char _pad_4a;
    unsigned char m4b;              // +0x4b
    unsigned char m4c;              // +0x4c
    unsigned char m4d;              // +0x4d
    short m4e;                      // +0x4e
    short m50;                      // +0x50
    unsigned char _pad_52[2];
    short m54;                      // +0x54
    unsigned char m56;              // +0x56
    unsigned char m57;              // +0x57
    unsigned char m58;              // +0x58
    unsigned char m59;              // +0x59
    unsigned char m5a;              // +0x5a
    unsigned char _pad_5b[2];
    unsigned char m5d;              // +0x5d
    unsigned char m5e;              // +0x5e
    signed char mMode;              // +0x5f
};

extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be2fd;
extern int DAT_004be330;
extern unsigned char DAT_00551402;
extern int DAT_004b1d64 __attribute__((section(".sdata")));
extern unsigned char *DAT_0045c890[];
extern classWORK_MAN DAT_004e69e0;
extern classENEMY_MAN DAT_004e7ce0;

extern "C" classCTRL * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" classCHARACTER * character_set(classENEMY_MAN *, int, ENEMY_SET_INFO *, float *, int, int, int);

void ctrl02_move_init(classCTRL * pCtrl)
{
    CTRL02_FREE * pCf;
    CTRL02_CHILD_FREE * pCf2;
    int info;
    int number;
    int d0;

    pCf = (CTRL02_FREE *)pCtrl->mpFree;
    if (DAT_004be2e8 == 0x30) pCf->mMode = 0;
    if (DAT_004be2e8 == 0x33) pCf->mMode = 1;
    if (DAT_004be2e8 == 0x34) pCf->mMode = 2;
    if (DAT_004be2e8 == 0x35) pCf->mMode = 3;
    if (DAT_004be2e8 == 0x36) pCf->mMode = 4;
    if (DAT_004be2e8 == 0x37) pCf->mMode = 5;

    switch (pCf->mMode) {
    case 0:
        pCf->mNum = 4;
        pCf->m39 = 4;
        break;
    case 1:
        pCf->mNum = 5;
        pCf->m39 = 4;
        break;
    case 2:
        pCf->mNum = 6;
        pCf->m39 = 5;
        break;
    case 4:
        pCf->mNum = 2;
        pCf->m39 = 6;
        break;
    case 5:
        pCf->mNum = 1;
        break;
    }

    DAT_004be2fd = 1;
    pCf->m3c = 255;
    pCf->m42 = 0;
    pCf->m43 = 3;
    pCf->m49 = 0;
    pCf->m4b = 0;
    pCf->m4c = 0;
    pCf->m4d = 0;
    pCf->m4e = 0;
    pCf->m56 = 0;
    pCf->m57 = 0;
    pCf->m58 = 0;
    pCf->m3b = 0;
    pCf->m50 = 0;
    pCf->m59 = 1;
    pCf->m54 = 0;
    pCf->m5a = 0;
    pCf->m5d = 0;
    pCf->m5e = 0;
    pCf->m34 = 6300;
    if (DAT_00551402 == 2) {
        pCf->m34 = 7800;
    }
    DAT_004be330 = 0;
    number = -1;
    DAT_004b1d64 = 0;

    for (d0 = 0; d0 < pCf->mNum; d0++) {
        info = DAT_0045c890[pCf->mMode][d0 * 3 + 1];
        switch (DAT_0045c890[pCf->mMode][d0 * 3 + 2]) {
        case 0:
        case 2:
            info |= 0xf0;
            break;
        case 1:
            number++;
            break;
        }
        pCf->mpObj[d0] = malloc(&DAT_004e69e0, 12, 1, 0, 0);
        pCf->mpObj[d0]->mFree0 = info;
        pCf->mpObj[d0]->mFree1 = number;
        pCf->mpObj[d0]->mPos[0] = 99150.0f - 2.0f * (float)d0;
        pCf->mpObj[d0]->mPos[1] = 100.0f;
        pCf->mpObj[d0]->mDir = 1024;
        if (info & 0xf0) {
            pCf->mpTarget = pCf->mpObj[d0];
        }
        switch (pCf->mNum) {
        case 1:
            pCf->mpObj[d0]->mPos[2] = 101000.0f;
            break;
        case 2:
            if (d0 == 0) {
                pCf->mpObj[0]->mPos[2] = 101150.0f;
            } else {
                pCf->mpObj[1]->mPos[2] = 100750.0f;
            }
            break;
        default:
            pCf->mpObj[d0]->mPos[2] = (float)(102000 - d0 * (2000 / (pCf->mNum - 1)));
            break;
        }
        pCf2 = (CTRL02_CHILD_FREE *)pCf->mpObj[d0]->mpFree;
        pCf2->mNo = d0;
        pCf2->m2e = 0;
        pCf2->m46 = 0;
        pCf2->m48 = -1;
        pCf2->m4c = 0;
        pCf2->m59 = DAT_0045c890[pCf->mMode][d0 * 3 + 0];
        pCf2->m2f = DAT_0045c890[pCf->mMode][d0 * 3 + 2];
        ((CTRL02_CHILD_FREE *)pCf->mpObj[d0]->mpFree)->mpParent = pCtrl;
    }

    if (pCf->mMode == 5) {
        pCf->mpObj[0]->mPos[0] = -8860.0f;
        pCf->mpObj[0]->mPos[1] = 70.0f;
        pCf->mpObj[0]->mPos[2] = 0.0f;
        pCf->mpObj[0]->mDir = 3096;
    }
    if (pCf->mMode < 5) {
        pCf = (CTRL02_FREE *)pCtrl->mpFree;
        float pos[4] = { 97250.0f, 0.0f, 103500.0f, 0.0f };
        ENEMY_SET_INFO set = { 0, 2, 0xf4 };
        pCf->mpChara = character_set(&DAT_004e7ce0, 0, &set, pos, 2048, 0, 0);
        *(classCTRL **)((char *)pCf->mpChara + 0x9b4) = pCtrl;
    }
    pCtrl->mRno1 = 1;
    pCtrl->mRno2 = 0;
    pCtrl->mRno3 = 0;
}

#endif
