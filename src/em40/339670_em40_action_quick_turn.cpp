// Recovered from em40.cpp: em40_action_quick_turn at 0x339670, 632 bytes.
// group3 clean C

#ifndef RECOVERED_EM40_ACTION_QUICK_TURN_CPP
#define RECOVERED_EM40_ACTION_QUICK_TURN_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
};

class classCHARACTER {
public:
    char pad0[0x90];
    float mPos[4];
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x90 - 0x28];
    float mPos[4];
    char pad1a[0xb2 - 0xa0];
    short mDir;
    char pad1b[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x750 - 0x220];
    short m750;
    char pad3[0x775 - 0x752];
    unsigned char m775;
};

struct TASK_WORK {
    char pad0[0x39];
    unsigned char m39;
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    unsigned char mTask_rno2;
    char pad1[0x69c - 0x633];
    classCHARACTER *mpCharacter_target;
    char pad2[0xb54 - 0x6a0];
    TASK_WORK *mpTask;
};

extern "C" short Dir_ck__Fsss(short, short, short);
extern "C" short Dir_get__Fffff(float, float, float, float);
extern "C" void Human_action_end__FP13classEMNPC_EXP18classEM_CONTROLLER(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void Pos_set__FP14classOBJ_MODELfff(classEMNPC_EX *, float, float, float);
extern "C" void em40_action_jump00__FP13classEMNPC_EXP18classEM_CONTROLLER(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);
extern "C" void motion_adj_neck_dir__15classEMNPC_COREFi(classEMNPC_EX *, int);
extern "C" unsigned char motion_no_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);

void em40_action_quick_turn(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classCHARACTER *pChr = pCtrl->mpCharacter_target;
    unsigned char save;
    int dir;
    unsigned char no;

    pEm->m775 = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pChr == 0) {
            Human_action_end__FP13classEMNPC_EXP18classEM_CONTROLLER(pEm, pCtrl);
            return;
        }
        save = pCtrl->mpTask->m39;
        pCtrl->mpTask->m39 = 1;
        em40_action_jump00__FP13classEMNPC_EXP18classEM_CONTROLLER(pEm, pCtrl);
        pCtrl->mpTask->m39 = save;
        pCtrl->mTask_rno2 = 0;
    case 1:
        if (pEm->mpMotion->v1(0)) {
            pEm->m750 = 1;
            pEm->mpMotion->frame_set(0x50e, 0x40);
            motion_adj_neck_dir__15classEMNPC_COREFi(pEm, 10);
            pEm->m750 = 0;
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        Pos_set__FP14classOBJ_MODELfff(pEm, 0.0f, 0.0f, 11.0f);
        if (frame_no_get__18classMOTION_SPLINEFUi(pEm->mpMotion, 0) > 14) {
            pCtrl->mTask_rno1++;
            if (pChr != 0) {
                dir = Dir_get__Fffff(pEm->mPos[0], pEm->mPos[2], pChr->mPos[0], pChr->mPos[2]);
                dir = Dir_ck__Fsss(pEm->mDir, dir, 0x400);
                if (dir != 0) {
                    pEm->mpMotion->frame_set(((short)dir > 0 ? 0x16 : 0x15) | 0x500, 0x40);
                    pEm->m750 = 1;
                    break;
                }
            }
            pEm->mpMotion->frame_set(0x50544, 0x40);
        }
        break;
    case 3:
        if (pEm->mpMotion->v1(0)) {
            no = motion_no_get__18classMOTION_SPLINEFUi(pEm->mpMotion, 0);
            switch (no) {
            case 0x16:
            case 0x15:
                pEm->m750 = 2;
                break;
            }
            frame_add_set__18classMOTION_SPLINEFiUi(pEm->mpMotion, 0, 0);
            Human_action_end__FP13classEMNPC_EXP18classEM_CONTROLLER(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
    pEm->m20 |= 2;
}

#endif
