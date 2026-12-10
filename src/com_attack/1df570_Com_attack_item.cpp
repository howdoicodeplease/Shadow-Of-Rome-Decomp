// Recovered from com_attack.cpp: Com_attack_item at 0x1df570, 876 bytes.
// small clean C

// Com_attack_item at 0x1df570, 876 bytes.

#ifndef RECOVERED_COM_ATTACK_ITEM_CPP
#define RECOVERED_COM_ATTACK_ITEM_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
    unsigned int frame_no_get(unsigned int);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x382];
    short mLife; // +0x382

    void status_set(int);
};

class classCHARACTER;

class classCTRL {
public:
    unsigned char _pad_0[0x18];
    unsigned char m18; // +0x18
    unsigned char _pad_19[0x77];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0x10];
    short mb0; // +0xb0
    short mb2; // +0xb2
    unsigned char _pad_b4[0x2cc];
    classCHARACTER *mpParent; // +0x380
};

class classWORK_MAN {
public:
    classCTRL *malloc(unsigned int, unsigned int, unsigned int, unsigned int);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[0x68];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0x12];
    short mb2; // +0xb2
    unsigned char _pad_b4[0x2c];
    char *me0; // +0xe0
    unsigned char _pad_e4[0x138];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x2da];
    short m4fa; // +0x4fa
    unsigned char _pad_4fc[0x24];
    classWEAPON *m520; // +0x520
    unsigned char _pad_524[0xfd];
    signed char m621; // +0x621
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624

    void com_attack_param_init(int, int);
    void com_wep_ex_motion_set(int, int);
    void com_attack_param_set();
};

extern classWORK_MAN DAT_004e69e0;

extern void RotVectorY(float *, float *, short);
extern "C" void sceVu0AddVector(float *, float *, float *);
extern void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

int Com_attack_item(classCHARACTER *pCom)
{
    classWEAPON *pWep;
    classCTRL *pCtrl;
    sceVu0FVECTOR pos0;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        switch (pCom->m621) {
        case 0:
            pCom->mpMotion_spline->frame_set(0xa26, 64);
            pCom->mCom_attack_rno0 = 3;
            break;
        case 1:
            pCom->com_attack_param_init(0, 0);
            pCom->com_wep_ex_motion_set(0, 0);
            pCom->mpMotion_spline->frame_set(0xa33, 64);
            pCom->mCom_attack_rno0 = 2;
            break;
        case 2:
            pCom->com_attack_param_init(1, 0);
            pCom->com_wep_ex_motion_set(0, 0);
            pCom->mpMotion_spline->frame_set(0xa47, 64);
            pCom->mCom_attack_rno0 = 1;
            break;
        case 3:
            pCom->com_attack_param_init(2, 1);
            pCom->com_wep_ex_motion_set(1, 0);
            pCom->mpMotion_spline->frame_set(0xa3e, 64);
            pCom->mCom_attack_rno0 = 1;
            break;
        case -1:
            pCom->com_wep_ex_motion_set(1, 0);
            pCom->mpMotion_spline->frame_set(0xa4f, 64);
            pCom->mCom_attack_rno0 = 1;
            break;
        default:
            return 1;
        }
        break;
    case 1:
        if (pCom->mpMotion_spline->v1(0))
            return 1;
        break;
    case 2:
        if (pCom->mpMotion_spline->frame_no_get(0) > 14) {
            if ((pCtrl = DAT_004e69e0.malloc(12, 7, 2, 0)) != 0) {
                pCtrl->mpParent = pCom;
                pCtrl->m18 = 0;
                pos0[2] = 50.0f;
                pos0[0] = 0.0f;
                pos0[1] = 0.0f;
                pos0[3] = 0.0f;
                RotVectorY(pos0, pos0, pCom->mb2);
                sceVu0AddVector(pCtrl->mPos, pos0, (float *)(pCom->me0 + 0x530));
                pCtrl->mb0 = pCom->m4fa;
                pCtrl->mb2 = pCom->mb2;
                se_call(0xdc70600, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
                pWep = pCom->m520;
                if (pWep && --pWep->mLife == 0)
                    pWep->status_set(13);
            }
            pCom->mCom_attack_rno0 = 1;
        }
        break;
    case 3:
        if (pCom->mpMotion_spline->frame_no_get(0) > 52) {
            se_call(0x2c100500, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
            pCom->mCom_attack_rno0 = 1;
        }
        break;
    }
    if (pCom->m621 > 0) {
        pCom->com_attack_param_set();
    } else {
        pCom->mCondition &= ~0x40000000UL;
        pCom->mCondition |= 0x2000000;
    }
    return 0;
}

#endif
