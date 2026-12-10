// Recovered from em01.cpp: Em01_action_fire_button at 0x1ad910, 480 bytes.
// big10 clean C

// Recovered from em01.cpp: Em01_action_fire_button at 0x1ad910, 480 bytes.

#ifndef RECOVERED_EM01_ACTION_FIRE_BUTTON_CPP
#define RECOVERED_EM01_ACTION_FIRE_BUTTON_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    void frame_add_set(int add, unsigned int work_attr);
};

class classCHARACTER;

class classOM {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

struct ACT_ATR_PARAM {
    unsigned char _pad_0[0x10];
    classCHARACTER *mpChar;         // +0x10
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *act_atr_check(float *pos, unsigned char type, unsigned char kind, short id, unsigned int flag);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mOm_id;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x448 - 0x220];
    long mChar_size;                // +0x448
    unsigned char _pad_450[0x484 - 0x450];
    classCHARACTER *mpTarget;       // +0x484
    unsigned char _pad_488[0x588 - 0x488];
    ACT_ATR_PARAM *mpAct_atr;       // +0x588
    int check_execute(classCHARACTER *pChar, unsigned char model, unsigned char kind, unsigned short flag);
    void com_attack_init(int id, int type, int timer);
    int com_attack_move(void);
};

class classEMNPC_CORE : public classCHARACTER {
};

class classEMNPC_EX : public classEMNPC_CORE {
};

class classEM_CTRLCODE {
public:
    void thread_mask(int);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x6e4 - 0x632];
    classOM *mpOm;                  // +0x6e4
};

extern float DAT_004367c0[];
extern classACT_ATR DAT_004e8080;
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
extern "C" float Vu0_distance(float *, float *);

static inline void fire_pos(float *vec, float *my, classOM *pOm)
{
    float *pos = pOm->mPos;

    sceVu0SubVector(vec, my, pos);
    sceVu0Normalize(vec, vec);
    sceVu0ScaleVector(vec, vec, 10.0f);
    sceVu0AddVector(vec, vec, pos);
}

void Em01_action_fire_button(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classOM *pOm;
    ACT_ATR_PARAM *pAct_atr_param;
    sceVu0FVECTOR vec;

    pOm = pCtrl->mpOm;
    if (!pOm) {
        Human_action_end(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pOm && Vu0_distance(pEm->mPos, pOm->mPos) < DAT_004367c0[(int)(pEm->mChar_size & 7)]) {
            fire_pos(vec, pEm->mPos, pOm);
            if ((pAct_atr_param = DAT_004e8080.act_atr_check(vec, 1, 4, pEm->mOm_id, 0))) {
                switch (pAct_atr_param->mpChar->check_execute(pEm, 4, 1, 0)) {
                case 1:
                    pEm->mpAct_atr = pAct_atr_param;
                    pEm->mpTarget = pAct_atr_param->mpChar;
                    pEm->com_attack_init(47, 0, 0);
                    pCtrl->thread_mask(0);
                    pCtrl->mTask_rno1 = 1;
                    return;
                case 0:
                    break;
                }
            }
        }
        Human_action_end(pEm, pCtrl);
        break;
    case 1:
        if (pEm->com_attack_move()) {
            pEm->mpMotion->frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1 = 10;
        }
        break;
    case 10:
        break;
    }
}

#endif
