// Recovered from em4c.cpp: em4c_action_jump_turn at 0x3c9510, 472 bytes.
// big10 clean C

// Recovered from em4c.cpp: em4c_action_jump_turn at 0x3c9510, 472 bytes.
// em4c jumps and turns half round: it leaps with upward speed 10 (falling
// by 1 a frame) and turns 128 a frame toward a random side until it has
// turned 2048; when it lands (or the motion ends) the action ends.

#ifndef RECOVERED_EM4C_ACTION_JUMP_TURN_CPP
#define RECOVERED_EM4C_ACTION_JUMP_TURN_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad0b[0xb2 - 0x28];
    short mDir_y;                   // +0xb2
    char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad2[0x244 - 0x220];
    float mSpd_y;                   // +0x244
    char pad2b[0x270 - 0x248];
    short mTimer0;                  // +0x270
    char pad3[0x4c8 - 0x272];
    signed char mJump_flag;         // +0x4c8
    char pad4[0x674 - 0x4c9];
    float mCom_damage_spd_y;        // +0x674
    char pad5[0x775 - 0x678];
    signed char mHead_move_mask_flag; // +0x775
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
};

extern unsigned int DAT_004ec270;

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void Pos_set(classEMNPC_EX *, float, float, float);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em4c_action_jump_turn(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->mHead_move_mask_flag = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->set(2581, 64);
        thread_mask(pCtrl, 0);
        pEm->mJump_flag = 1;
        pEm->mSpd_y = 10.0f;
        pEm->mTimer0 = 2048;
        pCtrl->mTask_rno1++;
        pCtrl->mTask_rno2 = RAND() & 1;
    case 1:
        if (!pEm->mJump_flag) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1 = 3;
            Human_action_end(pEm, pCtrl);
            break;
        }
        Pos_set(pEm, 0.0f, pEm->mSpd_y, 0.0f);
        pEm->mCom_damage_spd_y = pEm->mSpd_y -= 1.0f;
        if (pEm->mTimer0 > 0) {
            pEm->mDir_y += (short)(pCtrl->mTask_rno2 ? 128 : -128);
            pEm->mTimer0 -= 128;
        }
        break;
    case 2:
        if (pEm->mpMotion->v1(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1 = 3;
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    pEm->mCondition |= 1;
}

#endif
