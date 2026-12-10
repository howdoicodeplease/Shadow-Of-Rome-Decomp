// Recovered from em22.cpp: em22_pl_ctrl01 at 0x358590, 940 bytes.
// group3 clean C

#ifndef RECOVERED_EM22_PL_CTRL01_CPP
#define RECOVERED_EM22_PL_CTRL01_CPP

// em22_pl_ctrl01 at 0x358590, 940 bytes (em22.cpp).
// em22 (the statue) holding the player, version 1: the player takes the
// grab, then each impact of the em22 motion shakes the pad and screen and
// costs life. Breaking free throws the player with a damage strength that
// grows with how hurt em22 is, and ends em22's camera; running out of
// life plays the death motion.

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int mot, int blend);
};

class classSCREEN_EFFECT;
class classCAMERA_CTRL;
struct VIB_WORK;

struct EM22_FREE {
    unsigned char _pad_0[0x1d];
    unsigned char m1d;              // +0x1d
    unsigned char m1e;              // +0x1e
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x380 - 0x220];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x9a0 - 0x384];
    EM22_FREE mFree;                // +0x9a0
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char _pad_2[20];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x21c - 0x17];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x382 - 0x220];
    short mLife;                    // +0x382
    unsigned char _pad_384[0x4cd - 0x384];
    signed char m4cd;               // +0x4cd
    unsigned char _pad_4ce[2];
    unsigned char m4d0;             // +0x4d0
    unsigned char _pad_4d1[0x584 - 0x4d1];
    classEMNPC_CORE *mpAux_control; // +0x584
    unsigned char _pad_588[0x665 - 0x588];
    signed char mCom_damage_type;   // +0x665
    unsigned char _pad_666[0x66d - 0x666];
    unsigned char m66d;             // +0x66d
    unsigned char _pad_66e[0x6c2 - 0x66e];
    unsigned char m6c2;             // +0x6c2
};

extern classSCREEN_EFFECT DAT_004e6980;
extern classCAMERA_CTRL DAT_00523230;
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));
extern short DAT_00442fb8;
extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void com_damage_init(classCHARACTER *, int, int, int, int, signed char);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, signed char);
extern "C" void quake_on(classSCREEN_EFFECT *, unsigned char, unsigned short, unsigned short, unsigned short);
extern "C" int Pl_life_set(classCHARACTER *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void aux_control_end(classCHARACTER *, int);
extern "C" int com_damage_move(classCHARACTER *);
extern "C" void em22_camera_ctrl(classEMNPC_CORE *, unsigned short, float);
extern "C" void camera_aux_control_end(classCAMERA_CTRL *);

unsigned int em22_pl_ctrl01(classCHARACTER *pCom)
{
    classEMNPC_CORE *pEm;
    EM22_FREE *pFree;
    int dmg;
    unsigned char lv;
    int i;

    pEm = pCom->mpAux_control;
    pFree = &pEm->mFree;
    switch (pCom->mRno2) {
    case 0:
        com_damage_init(pCom, 70, 0, 0, 0, 0);
        if (pCom->mGroup == 0) {
            set_common_vib(&DAT_004b1ba4, pCom->m6c2, 2, 3);
        }
        pCom->mRno2++;
        break;
    case 1:
        if (seq_get(pEm->mpMotion, 0) & 0xc0000000) {
            if (pCom->mGroup == 0) {
                set_common_vib(&DAT_004b1ba4, pCom->m6c2, 2, 5);
                quake_on(&DAT_004e6980, 0, 0, 768, 20);
            }
            if (Pl_life_set(pCom, -DAT_00442fb8, 0)) {
                pCom->mRno2 = 5;
                pCom->m4cd = -1;
                return 0;
            }
        }
        if (com_damage_move(pCom)) {
            pCom->m66d = 1;
            lv = 0;
            if (pCom->mLife >= 0) {
                if (pEm) {
                    for (i = 0; i < 4; i++) {
                        if (pEm->mLife >= (3 - i) * pEm->mLife_max / 4) {
                            lv = i;
                            i = 5;
                        }
                    }
                }
                switch (lv) {
                case 0:
                    dmg = 200;
                    break;
                case 1:
                    dmg = 250;
                    break;
                case 2:
                    dmg = 290;
                    break;
                case 3:
                    dmg = 320;
                    break;
                }
                dmg += RAND_STEP() % 50;
                com_damage_init(pCom, 11, 1, dmg, 0, 0);
                if (pFree->m1d) {
                    em22_camera_ctrl(pEm, 18, 0.1f);
                    camera_aux_control_end(&DAT_00523230);
                    pFree->m1d = 0;
                }
                pCom->mRno2++;
            } else {
                aux_control_end(pCom, 0);
                pFree->m1e = 0;
                return 1;
            }
        }
        break;
    case 2:
        if (com_damage_move(pCom)) {
            pCom->m4d0 = 60;
            aux_control_end(pCom, 0);
            pFree->m1e = 0;
            return 1;
        }
        break;
    case 5:
        if (pCom->mpMotion->end_check(0)) {
            pCom->mpMotion->set(0x1976, 64);
            pCom->mRno2++;
        }
        break;
    case 6:
        if (pCom->mpMotion->end_check(0)) {
            frame_add_set(pCom->mpMotion, 0, 0);
            pCom->m4cd = 1;
            pCom->mCom_damage_type = 1;
            aux_control_end(pCom, 1);
            pFree->m1e = 0;
        }
        break;
    }
    return 0;
}

#endif
