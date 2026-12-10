// Recovered from area005.cpp: area005_scenario_move at 0x1eaac0, 732 bytes.
// area005_scenario_move

#ifndef RECOVERED_AREA005_SCENARIO_MOVE_CPP
#define RECOVERED_AREA005_SCENARIO_MOVE_CPP

#include "include/vu0.h"

class classACT_ATR;
class classMESSAGE;
struct ACT_ATR_PARAM;

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x8f];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x382 - 0xa0];
    short mLife;                    // +0x382
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;            // +0x0
    classEMNPC_CORE *pChar;         // +0x4
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *mpList[16];
};

class classAREA {
public:
    unsigned char mRno;             // +0x0
    unsigned char _pad_1[0x9c - 1];
    unsigned int m9c;               // +0x9c
};

struct AREA_REQ {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
};

struct HIT_TBL {
    unsigned char _pad_0[0x10];
    ACT_ATR_PARAM *mpParam;         // +0x10
    unsigned char _pad_14[4];
    unsigned short m18;             // +0x18
    unsigned char _pad_1a[6];
};

extern classAREA Area;
extern classWORK_MAN DAT_004e69e0;
extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern HIT_TBL DAT_0043bee0[];
extern unsigned int DAT_00552230;
extern int DAT_0055265c;
extern int DAT_004e7cf0;
extern AREA_REQ DAT_004be2f8;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" ACT_ATR_PARAM * act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int queue(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" void se_call(unsigned int, classPLAYER *, float *, unsigned int, signed char, unsigned char);
extern "C" int hit_delete(classACT_ATR *, ACT_ATR_PARAM *);

int area005_scenario_move(void)
{
    classPLAYER * pPl;
    int ret;
    WORK_MAN_LIST * pList;
    classEMNPC_CORE * pNp;
    HIT_TBL * pTbl;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    ret = 0;
    if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
        if (DAT_00552230 & 0x100) {
            for (pList = DAT_004e69e0.mpList[1]; pList; pList = pList->next) {
                pNp = pList->pChar;
                if (pNp->mFlag && pNp->mLife > 0) {
                    if ((pNp->mPos[0] - pPl->mPos[0]) * (pNp->mPos[0] - pPl->mPos[0])
                      + (pNp->mPos[2] - pPl->mPos[2]) * (pNp->mPos[2] - pPl->mPos[2]) < 1000000.0f) {
                        ret = 1;
                    } else if (queue(&DAT_004f0830, 14, 255, 0) >= 0) {
                        se_call(0x9040b00, pPl, pPl->mPos, 0, 0, 0);
                    }
                }
            }
        } else if (queue(&DAT_004f0830, 14, 255, 0) >= 0) {
            se_call(0x9040b00, pPl, pPl->mPos, 0, 0, 0);
        }
    }

    switch (Area.mRno) {
    case 0:
        Area.mRno++;
        break;
    case 1:
        if (DAT_00552230 & 0x80) {
            Area.mRno++;
            se_call(0xe000c00, pPl, pPl->mPos, 0, 0, 0);
        }
        break;
    case 2:
        if (DAT_00552230 & 0x100) {
            Area.mRno++;
        }
        break;
    case 3:
        if (ret == 1) {
            DAT_004be2f8.m1 = 1;
            Area.mRno++;
            DAT_004be2f8.m0 = 2;
            DAT_004be2f8.m2 = 2;
            Area.m9c |= 0x800;
            DAT_0055265c += DAT_004e7cf0;
            for (pTbl = DAT_0043bee0; pTbl->m18 == 0; pTbl++) {
                if (pTbl->mpParam) hit_delete(&DAT_004e8080, pTbl->mpParam);
            }
        }
        break;
    }
    return ret;
}

#endif
