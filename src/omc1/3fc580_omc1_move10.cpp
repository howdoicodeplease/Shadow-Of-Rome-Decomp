// Recovered from omc1.cpp: omc1_move10 at 0x3fc580, 904 bytes.
// omc1_move10

#ifndef RECOVERED_OMC1_MOVE10_CPP
#define RECOVERED_OMC1_MOVE10_CPP

#include "include/vu0.h"

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    unsigned char *pChar;
};

struct WORK_MAN_HEAD {
    WORK_MAN_LIST *mpList[16];
};

class classOM {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    float mPos[4];       // +0x90
    unsigned char _pad_a0[0xb0 - 0xa0];
    short mb0;           // +0xb0
    short mb2;           // +0xb2
    unsigned char _pad_b4[0x270 - 0xb4];
    short mTimer0;       // +0x270
};

extern WORK_MAN_HEAD DAT_004e69e0;
extern int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
extern "C" int omc1_add_scr_hit(classOM *, unsigned char);
extern "C" unsigned int Set_flower_shower(float *, unsigned short, unsigned short, float, unsigned int, unsigned int, float, unsigned int);

static inline int omc1_obj_near(classOM * pOm)
{
    int flag = 0;
    unsigned char * pObj;
    WORK_MAN_LIST * pList;

    for (pList = DAT_004e69e0.mpList[4]; pList; pList = pList->next) {
        pObj = pList->pChar;
        if (pObj[0] && pObj[2] == 183 && (signed char)pObj[0x399] == 8) {
            if ((pOm->mPos[0] - *(float *)(pObj + 0x90)) * (pOm->mPos[0] - *(float *)(pObj + 0x90)) +
                (pOm->mPos[1] - *(float *)(pObj + 0x94)) * (pOm->mPos[1] - *(float *)(pObj + 0x94)) +
                (pOm->mPos[2] - *(float *)(pObj + 0x98)) * (pOm->mPos[2] - *(float *)(pObj + 0x98)) < 1600.0f) {
                flag = 1;
                break;
            }
        }
    }
    return flag;
}

void omc1_move10(classOM * pOm)
{
    sceVu0FVECTOR center;

    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3++;
        pOm->mb0 = -1024;
        se_call(0x01c10b00, pOm, pOm->mPos, 0, 0, 0);
        break;
    case 1:
        pOm->mb0 += 128;
        if (pOm->mb0 >= 0) {
            pOm->mRno3++;
            pOm->mb0 = 0;
            pOm->mTimer0 = (RAND_STEP() & 0x1f) + 48;
            omc1_add_scr_hit(pOm, 1);
        }
        break;
    case 2:
        if (pOm->mTimer0-- <= 0) {
            pOm->mRno3++;
            omc1_add_scr_hit(pOm, 0);
        } else if (omc1_obj_near(pOm) == 1) {
            pOm->mRno3 = 5;
            omc1_add_scr_hit(pOm, 0);
        }
        break;
    case 3:
        pOm->mRno3++;
        se_call(0x02c10b00, pOm, pOm->mPos, 0, 0, 0);
    case 4:
        pOm->mb0 -= 128;
        if (pOm->mb0 < -1023) {
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
            pOm->mb0 = -1024;
        }
        break;
    case 5:
        pOm->mRno3++;
        sceVu0CopyVector(center, pOm->mPos);
        center[1] += 130.0f;
        Set_flower_shower(center, 0xfe80, pOm->mb2, 2.0f, 16, 1, 0.0f, 32);
    case 6:
        if (!omc1_obj_near(pOm)) {
            pOm->mRno3++;
            omc1_add_scr_hit(pOm, 0);
        }
        break;
    case 7:
        pOm->mb0 -= 128;
        if (pOm->mb0 < -1023) {
            pOm->mb0 = -1024;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
        }
        break;
    }
}

#endif
