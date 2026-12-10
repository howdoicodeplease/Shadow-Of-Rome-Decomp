// Recovered from com_attack.cpp: Com_attack_rob at 0x1dc8b0, 2136 bytes.
// fable2 clean C

// Recovered from com_attack.cpp: Com_attack_rob at 0x1dc8b0, 2136 bytes.
// Weapon rob struggle.  State 0 picks the grab motion from the victim's
// state.  State 1 runs the tug of war: button presses move the gauge (m270)
// one way and time moves it the other, the motion frame follows the gauge,
// and the struggle ends with the weapon taken (900) or the robber thrown
// off (880).  State 2 returns 1 when the motion ends.

#ifndef RECOVERED_COM_ATTACK_ROB_CPP
#define RECOVERED_COM_ATTACK_ROB_CPP

#include "include/vu0.h"

class classCAMERA_CTRL;
class classSAVEDATA;
class classOBJ_MODEL;
struct VIB_WORK;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int frame, int blend);
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[141];
    float mPos[4] __attribute__((aligned(16))); // +0x90
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[29];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[104];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[360];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[80];
    short m270; // +0x270
    short m272; // +0x272
    unsigned char _pad_274[468];
    unsigned long m448; // +0x448
    unsigned char _pad_450[52];
    classCHARACTER *m484; // +0x484
    short m488; // +0x488
    short m48a; // +0x48a
    unsigned char _pad_48c[4];
    int mHold_scr_adj_flag; // +0x490
    unsigned char _pad_494[44];
    int m4c0; // +0x4c0
    int mScr_adj_flag; // +0x4c4
    unsigned char _pad_4c8[84];
    classWEAPON *mpWeapon; // +0x51c
    unsigned char _pad_520[258];
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[11];
    unsigned int m630; // +0x630
    unsigned char _pad_634[48];
    signed char m664; // +0x664
    signed char m665; // +0x665
    unsigned char _pad_666[2];
    signed char m668; // +0x668
    unsigned char _pad_669[89];
    unsigned char m6c2; // +0x6c2
    unsigned char _pad_6c3[305];
    unsigned int m7f4; // +0x7f4
};

extern float DAT_004232f0[];
extern float DAT_00437890[][4];
extern char DAT_00551c00[];
extern char DAT_00523230[];
extern unsigned char DAT_004be304;
extern unsigned int DAT_004ecd34;
extern unsigned int DAT_004ec270;
extern unsigned char DAT_004b1ab0[] __attribute__((section(".sdata")));
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, int);
extern "C" int frame_no_max_get(classMOTION_SPLINE *, unsigned int);
extern "C" int gain_career(classSAVEDATA *, int, int);
extern "C" unsigned int frame_no_org_set(classMOTION_SPLINE *, unsigned int, unsigned int);
extern "C" void hold_pos_move(classCHARACTER *, classOBJ_MODEL *, float *, short, short, int, unsigned char);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);
extern "C" int set_1on1_aux_camera(classCAMERA_CTRL *, float *, float *, float, float, short, short, unsigned char);

static inline float sin_get(short dir)
{
    return DAT_004232f0[dir & 0xfff];
}

int Com_attack_rob(classCHARACTER *pChr)
{
    int frame;
    classCHARACTER *pCom = pChr;
    classCHARACTER *pTgt = pCom->m484;
    classWEAPON *pWep = pCom->mpWeapon;
    classWEAPON *pTgt_wep = pTgt->mpWeapon;
    int max;
    float rate;
    int cnt;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        switch (pTgt->m665 % 3) {
        case 0: com_wep_ex_motion_set(pCom, 4, 0); break;
        case 1: com_wep_ex_motion_set(pCom, 4, 2); break;
        case 2: com_wep_ex_motion_set(pCom, 4, 11); break;
        }
        if (pCom->mGroup == 0) {
            se_call_setid_com(0x1000050a, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
        }
        switch (pTgt->m448 & 7) {
        case 0:
        case 3:
            frame = 69;
            pCom->mCom_attack_timer = 4;
            break;
        case 1:
            frame = 69;
            pCom->mCom_attack_timer = 5;
            break;
        case 2:
            frame = 83;
            pCom->mCom_attack_timer = 6;
            break;
        }
        pCom->mpMotion_spline->set(frame | 0x3c0000, 2240);
        pCom->m270 = 60;
        pCom->m272 = 240;
        pCom->mCom_attack_rno0++;
        se_call(0x162f0600, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
        break;
    case 1:
        if (pCom->mGroup == 0) {
            if (pCom->m630 & 0x60000) {
                pCom->m270 += DAT_004b1ab0[DAT_004be304] * 20 / 100;
                set_common_vib(&DAT_004b1ba4, pCom->m6c2, 2, 7);
            }
            if (!(DAT_004ecd34 & 3)) {
                pCom->m270 -= pCom->mCom_attack_timer;
                set_common_vib(&DAT_004b1ba4, pCom->m6c2, 2, 2);
            }
        }
        else {
            if (pTgt->mGroup == 0 && (pCom->m7f4 & 0x60000)) {
                pCom->m270 -= DAT_004b1ab0[DAT_004be304] * 20 / 100;
                set_common_vib(&DAT_004b1ba4, pCom->m6c2, 2, 7);
            }
            if (!(DAT_004ecd34 & 3)) {
                pCom->m270 += pCom->mCom_attack_timer;
            }
        }
        if (pCom->m270 < 0) {
            pCom->m270 = 0;
        }
        if (pCom->m270 > 120) {
            pCom->m270 = 120;
        }
        if (pTgt->m664 != 19) {
            pCom->m270 = 120;
        }
        rate = 60.0f * (1.0f + sin_get((pCom->m270 - 60) << 4));
        frame = (RAND_STEP() & 7) + Vu0FloatToInt(rate) - 4;
        max = frame_no_max_get(pCom->mpMotion_spline, 0);
        if (frame <= 1) {
            frame = 2;
        }
        if (frame > max - 2) {
            frame = max - 2;
        }
        if (--pCom->m272 == 0) {
            if (pCom->m270 > 60) {
                pCom->m270 = 120;
            }
            else {
                pCom->m270 = 0;
            }
        }
        if (pCom->m270 == 120 || pWep != 0) {
            if (pTgt->m664 == 19) {
                pTgt->m668 = 3;
            }
            pCom->mpMotion_spline->set(900, 64);
            if (pCom->mGroup == 0) {
                se_call_setid_com(0x1300050a, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
                if (pTgt_wep != 0) {
                    se_call_setid_com(0x01000600, (unsigned int)pTgt_wep, pTgt_wep->mGroup, pTgt_wep->mId, pTgt_wep->mPos, 0, 0, 0);
                }
                else if (pWep != 0) {
                    se_call_setid_com(0x01000600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
                }
                gain_career((classSAVEDATA *)DAT_00551c00, 18, 1);
            }
            pCom->mCondition |= 0x40400000;
            pCom->mCom_attack_rno0++;
        }
        else if (pCom->m270 == 0 || pTgt_wep == 0) {
            if (pTgt->m664 == 19) {
                pTgt->m668 = 4;
            }
            pCom->mpMotion_spline->set(880, 64);
            if (pCom->mGroup == 0) {
                se_call_setid_com(0x0500050c, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
                gain_career((classSAVEDATA *)DAT_00551c00, 19, 1);
            }
            pCom->mCom_attack_rno0++;
        }
        else {
            frame_no_org_set(pCom->mpMotion_spline, frame << 8, 0);
            if (pTgt->m4c0 != 0 && (cnt = pTgt->m488) != 0) {
                hold_pos_move(pCom, (classOBJ_MODEL *)pTgt, DAT_00437890[pTgt->m665], pTgt->m48a, cnt, 255, 1);
                Dir_move(&pCom->mb2, Dir_get(pCom->mPos[0], pCom->mPos[2], pTgt->mPos[0], pTgt->mPos[2]), 2048);
            }
        }
        break;
    case 2:
        if (pCom->mpMotion_spline->end_check(0)) {
            return 1;
        }
        break;
    }
    if ((pCom->mGroup == 0 || pTgt->mGroup == 0) && pTgt->m488 >= pTgt->m48a) {
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
        sceVu0CopyVector(pos0, pCom->mPos);
        sceVu0CopyVector(pos1, pTgt->mPos);
        pos0[1] += 30.0f;
        pos1[1] += 30.0f;
        set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pos0, pos1, 0.5f, 1.4f, -100, 0, 60);
    }
    if (pCom->mCom_attack_rno0 <= 1) {
        float h;
        pCom->mHold_scr_adj_flag = pCom->mScr_adj_flag;
        h = pCom->mPos[1] - pTgt->mPos[1];
        if ((h < 0.0f ? -h : h) > 20.0f) {
            pCom->mHold_scr_adj_flag |= 0x10000000;
        }
        pCom->mCondition |= 0x1000400000UL;
    }
    pCom->mCondition |= 0x0020000000000000UL;
    return 0;
}

#endif
