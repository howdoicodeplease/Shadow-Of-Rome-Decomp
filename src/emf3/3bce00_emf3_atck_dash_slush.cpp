// Recovered from emf3.cpp: emf3_atck_dash_slush at 0x3bce00, 868 bytes.
// small clean C

// emf3_atck_dash_slush at 0x3bce00, 868 bytes.

#ifndef RECOVERED_EMF3_ATCK_DASH_SLUSH_CPP
#define RECOVERED_EMF3_ATCK_DASH_SLUSH_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2; // +0x30
};

class classCHARACTER {
public:
    void com_attack_param_init(int, int);
    void com_wep_ex_motion_set(int, int);
    void com_attack_param_set();
};

class classEMNPC_CORE {
public:
    void em_com_attack_horming(classOBJ_MODEL *, int);
};

class classMOTION_SPLINE {
public:
    virtual void f0();
    virtual int f1(int);
    virtual void f2(int, int);
    unsigned int frame_no_get(unsigned int);
    void frame_add_set(int, unsigned int);
};

struct EMF3_FREE {
    float m0;
    float m4;
    float mTarget_dist; // +0x8
};

class classEMNPC_EX {
public:
    char pad0[0x17];
    unsigned char m17;
    char pad18[0x20 - 0x18];
    unsigned long m20;
    char pad28[0x21c - 0x28];
    classMOTION_SPLINE *m21c;
    char pad220[0x270 - 0x220];
    int m270;
    char pad274[0x514 - 0x274];
    classOBJ_MODEL *mpTarget; // +0x514
    char pad518[0x739 - 0x518];
    unsigned char m739;
    char pad73a[0x9a0 - 0x73a];
    EMF3_FREE mFree; // +0x9a0
};

void emf3_atck_dash_slush(classEMNPC_EX *pEm)
{
    EMF3_FREE *pFree = &pEm->mFree;

    switch (pEm->m17) {
    case 0:
        pEm->m20 |= 8;
        ((classCHARACTER *)pEm)->com_attack_param_init(1, 0);
        pEm->m21c->f2(0xa02, 64);
        pEm->m270 = 180;
        pEm->m17++;
    case 1:
        if (pEm->mpTarget) {
            if (pEm->m270) {
                pEm->m270--;
            } else {
                pEm->m739 = 1;
                return;
            }
            if (pEm->mpTarget->mCondition2 & 8) {
                pEm->m739 = 1;
                return;
            }
            if (pEm->m21c->f1(0)) {
                pEm->m21c->f2(0xa02, 64);
            }
            if (pFree->mTarget_dist < 300.0f) {
                pEm->m20 |= 0x80000000UL;
                ((classCHARACTER *)pEm)->com_attack_param_init(1, 23);
                ((classCHARACTER *)pEm)->com_wep_ex_motion_set(1, 0);
                pEm->m21c->f2(0x339, 64);
                pEm->m17++;
            }
            break;
        }
        pEm->m739 = 1;
        return;
    case 2:
        pEm->m20 |= 0x40000000;
        if (pEm->m21c->frame_no_get(0) > 25) {
            if (pEm->mpTarget->mCondition2 & 8) {
                pEm->m739 = 1;
                return;
            }
            pEm->m20 |= 0x80000000UL;
            ((classCHARACTER *)pEm)->com_attack_param_init(1, 24);
            ((classCHARACTER *)pEm)->com_wep_ex_motion_set(1, 0);
            pEm->m21c->f2(0x53a, 64);
            pEm->m17++;
        }
        break;
    case 3:
        pEm->m20 |= 0x40000000;
        if (pEm->m21c->frame_no_get(0) > 24) {
            if (pEm->mpTarget->mCondition2 & 8) {
                pEm->m739 = 1;
                return;
            }
            pEm->m20 |= 0x80000000UL;
            ((classCHARACTER *)pEm)->com_attack_param_init(1, 25);
            ((classCHARACTER *)pEm)->com_wep_ex_motion_set(1, 0);
            pEm->m21c->f2(0x53b, 64);
            pEm->m17++;
        }
        break;
    case 4:
        if (pEm->m21c->f1(0)) {
            pEm->m21c->frame_add_set(0, 0);
            pEm->m739 = 1;
        }
        break;
    }
    ((classCHARACTER *)pEm)->com_attack_param_set();
    if (pEm->mpTarget) {
        ((classEMNPC_CORE *)pEm)->em_com_attack_horming(pEm->mpTarget, 64);
    }
}

#endif
