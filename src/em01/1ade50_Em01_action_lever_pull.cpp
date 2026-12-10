// Recovered from em01.cpp: Em01_action_lever_pull at 0x1ade50, 860 bytes.
// group2 clean C: em02_action_lever_pull template; Em01_lever_check_pos_get as a static inline

// Em01_action_lever_pull at 0x1ade50, 860 bytes. em02_action_lever_pull template.

#ifndef RECOVERED_EM01_ACTION_LEVER_PULL_CPP
#define RECOVERED_EM01_ACTION_LEVER_PULL_CPP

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
    unsigned char _pad_220[0x270 - 0x220];
    short m270;                     // +0x270
    unsigned char _pad_272[0x28c - 0x272];
    unsigned int m28c;              // +0x28c
    unsigned char _pad_290[0x448 - 0x290];
    unsigned long m448;             // +0x448
    unsigned char _pad_450[0x484 - 0x450];
    classCHARACTER *mpTarget;       // +0x484
    unsigned char _pad_488[0x48e - 0x488];
    unsigned char m48e;
    unsigned char _pad_48f[0x588 - 0x48f];
    ACT_ATR_PARAM *mpAct_atr;       // +0x588
    int check_execute(classCHARACTER *pChar, unsigned char model, unsigned char kind, unsigned short flag);
    void com_attack_init(int id, int type, int timer);
    int com_attack_move(void);
};

struct EM01_FREE {
    classOBJ_MODEL *pRel;           // +0x0
    unsigned char m4;
    signed char m5;
};

class classEMNPC_CORE : public classCHARACTER {
};

class classEMNPC_EX : public classEMNPC_CORE {
public:
    unsigned char _pad_x[0x9a0 - sizeof(classCHARACTER)];
    EM01_FREE mFree;                // +0x9a0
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
extern float DAT_004367b0[];
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
extern "C" float Vu0_distance(float *, float *);
classOBJ_MODEL *Em0f_lever_rel_get(classOBJ_MODEL *pObj);

static inline int Em01_lever_check_pos_get(float *v, classEMNPC_EX *p, classOBJ_MODEL *m)
{
    sceVu0SubVector(v, p->mPos, m->mPos);
    sceVu0Normalize(v, v);
    sceVu0ScaleVector(v, v, 10.0f);
    sceVu0AddVector(v, v, m->mPos);
    return 0;
}

void Em01_action_lever_pull(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classOBJ_MODEL *pObj;
    EM01_FREE *pFree;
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
            pEm->com_attack_init(45, 0, 0);
            pEm->m20 |= 0x20000000000000;
            pCtrl->mTask_rno1 = 1;
            break;
        }
        if (pObj && Vu0_distance(pEm->mPos, pObj->mPos) < DAT_004367b0[pEm->m448 & 7]) {
            Em01_lever_check_pos_get(vec, pEm, pObj);
            if ((pAct_atr_param = DAT_004e8080.act_atr_check(vec, 1, 4, pEm->mOm_id, 0))) {
                switch (pAct_atr_param->mpChar->check_execute(pEm, 4, 1, 0)) {
                case 1:
                    pEm->mpAct_atr = pAct_atr_param;
                    pEm->mpTarget = pAct_atr_param->mpChar;
                    pFree->pRel = Em0f_lever_rel_get((classOBJ_MODEL *)pEm->mpTarget);
                    pFree->m4 = 0;
                    pEm->com_attack_init(45, 0, 0);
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
        pEm->m270 = 20;
        pEm->mpMotion->set(pEm->m270 << 8, 64);
        pEm->m28c &= ~0x20;
        pCtrl->mTask_rno1++;
    case 11:
        if (--pEm->m270 == 0) {
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
