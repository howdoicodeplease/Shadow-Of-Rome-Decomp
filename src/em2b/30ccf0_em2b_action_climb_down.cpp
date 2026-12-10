// Recovered from em2b.cpp: em2b_action_climb_down at 0x30ccf0, 428 bytes.
// big10 clean C

// Recovered from em2b.cpp: em2b_action_climb_down at 0x30ccf0, 428 bytes.
// em2b climbs down a ladder: it looks up the ladder action attribute in
// front of it (or, with none, just ends the action), snaps to 45 units from
// the ladder facing it, plays the climb motion with jump state 2, and ends
// the action when the motion ends.

#ifndef RECOVERED_EM2B_ACTION_CLIMB_DOWN_CPP
#define RECOVERED_EM2B_ACTION_CLIMB_DOWN_CPP

class classACT_ATR;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);

    unsigned char _pad_4[48];
    unsigned int mAttr;             // +0x34
};
struct ACT_ATR_PARAM {
    char pad0[0x30];
    float mPos[3];                  // +0x30
    int mDir;                       // +0x3c
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad0b[0x90 - 0x28];
    float mPos[4];                  // +0x90
    char pad0c[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad2[0x4c8 - 0x220];
    signed char mJump_flag;         // +0x4c8
    char pad3[0x588 - 0x4c9];
    ACT_ATR_PARAM *mAct_atr_param;  // +0x588
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;       // +0x631
    char pad1[0x698 - 0x632];
    signed char mAction_end_flag;   // +0x698
};

extern classACT_ATR DAT_004e8080;
extern float DAT_004232f0[];

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" ACT_ATR_PARAM *act_atr_check(classACT_ATR *, float *, unsigned char, unsigned char, short, unsigned int);
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);

static inline float Sin(short ang)
{
    return DAT_004232f0[ang & 0xfff];
}

static inline float Cos(short ang)
{
    return DAT_004232f0[(ang + 0x400) & 0xfff];
}

void em2b_action_climb_down(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    ACT_ATR_PARAM *pAtr;

    pEm->mCondition |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set(pEm, 4, 231);
        pAtr = act_atr_check(&DAT_004e8080, pEm->mPos, 2, 2, pEm->mDir_y, 2);
        if (!pAtr) {
            Human_motion_set(pEm, 0, 10, 80);
            pCtrl->mAction_end_flag = 1;
            pCtrl->mTask_rno1 = 2;
            break;
        }
        pEm->mAct_atr_param = pAtr;
        pEm->mPos[0] = pEm->mAct_atr_param->mPos[0] - 45.0f * Sin(pEm->mAct_atr_param->mDir);
        pEm->mPos[2] = pEm->mAct_atr_param->mPos[2] - 45.0f * Cos(pEm->mAct_atr_param->mDir);
        pEm->mDir_y = pEm->mAct_atr_param->mDir & 0xfff;
        pEm->mpMotion->set(2740, 64);
        pEm->mpMotion->mAttr |= 8;
        pEm->mJump_flag = 2;
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0)) {
            Human_motion_set(pEm, 0, 10, 80);
            pEm->mJump_flag = 0;
            pCtrl->mAction_end_flag = 1;
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
