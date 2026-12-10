// Recovered from om02.cpp: om02_move00 at 0x1b1ab0, 936 bytes.

// Recovered from om02.cpp: om02_move00 at 0x1b1ab0, 936 bytes.
// Main step of the om02 stone. Step 0 places the hit area above the stone.
// Step 1 waits for the player to push it with the stone weapon and starts
// the push control (om02_pl_control_stone); otherwise it shows message 664
// when the stone is ready. Step 2 waits for the pushed weapon (state 1) and
// takes it over. Step 3 waits for the player's control to end.
//
// Matching notes: the `pWep = 0; if (pWep != 0) {...}` block is dead but
// retail keeps it; the weapon's m1b store comes before status_set, which
// puts it in the call's delay slot.

#ifndef RECOVERED_OM02_MOVE00_CPP
#define RECOVERED_OM02_MOVE00_CPP

#include "include/vu0.h"

class classCHARACTER {
public:
    unsigned char _pad_0[0x584];
    int m584;                       // +0x584
};

struct ACT_ATR_PARAM {
    unsigned char _pad_0[0xa];
    short ma;                       // +0x0a
    short mc;                       // +0x0c
    unsigned char _pad_e[0x20 - 0xe];
    sceVu0FVECTOR mPos;             // +0x20
    float m30;                      // +0x30
    unsigned char _pad_34[0x3c - 0x34];
    float m3c;                      // +0x3c
};

class classOM;

class classWEAPON {
public:
    unsigned char m0;               // +0x00
    unsigned char m1;               // +0x01
    unsigned char m2;               // +0x02
    unsigned char _pad_3[0x1b - 0x3];
    unsigned char m1b;              // +0x1b
    unsigned char _pad_1c[0x270 - 0x1c];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x384 - 0x272];
    void * m384;                    // +0x384
    void * m388;                    // +0x388
    unsigned char _pad_38c[0x397 - 0x38c];
    signed char m397;               // +0x397
    unsigned char _pad_398;
    unsigned char m399;             // +0x399
};

struct OM02_FREE {
    unsigned char m0;               // +0x00
    unsigned char m1;               // +0x01
    unsigned char _pad_2[0x8 - 0x2];
    classWEAPON * mpWep;            // +0x08
    ACT_ATR_PARAM * mpAhp;          // +0x0c
};

class classOM {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x90 - 0x19];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x270 - 0xb4];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x780 - 0x272];
    OM02_FREE mFree;                // +0x780
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST * mpNext;         // +0x00
    classWEAPON * mpObj;            // +0x04
};

extern unsigned char DAT_004e8080[];
extern unsigned char DAT_004f0830[];
extern WORK_MAN_LIST * DAT_004e69f0;
extern classCHARACTER * DAT_004e6e60;
extern unsigned char DAT_0055140f;

extern "C" int om02_set_ready_check(classOM *);
extern "C" int om02_pl_control_stone(classCHARACTER *);
extern "C" int aux_control_start(classCHARACTER *, classOM *, int (*)(classCHARACTER *), unsigned int, unsigned int);
extern "C" int hit_attribute_change(void *, ACT_ATR_PARAM *, unsigned char, unsigned char);
extern "C" void status_set(classWEAPON *, int);
extern "C" int queue(void *, short, unsigned char, unsigned int);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);

int om02_move00(classOM * pOm)
{
    OM02_FREE * pOf;
    int ret;
    classWEAPON * pWep;
    int pl_control_ck;

    pOf = &pOm->mFree;
    ret = 0;
    pl_control_ck = 0;
    pOf->m1 = 0;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3 = 1;
        if (pOf->mpAhp != 0) {
            sceVu0CopyVector(pOf->mpAhp->mPos, pOm->mPos);
            pOf->mpAhp->mPos[1] += 300.0f;
            pOf->mpAhp->m3c = 300.0f;
        }
    case 1:
        om02_set_ready_check(pOm);
        if (pOm->mFree0 != 0) {
            WORK_MAN_LIST * pList;
            for (pList = DAT_004e69f0; pList != 0; pList = pList->mpNext) {
                pWep = pList->mpObj;
                if (pWep->m0 != 0 && pWep->m2 == 9 && pWep->m397 == 2 && pWep->m384 == DAT_004e6e60) {
                    if (aux_control_start(DAT_004e6e60, pOm, om02_pl_control_stone, 0, 0) == 0) {
                        if (pOf->mpAhp != 0) {
                            hit_attribute_change(DAT_004e8080, pOf->mpAhp, 2, 13);
                        }
                        pOm->mRno3 = 2;
                        pl_control_ck = 1;
                    }
                    break;
                }
            }
        }
        if (pl_control_ck == 0) {
            pWep = 0;
            if (pWep != 0) {
                pOm->mTimer0 = 0;
                pOm->mFree.mpWep = pWep;
                pWep->m1b = 0;
                status_set(pWep, 11);
                pWep->m399 = 11;
                pWep->m384 = pOm;
                pWep->m388 = pOm;
                pWep->mTimer0 = 0;
                if (pOf->mpAhp != 0) {
                    hit_attribute_change(DAT_004e8080, pOf->mpAhp, 1, 1);
                    sceVu0CopyVector(pOf->mpAhp->mPos, pOm->mPos);
                    pOf->mpAhp->mPos[1] += 300.0f;
                    pOf->mpAhp->m3c = 300.0f;
                    pOf->mpAhp->ma = 0;
                    pOf->mpAhp->mc = (pOm->mAng_y + 0x800) & 0xfff;
                }
                ret = 1;
            } else if (pOm->mFree0 != 0) {
                queue(DAT_004f0830, 664, DAT_0055140f ? 3 : 0, 0);
            }
        }
        break;
    case 2: {
        WORK_MAN_LIST * pList;
        for (pList = DAT_004e69f0; pList != 0; pList = pList->mpNext) {
            pWep = pList->mpObj;
            if (pWep->m0 != 0 && pWep->m2 == 9 && pWep->m397 == 1) {
                pOm->mRno3 = 3;
                pOm->mTimer0 = 0;
                pOm->mFree.mpWep = pWep;
                pWep->m1b = 0;
                status_set(pWep, 11);
                pWep->m399 = 11;
                pWep->m384 = pOm;
                pWep->m388 = pOm;
                pWep->mTimer0 = 0;
                se_call(0x3020b00, pOm, pOm->mPos, 0, 0, 0);
                return ret;
            }
        }
        if (DAT_004e6e60->m584 == 0) {
            pOm->mRno3 = 1;
        }
        break;
    }
    case 3:
        if (DAT_004e6e60->m584 == 0) {
            pOm->mTimer0 = 0;
            if (pOf->mpAhp != 0) {
                hit_attribute_change(DAT_004e8080, pOf->mpAhp, 1, 1);
            }
            ret = 1;
        }
        break;
    }
    return ret;
}

#endif
