// Recovered from com_attack.cpp: Com_attack_sleeper_hold at 0x1daee0, 1516 bytes.
// Fable clean C

#ifndef RECOVERED_COM_ATTACK_SLEEPER_HOLD_CPP
#define RECOVERED_COM_ATTACK_SLEEPER_HOLD_CPP

// Com_attack_sleeper_hold at 0x1daee0 (com_attack.cpp).
// Sleeper hold on a held victim.  States 0 to 2 start the hold motion and
// turn towards the victim.  State 3 is the struggle: button presses and
// time move the gauge (m270), the motion frame follows it with a little
// jitter, and it ends at gauge 0 (state 10, success) or at 120, a lost
// grip weapon or a height gap (state 20, thrown off).  States 12 and 21
// return 1 when the closing motion ends.

#include "include/vu0.h"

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
    unsigned char _pad_a0[738];
    short m382; // +0x382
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
    unsigned char _pad_274[528];
    classCHARACTER *m484; // +0x484
    short m488; // +0x488
    short m48a; // +0x48a
    unsigned char _pad_48c[4];
    int mHold_scr_adj_flag; // +0x490
    unsigned char _pad_494[44];
    int m4c0; // +0x4c0
    int mScr_adj_flag; // +0x4c4
    unsigned char _pad_4c8[88];
    classWEAPON *mpWeapon_lh; // +0x520
    unsigned char _pad_524[253];
    signed char m621; // +0x621
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[11];
    unsigned int m630; // +0x630
    unsigned char _pad_634[142];
    unsigned char m6c2; // +0x6c2
};

class classPLAYER : public classCHARACTER {
};

extern float DAT_004232f0[];
extern float DAT_00437b70[];
extern unsigned char DAT_004be304;
extern unsigned int DAT_004ecd34;
extern unsigned int DAT_004ec270;
extern unsigned char DAT_004b1ab0[] __attribute__((section(".sdata")));
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" int frame_no_max_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int frame_no_org_set(classMOTION_SPLINE *, unsigned int, unsigned int);
extern "C" void hold_pos_move(classCHARACTER *, classOBJ_MODEL *, float *, short, short, int, unsigned char);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);
extern "C" int life_set(classWEAPON *, int, int);

static inline float sin_get(short dir)
{
    return DAT_004232f0[dir & 0xfff];
}

int Com_attack_sleeper_hold(classCHARACTER *pCom)
{
    classPLAYER *pPl;
    classCHARACTER *pHold_char = pCom->m484;
    classWEAPON *pWep_lh = pCom->mpWeapon_lh;
    int frame_no;
    int frame_no_max;
    float rate;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        com_wep_ex_motion_set(pCom, 0, 0);
        pCom->mpMotion_spline->set(2640, 64);
        pCom->mCom_attack_rno0++;
    case 1:
        if (frame_no_get(pCom->mpMotion_spline, 0) < 4) {
            pPl = (classPLAYER *)pCom->m484;
            Dir_move(&pCom->mb2, Dir_get(pCom->mPos[0], pCom->mPos[2], pPl->mPos[0], pPl->mPos[2]), 128);
        } else {
            pCom->mCom_attack_rno0++;
        }
        break;
    case 2:
        if (frame_no_get(pCom->mpMotion_spline, 0) > 20) {
            pCom->mpMotion_spline->set(0x3c005d, 64);
            pCom->m270 = 60;
            pCom->m272 = 60;
            pCom->mCom_attack_rno0++;
        }
        break;
    case 3:
        if (pCom->m630 & 0x60000) {
            life_set(pWep_lh, 0, -2);
            pCom->m270 -= DAT_004b1ab0[DAT_004be304] * 8 / 100;
            set_common_vib(&DAT_004b1ba4, pCom->m6c2, 2, 7);
        }
        if (!(DAT_004ecd34 & 1)) {
            pCom->m270++;
            set_common_vib(&DAT_004b1ba4, pCom->m6c2, 2, 2);
        }
        if (pCom->m270 < 0) {
            pCom->m270 = 0;
        }
        if (pCom->m270 > 120) {
            pCom->m270 = 120;
        }
        rate = 60.0f * (1.0f + sin_get((pCom->m270 - 60) << 4));
        frame_no = (RAND_STEP() & 7) + Vu0FloatToInt(rate) - 4;
        frame_no_max = frame_no_max_get(pCom->mpMotion_spline, 0);
        if (frame_no < 2) {
            frame_no = 2;
        }
        if (frame_no > frame_no_max - 2) {
            frame_no = frame_no_max - 2;
        }
        frame_no_org_set(pCom->mpMotion_spline, frame_no << 8, 0);
        if (pHold_char->m4c0 != 0) {
            int n = pHold_char->m488;
            if (n != 0) {
                hold_pos_move(pCom, (classOBJ_MODEL *)pHold_char, DAT_00437b70, pHold_char->m48a, n, 255, 1);
                Dir_move(&pCom->mb2, Dir_get(pCom->mPos[0], pCom->mPos[2], pHold_char->mPos[0], pHold_char->mPos[2]), 2048);
            }
        }
        {
            float h;
            pCom->mHold_scr_adj_flag = pCom->mScr_adj_flag;
            h = pCom->mPos[1] - pHold_char->mPos[1];
            if ((h < 0.0f ? -h : h) > 20.0f) {
                pCom->mHold_scr_adj_flag |= 0x10000000;
            }
        }
        if (pCom->m270 == 0 && pWep_lh->m382 != 0) {
            pCom->m621 = 1;
            pCom->mCom_attack_rno0 = 10;
        } else if (pCom->m270 == 120 || pWep_lh->m382 == 0 || (pCom->mHold_scr_adj_flag & 0x10000000)) {
            pCom->m621 = 2;
            pCom->mCom_attack_rno0 = 20;
        }
        if (pCom->m272 == 0) {
            se_call_setid_com(0x18000600, (unsigned int)pWep_lh, 6, pWep_lh->mId, pWep_lh->mPos, 0, 0, 0);
            pCom->m272 = 60;
        } else {
            pCom->m272--;
        }
        break;
    case 10:
        pCom->mpMotion_spline->set(2644, 64);
        pCom->mCom_attack_rno0++;
    case 11:
        if (frame_no_get(pCom->mpMotion_spline, 0) > 210) {
            set_common_vib(&DAT_004b1ba4, pCom->m6c2, 2, 1);
            pCom->mCom_attack_rno0++;
        }
        break;
    case 12:
        if (pCom->mpMotion_spline->end_check(0)) {
            return 1;
        }
        break;
    case 20:
        pCom->mpMotion_spline->set(2641, 64);
        pCom->mCom_attack_rno0++;
    case 21:
        if (pCom->mpMotion_spline->end_check(0)) {
            return 1;
        }
        break;
    }
    if (pCom->mCom_attack_rno0 < 11) {
        pCom->mCondition |= 16UL << 32;
    }
    pCom->mCondition |= (0x200000UL << 32) | 0x40000000;
    return 0;
}

#endif
