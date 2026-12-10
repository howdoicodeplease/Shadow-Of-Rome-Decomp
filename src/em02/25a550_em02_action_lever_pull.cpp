// Recovered from em02.cpp: em02_action_lever_pull at 0x25a550, 1012 bytes.
// modelled on Em01_action_fire_button

#ifndef RECOVERED_EM02_ACTION_LEVER_PULL_CPP
#define RECOVERED_EM02_ACTION_LEVER_PULL_CPP

#include "include/vu0.h"

struct MOT_INFO {
    unsigned char _pad_0[0x2e8];
    unsigned char m2e8;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int no, int blend);
    unsigned char _pad_4[0x34 - 4];
    unsigned int m34;
    unsigned char _pad_38[0x1d0 - 0x38];
    MOT_INFO *m1d0;
    unsigned int motion_no_get(unsigned int no);
    void frame_add_set(int add, unsigned int work_attr);
};

class classCHARACTER;

class classOBJ_MODEL {
public:
    unsigned char m0;
    unsigned char _pad_1[0x30 - 1];
    unsigned long m30;
    unsigned char _pad_38[0x90 - 0x38];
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
    unsigned char _pad_0[0x20];
    unsigned long m20;              // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mOm_id;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x244 - 0x220];
    float m244;
    float m248;
    unsigned char _pad_24c[0x28c - 0x24c];
    unsigned int m28c;              // +0x28c
    unsigned char _pad_290[0x484 - 0x290];
    classCHARACTER *mpTarget;       // +0x484
    unsigned char _pad_488[0x48e - 0x488];
    unsigned char m48e;
    unsigned char _pad_48f[0x4c8 - 0x48f];
    signed char m4c8;
    unsigned char _pad_4c9[0x588 - 0x4c9];
    ACT_ATR_PARAM *mpAct_atr;       // +0x588
    int check_execute(classCHARACTER *pChar, unsigned char model, unsigned char kind, unsigned short flag);
    void com_attack_init(int id, int type, int timer);
    int com_attack_move(void);
    void com_wep_motion_set(void);
};

struct EM02_FREE {
    classOBJ_MODEL *pRel;           // +0x0
    unsigned char m4;
    signed char m5;
};

class classEMNPC_CORE : public classCHARACTER {
};

class classEMNPC_EX : public classEMNPC_CORE {
public:
    unsigned char _pad_x[0x9a0 - sizeof(classCHARACTER)];
    EM02_FREE mFree;                // +0x9a0
};

class classEM_CTRLCODE {
public:
    void write_reg(int no, float val, int reg);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0x69c - 0x632];
    classOBJ_MODEL *mpObj;          // +0x69c
};

extern classACT_ATR DAT_004e8080;
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
extern "C" float Vu0_distance(float *, float *);
void Em01_lever_check_pos_get(float *pos, classEMNPC_EX *pEm, classOBJ_MODEL *pObj);
classOBJ_MODEL *Em0f_lever_rel_get(classOBJ_MODEL *pObj);
void Pos_set(classOBJ_MODEL *pObj, float x, float y, float z);

void em02_action_lever_pull(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classOBJ_MODEL *pObj;
    EM02_FREE *pFree;
    ACT_ATR_PARAM *pAct_atr_param;
    sceVu0FVECTOR vec;

    pObj = pCtrl->mpObj;
    pFree = &pEm->mFree;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pFree->m5) {
            pFree->m5 = 0;
            Human_action_end(pEm, pCtrl);
            pEm->m28c &= ~0x20;
            break;
        }
        pEm->m28c |= 0x20;
        if ((unsigned char)pEm->mpMotion->motion_no_get(0) == 186 && pEm->mpMotion->m1d0->m2e8 == 2) {
            pEm->com_attack_init(46, 0, 0);
            pEm->m20 |= 0x20000000000000;
            pCtrl->mTask_rno1 = 1;
            break;
        }
        if (pObj && Vu0_distance(pEm->mPos, pObj->mPos) < 160.0f) {
            Em01_lever_check_pos_get(vec, pEm, pObj);
            if ((pAct_atr_param = DAT_004e8080.act_atr_check(vec, 1, 4, pEm->mOm_id, 0))) {
                switch (pAct_atr_param->mpChar->check_execute(pEm, 4, 1, 0)) {
                case 1:
                    pEm->mpAct_atr = pAct_atr_param;
                    pEm->mpTarget = pAct_atr_param->mpChar;
                    pFree->pRel = Em0f_lever_rel_get((classOBJ_MODEL *)pEm->mpTarget);
                    pFree->m4 = 0;
                    pEm->com_attack_init(46, 0, 0);
                    pCtrl->mTask_rno1 = 1;
                    return;
                case 0:
                    break;
                }
            }
        }
        pEm->m28c &= ~0x20;
        Human_action_end(pEm, pCtrl);
        break;
    case 1:
        pEm->com_attack_move();
        if (pFree->pRel == 0) {
            pCtrl->write_reg(1, 1.0f, 39);
            pCtrl->mTask_rno1 = 10;
            break;
        }
        if ((pFree->pRel->m0 & 8) || (pFree->pRel->m30 & 0x400000000)) {
            pCtrl->write_reg(1, 1.0f, 39);
            pCtrl->mTask_rno1 = 10;
            break;
        }
        if (!pObj) pCtrl->mTask_rno1 = 10;
        break;
    case 10:
        pEm->m48e = 0;
        pEm->mpMotion->set(0xa21, 64);
        pEm->m4c8 = 1;
        pEm->m28c &= ~0x20;
        pEm->m248 = -7.0f;
        pEm->m244 = 12.833333f;
        pCtrl->mTask_rno1++;
    case 11:
        pEm->m244 -= 1.5f;
        Pos_set((classOBJ_MODEL *)pEm, 0.0f, pEm->m244, pEm->m248);
        if (pEm->mpMotion->end_check(0)) pEm->mpMotion->frame_add_set(0, 0);
        if (pEm->m4c8) {
            pEm->mpMotion->m34 |= 8;
            break;
        }
        pEm->com_wep_motion_set();
        pEm->mpMotion->set(290, 64);
        pCtrl->mTask_rno1++;
        break;
    case 12:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
