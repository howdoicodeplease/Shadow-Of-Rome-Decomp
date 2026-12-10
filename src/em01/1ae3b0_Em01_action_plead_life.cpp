// Recovered from em01.cpp: Em01_action_plead_life at 0x1ae3b0, 884 bytes.
// Em01_action_plead_life

#ifndef RECOVERED_EM01_ACTION_PLEAD_LIFE_CPP
#define RECOVERED_EM01_ACTION_PLEAD_LIFE_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
};

struct EM_INFO {
    unsigned char _pad_0[0x39];
    unsigned char m39;
    unsigned char _pad_3a[2];
    int m3c;
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;
    unsigned char mId;
    unsigned char _pad_3[0x20 - 3];
    unsigned long long mCondition;
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion_spline;
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;
    unsigned char _pad_272[0x732 - 0x272];
    signed char m732;
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;
    unsigned char mTask_rno2;
    unsigned char _pad_633[0x69c - 0x633];
    classOBJ_MODEL *mpCharacter_target;
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    EM_INFO *mpInfo;
};

extern int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void Set_body_urine(classEMNPC_EX *, float, int);
extern "C" void Set_ground_oil(classEMNPC_EX *, float *, unsigned short, unsigned char);
extern "C" void se_call_setid_com(unsigned int, classEMNPC_EX *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);

void Em01_action_plead_life(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    classOBJ_MODEL * pObj;
    int type;

    type = pCtrl->mpInfo->m39;
    pObj = pCtrl->mpCharacter_target;
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion_spline->frame_set((type ? 231 : 229) | 0xa00, 64);
        pEm->mTimer0 = pCtrl->mpInfo->m3c;
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno2 = 0;
        switch (pEm->mId) {
        case 1:
        case 5:
        case 11:
        case 17:
        case 20:
            if (!type && !(RAND_STEP() & 2)) {
                sceVu0FVECTOR norm = {0.0f, 1.0f, 0.0f, 1.0f};
                Set_body_urine(pEm, 10.0f, 300);
                Set_ground_oil(pEm, norm, 640, 5);
                pCtrl->mTask_rno2 = 1;
            }
            break;
        }
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion_spline->v1(0)) {
            pEm->m732 |= 1;
            com_wep_ex_motion_set(pEm, 0, 0);
            if (!type) {
                pEm->mpMotion_spline->frame_set(2790, 64);
            } else {
                pEm->mpMotion_spline->frame_set(232, 64);
            }
            pCtrl->mTask_rno1++;
            se_call_setid_com(0x2301090a, pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0, 0);
        }
        break;
    case 2:
        if (pEm->mTimer0 >= 0) {
            if (--pEm->mTimer0 <= 0) {
                if (!type) {
                    pEm->mpMotion_spline->frame_set(2685, 64);
                    frame_add_set(pEm->mpMotion_spline, 128, 0);
                    pCtrl->mTask_rno1++;
                } else {
                    pCtrl->mTask_rno1 = 10;
                }
            }
        }
        break;
    case 3:
        if (pEm->mpMotion_spline->v1(0)) {
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            pCtrl->mTask_rno1 = 10;
        }
        break;
    case 10:
        pEm->m732 &= ~1;
        pCtrl->mTask_rno1++;
        Human_action_end(pEm, pCtrl);
        break;
    }
    em_com_attack_horming(pEm, pObj, 64);
    pEm->mCondition |= 0x1000000000000001ULL;
    if (pCtrl->mTask_rno2) {
        pEm->mCondition |= 0x4000000000000000ULL;
    }
}

#endif
