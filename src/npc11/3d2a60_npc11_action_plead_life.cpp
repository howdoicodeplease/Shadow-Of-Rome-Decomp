// Recovered from npc11.cpp: npc11_action_plead_life at 0x3d2a60, 720 bytes.

#ifndef RECOVERED_NPC11_ACTION_PLEAD_LIFE_CPP
#define RECOVERED_NPC11_ACTION_PLEAD_LIFE_CPP

// Recovered from npc11.cpp: npc11_action_plead_life at 0x3d2a60, 720 bytes.
// npc11 begs for its life. It plays a kneel motion (one of two, by the
// controller's type) for the controller's set time, the first type sometimes
// wetting itself as it starts. When the time is up it plays the get-up
// motion, or ends the action straight away for the other type. Each frame it
// keeps facing its target and stays marked as begging.

#include "include/vu0.h"

class classOBJ_MODEL;
class classEM_CTRLCODE;

class classMOTION_SPLINE {
public:
    virtual void f0();
    virtual int f1(int);
    virtual void f2(int, int);
    void frame_add_set(int frame, unsigned int flag);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x1f4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x50];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x4c0];
    signed char mChop_prio_flag;    // +0x732

    void com_wep_ex_motion_set(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void em_com_attack_horming(classOBJ_MODEL *pTarget, int spd);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

struct EM_CTRL_PARAM {
    unsigned char _pad_0[0x39];
    unsigned char mType;            // +0x39
    unsigned char _pad_3a[2];
    int mTime;                      // +0x3c
};

class classEM_CTRLCODE {
public:
    void thread_mask(int);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x6a];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[0x4b4];
    EM_CTRL_PARAM *mpParam;         // +0xb54
};

extern int DAT_004ec270;
unsigned int Set_body_urine(classOBJ_MODEL *pObj, float time, unsigned int num);
unsigned int Set_ground_oil(classOBJ_MODEL *pObj, float *norm, unsigned short size, unsigned char type);
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void npc11_action_plead_life(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classOBJ_MODEL *pObj;
    int type;

    type = pCtrl->mpParam->mType;
    pObj = pCtrl->mpCharacter_target;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->com_wep_ex_motion_set(0, 0);
        pEm->mpMotion_spline->f2((type ? 83 : 85) | 0xa00, 64);
        pEm->mTimer0 = pCtrl->mpParam->mTime;
        ((classEM_CTRLCODE *)pCtrl)->thread_mask(0);
        if (type == 0 && !(RAND() & 2)) {
            sceVu0FVECTOR norm = {0.0f, 1.0f, 0.0f, 1.0f};
            Set_body_urine((classOBJ_MODEL *)pEm, 10.0f, 300);
            Set_ground_oil((classOBJ_MODEL *)pEm, norm, 640, 5);
        }
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion_spline->f1(0)) {
            pEm->mChop_prio_flag |= 1;
            pEm->com_wep_ex_motion_set(0, 0);
            if (type == 0) {
                pEm->mpMotion_spline->f2(2646, 64);
            } else {
                pEm->mpMotion_spline->f2(84, 64);
            }
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pEm->mTimer0 >= 0) {
            if (--pEm->mTimer0 <= 0) {
                if (type == 0) {
                    pEm->mpMotion_spline->f2(0x640a2f, 64);
                    pEm->mpMotion_spline->frame_add_set(512, 0);
                    pCtrl->mTask_rno1++;
                } else {
                    pCtrl->mTask_rno1 = 10;
                }
            }
        }
        break;
    case 3:
        if (pEm->mpMotion_spline->f1(0)) {
            pEm->mpMotion_spline->frame_add_set(0, 0);
            pCtrl->mTask_rno1 = 10;
        }
        break;
    case 10:
        pEm->mChop_prio_flag &= ~1;
        pCtrl->mTask_rno1++;
        Human_action_end(pEm, pCtrl);
        break;
    }
    pEm->em_com_attack_horming(pObj, 64);
    pEm->mCondition |= 0x1000000000000001;
}

#endif
