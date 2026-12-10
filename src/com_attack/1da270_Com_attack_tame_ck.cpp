// Recovered from com_attack.cpp: Com_attack_tame_ck at 0x1da270, 832 bytes.
// small clean C

// Com_attack_tame_ck at 0x1da270, 832 bytes.

#ifndef RECOVERED_COM_ATTACK_TAME_CK_CPP
#define RECOVERED_COM_ATTACK_TAME_CK_CPP

#include "include/vu0.h"

extern "C" float sinf(float);

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void set(unsigned int, unsigned int);

    unsigned char motion_no_get(unsigned int);
    unsigned int frame_no_get(unsigned int);
    unsigned int attr_get(unsigned int);
    void attr_set(unsigned int, unsigned int);
    void frame_add_set(int, unsigned int);
    unsigned int frame_no_org_set(unsigned int, unsigned int);
};

class classCHARACTER {
public:
    unsigned char mBe_flag;
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[0x1e];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[0x1f4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x40c];
    unsigned int mPad_flag; // +0x62c
    unsigned char _pad_630[0x21];
    signed char mTame_result; // +0x651
    signed char mTame_init; // +0x652
    unsigned char _pad_653[3];
    short mTame_cnt; // +0x656
    short mTame_blink; // +0x658
    short mTame_max; // +0x65a
    float mTame_shake; // +0x65c

    void com_attack_param_change();
};

class classPLAYER : public classCHARACTER {
};

void Com_attack_tame_ck(classCHARACTER *pCom, int check_frame, int mode)
{
    classPLAYER *pPl;
    unsigned int motion_no;
    unsigned int frame_no;
    int frame_add;
    unsigned int pad_flag;

    motion_no = pCom->mpMotion_spline->motion_no_get(0);
    frame_no = pCom->mpMotion_spline->frame_no_get(0);
    pPl = (classPLAYER *)pCom;
    if (mode) {
        pad_flag = pPl->mPad_flag & 0x40000;
    } else {
        pad_flag = pPl->mPad_flag & 0x20000;
    }
    if (pCom->mTame_init == 0) {
        pCom->mTame_init = 1;
        if (check_frame < frame_no) {
            pCom->mTame_result = -1;
        }
    }
    if (pCom->mGroup != 0) return;
    if (pCom->mTame_result != 0) return;
    if (frame_no < check_frame) return;
    if (pad_flag && pCom->mTame_max == 0) {
        if (frame_no < check_frame + 5) {
            pCom->mTame_cnt++;
            if (pCom->mTame_cnt > 60) {
                pCom->mTame_cnt = 60;
            }
            pCom->mTame_shake = 8.0f * -sinf(0.0055555557f * (3.1415927f * (1.5f * pCom->mTame_cnt)));
            frame_add = 224 - pCom->mTame_cnt * 20;
            if (frame_add < 8) {
                if (pCom->mTame_blink & 3) {
                    pCom->mpMotion_spline->attr_set(pCom->mpMotion_spline->attr_get(0) & ~0x80, 0);
                    frame_add = 20;
                } else {
                    pCom->mpMotion_spline->attr_set(pCom->mpMotion_spline->attr_get(0) | 0x80, 0);
                    frame_add = 36;
                }
                pCom->mTame_blink++;
            }
        } else {
            pCom->mTame_shake = 0.0f;
            frame_add = 28;
            pCom->mpMotion_spline->attr_set(pCom->mpMotion_spline->attr_get(0) & ~0x80, 0);
            pCom->mTame_max++;
        }
        pCom->mpMotion_spline->frame_add_set(frame_add, 0);
        pCom->mCondition |= 0x400000000;
        return;
    }
    pCom->mpMotion_spline->attr_set(pCom->mpMotion_spline->attr_get(0) & ~0x80, 0);
    if (frame_no >= check_frame + 5) {
        if (pCom->mTame_max) {
            pCom->com_attack_param_change();
            pCom->mTame_result = 1;
            pCom->mCondition |= 0x480000000;
        } else {
            pCom->mTame_result = -1;
        }
        pCom->mTame_cnt = 0;
        pCom->mpMotion_spline->set(motion_no | 0x200 | frame_no << 16, 64);
        pCom->mpMotion_spline->frame_add_set(256, 0);
    } else if (pCom->mTame_max == 0) {
        pCom->mTame_result = -1;
        pCom->mpMotion_spline->frame_no_org_set(pCom->mpMotion_spline->frame_no_get(0) << 8, 0);
        pCom->mpMotion_spline->frame_add_set(256, 0);
    }
}

#endif
