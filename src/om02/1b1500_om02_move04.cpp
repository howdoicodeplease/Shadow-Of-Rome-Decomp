// Recovered from om02.cpp: om02_move04 at 0x1b1500, 1444 bytes.

// Recovered from om02.cpp: om02_move04 at 0x1b1500, 1444 bytes.
// Push-wheel object, waiting/aiming mode. Mode 0 arms its hit area above the
// wheel. While the player can grab it (throw check, hold flag, a matching
// hit area) it hands control to the player and moves to mode 4. Otherwise it
// shows the "push" prompt when the player stands near, aims the camera at a
// matching enemy behind it and turns its handle back to rest, ticking a
// squeak sound. In mode 4 (player in control) it turns the handle towards
// the camera, squeaks, and on the confirm/cancel buttons records the aim
// angles and returns 1; the cursor is drawn every frame.

#ifndef RECOVERED_OM02_MOVE04_CPP
#define RECOVERED_OM02_MOVE04_CPP

#include "include/vu0.h"

class classCHARACTER;
class classPLAYER;
class classOBJ_MODEL;
class classMESSAGE;

class classOBJ {
public:
    unsigned char m0;               // +0x00
    unsigned char m1;               // +0x01
    unsigned char m2;               // +0x02
    unsigned char _pad_3;
    unsigned char m4;               // +0x04
    unsigned char _pad_5[0x90 - 0x5];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mAng_y;                   // +0xb2
};

struct ACT_ATR_PARAM {
    unsigned char m0;               // +0x00
    unsigned char m1;               // +0x01
    unsigned char _pad_2[0xa - 0x2];
    short ma;                       // +0x0a
    short mc;                       // +0x0c
    unsigned char _pad_e[2];
    classOBJ * mpOwner;             // +0x10
    unsigned char _pad_14[0x20 - 0x14];
    sceVu0FVECTOR mPos;             // +0x20
    float m30;                      // +0x30
    unsigned char _pad_34[0x3c - 0x34];
    float m3c;                      // +0x3c
};

class classACT_ATR {
public:
    unsigned char _pad_0[4];
    ACT_ATR_PARAM * mpParam;        // +0x04
};

struct _JNT_WK {
    unsigned char _pad_0[0xc2];
    short mRot_y;                   // +0xc2
    unsigned char _pad_c4[0xe0 - 0xc4];
};

struct OM02_FREE {
    unsigned char m0;               // +0x00
    unsigned char m1;               // +0x01
    short m2;                       // +0x02
    short m4;                       // +0x04
    short m6;                       // +0x06
    void * mpWep;                   // +0x08
    ACT_ATR_PARAM * mpAhp;          // +0x0c
};

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char mKind;            // +0x04
    unsigned char _pad_5[0x17 - 0x5];
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x90 - 0x19];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0xd0 - 0xb4];
    _JNT_WK * mpJnt;                // +0xd0
    unsigned char _pad_d4[0x270 - 0xd4];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x780 - 0x272];
    OM02_FREE mFree;                // +0x780
};

extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classPLAYER * DAT_004e6e60;
extern unsigned int DAT_004bd310;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_005233a4;
extern short DAT_004c8b60;
extern short DAT_004c8b62;
extern unsigned char DAT_0055140f;

extern "C" int hit_attribute_change(classACT_ATR *, ACT_ATR_PARAM *, unsigned char, unsigned char);
extern "C" unsigned int Pl_throw_ck(classPLAYER *);
extern "C" ACT_ATR_PARAM * act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int aux_control_start(classPLAYER *, classOM *, void *, unsigned int, unsigned int);
extern "C" int queue(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" float sinf(float);
extern "C" float cosf(float);
extern "C" void Call_L1(float *);
extern "C" int Dir_move_diff(short *, short, short, int);
extern "C" void Om_jnt_make_matrix(_JNT_WK *);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
extern "C" void om02_cursor_disp(classOM *, float *, short, short);
extern "C" int om02_pl_control_wheel(classCHARACTER *);

// Point 200 units behind the enemy holding the hit area of this kind.
static inline int om02_target_pos(float * pos, int kind)
{
    ACT_ATR_PARAM * pAhp;
    int flag;

    pAhp = DAT_004e8080.mpParam;
    flag = 0;
    if (pAhp != 0 && pAhp->mpOwner != 0 && pAhp->mpOwner->m1 == 8 && pAhp->mpOwner->m2 == 2 &&
        (kind < 0 || pAhp->mpOwner->m4 == kind)) {
        sceVu0CopyVector(pos, pAhp->mpOwner->mPos);
        pos[0] += -200.0f * sinf(3.1415927f * pAhp->mpOwner->mAng_y / 2048.0f);
        pos[2] += -200.0f * cosf(3.1415927f * pAhp->mpOwner->mAng_y / 2048.0f);
        flag = 1;
    }
    return flag;
}

int om02_move04(classOM * pOm)
{
    OM02_FREE * pOf;
    int ret;
    unsigned int trg;
    unsigned int on;
    classPLAYER * pPl;
    _JNT_WK * pJnt;
    ACT_ATR_PARAM * pAhp;
    ACT_ATR_PARAM * pAhp_trg;
    sceVu0FVECTOR pos_tmp;

    pOf = &pOm->mFree;
    ret = 0;
    trg = DAT_004bd318;
    on = DAT_004bd310;
    pPl = DAT_004e6e60;
    pJnt = pOm->mpJnt;
    pAhp = DAT_004e8080.mpParam;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3 = 2;
        if (pOf->mpAhp != 0) {
            hit_attribute_change(&DAT_004e8080, pOf->mpAhp, 1, 1);
            sceVu0CopyVector(pOf->mpAhp->mPos, pOm->mPos);
            pOf->mpAhp->mPos[1] += 300.0f;
            pOf->mpAhp->m3c = 300.0f;
            pOf->mpAhp->ma = 0;
            pOf->mpAhp->mc = (pOm->mAng_y + 0x800) & 0xfff;
        }
    case 2:
        if (Pl_throw_ck(pPl) && (on & 0x100000)) {
            if ((pAhp_trg = act_atr_check(&DAT_004e8080, 0, 1, 1, pOm->mKind)) != 0) {
                if (aux_control_start(DAT_004e6e60, pOm, (void *)om02_pl_control_wheel, 0, 0)) {
                    break;
                }
                pOm->mRno3 = 4;
                if (pOf->mpAhp != 0) {
                    hit_attribute_change(&DAT_004e8080, pOf->mpAhp, 1, 1);
                    sceVu0CopyVector(pOf->mpAhp->mPos, pOm->mPos);
                    pOf->mpAhp->mPos[1] += 300.0f;
                    pOf->mpAhp->m3c = 300.0f;
                    pOf->mpAhp->ma = 0;
                    pOf->mpAhp->mc = (pOm->mAng_y + 0x800) & 0xfff;
                }
                break;
            }
        }
        if (pOm->mFree0 != 0) {
            queue(&DAT_004f0830, 700, DAT_0055140f ? 3 : 0, 0);
            break;
        }
        if (om02_target_pos(pos_tmp, pOm->mKind) == 1) {
            pos_tmp[1] += 150.0f;
            Call_L1(pos_tmp);
        }
        if (Dir_move_diff(&pJnt[1].mRot_y, 0, 16, 10)) {
            Om_jnt_make_matrix(&pJnt[1]);
            if (pOm->mTimer0 == 0) {
                se_call(0x6020b00, pOm, pOm->mPos, 0, 0, 0);
            }
            pOm->mTimer0++;
            if (pOm->mTimer0 >= 90) {
                pOm->mTimer0 = 0;
            }
        } else {
            pOm->mTimer0 = 0;
        }
        break;
    case 4:
        if (!(DAT_005233a4 & 4)) {
            pOm->mRno3 = 2;
        }
        if (pAhp != 0 && pAhp->m0 == 1 && pAhp->m1 == 1) {
            if (Dir_move_diff(&pJnt[1].mRot_y, DAT_004c8b62 + 0x800 - pOm->mAng_y, 16, 10)) {
                if (pOm->mTimer0 == 0) {
                    se_call(0x6020b00, pOm, pOm->mPos, 0, 0, 0);
                }
                pOm->mTimer0++;
                if (pOm->mTimer0 >= 90) {
                    pOm->mTimer0 = 0;
                }
            } else {
                pOm->mTimer0 = 0;
            }
            if ((trg & 0x200000) || (trg & 0xa0000)) {
                ret = 1;
                pOm->mFree.m2 = -DAT_004c8b60;
                pOm->mFree.m4 = DAT_004c8b62 + 0x800 - pOm->mAng_y;
                pOm->mFree.m6 = (DAT_004c8b62 + 0x800) & 0xfff;
            }
        }
        Om_jnt_make_matrix(&pJnt[1]);
        om02_cursor_disp(pOm, pOf->mpAhp->mPos, -DAT_004c8b60, (DAT_004c8b62 + 0x800) & 0xfff);
        break;
    }
    return ret;
}

#endif
