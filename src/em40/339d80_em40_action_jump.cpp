// Recovered from em40.cpp: em40_action_jump at 0x339d80, 380 bytes.
// small thread clean C

#ifndef RECOVERED_EM40_ACTION_JUMP_CPP
#define RECOVERED_EM40_ACTION_JUMP_CPP

// em40_action_jump  0x339d80  (380 bytes)  from em40.cpp
// Enemy 40 jump action: steps 0 and 1 are the take-off and the flight
// (em40_action_jump00/10); step 2 lowers the enemy, restarts the motion
// when it ends and switches to the landing motion once grounded; step 3
// ends the action when the landing motion finishes.

class classOBJ_MODEL;

class classMOTION {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void motion_set(int no, unsigned int blend);
};

class classMOTION_SPLINE : public classMOTION {
public:
    unsigned char _pad_4[0x34 - 0x4];
    unsigned int mFlag;             // +0x34
    void frame_add_set(int frame, unsigned int blend);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x244 - 0x220];
    float m244;                     // +0x244
    float m248;                     // +0x248
    unsigned char _pad_24c[0x4c8 - 0x24c];
    signed char m4c8;               // +0x4c8
    unsigned char _pad_4c9[0x775 - 0x4c9];
    unsigned char m775;             // +0x775
    unsigned char _pad_776[0x7c7 - 0x776];
    unsigned char m7c7;             // +0x7c7
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
};

void em40_action_jump00(classEMNPC_EX *, classEM_CONTROLLER *);
void em40_action_jump10(classEMNPC_EX *, classEM_CONTROLLER *, int);
void Pos_set(classOBJ_MODEL *, float, float, float);
void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em40_action_jump(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->m775 = 1;
    pEm->m7c7 = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        em40_action_jump00(pEm, pCtrl);
        break;
    case 1:
        em40_action_jump10(pEm, pCtrl, 0);
        break;
    case 2:
        pEm->m244 -= 1.0f;
        Pos_set((classOBJ_MODEL *)pEm, 0.0f, pEm->m244, pEm->m248);
        if (pEm->mpMotion->end_check(0))
            pEm->mpMotion->frame_add_set(0, 0);
        if (pEm->m4c8 == 0) {
            pEm->mpMotion->motion_set(0x4010f, 64);
            pCtrl->mTask_rno1++;
        } else {
            pEm->mpMotion->mFlag |= 8;
        }
        break;
    case 3:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 4:
        break;
    }
}

#endif
