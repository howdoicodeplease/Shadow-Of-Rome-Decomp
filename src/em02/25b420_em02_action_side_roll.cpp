// Recovered from em02.cpp: em02_action_side_roll at 0x25b420, 440 bytes.
// big10 clean C

// Recovered from em02.cpp: em02_action_side_roll at 0x25b420, 440 bytes.
// em02 rolls sideways: the task parameter picks left or right, or (value 2)
// rolls away from the side its target is facing; it keeps turning toward the
// target while rolling and ends the action when the motion ends.

#ifndef RECOVERED_EM02_ACTION_SIDE_ROLL_CPP
#define RECOVERED_EM02_ACTION_SIDE_ROLL_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
struct EMC_TASK_PARAM {
    char pad0[0x39];
    unsigned char m39;              // +0x39
};
class classWORK_CORE {
public:
    char pad0[0x90];
    float mPos[4];                  // +0x90
    char pad1[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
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
    char pad2[0x4c9 - 0x220];
    signed char mGuard_flag;        // +0x4c9
    char pad3[0x4f5 - 0x4ca];
    signed char mWaist_dir_ctrl_flag; // +0x4f5
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;       // +0x631
    char pad1[0x69c - 0x632];
    classWORK_CORE *mpCharacter_target; // +0x69c
    char pad2[0xb54 - 0x6a0];
    EMC_TASK_PARAM *mpCurrent_param; // +0xb54
};

extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" int Dir_get(float, float, float, float);
extern "C" int Dir_ck(short, short, int);
extern "C" int Dir_move(short *, short, short);

void em02_action_side_roll(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classWORK_CORE *pTgt = pCtrl->mpCharacter_target;
    int mot = 0;

    pEm->mCondition |= 2;
    pEm->mGuard_flag = 0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        switch (pCtrl->mpCurrent_param->m39) {
        case 0:
            mot = 15;
            break;
        case 1:
            mot = 14;
            break;
        case 2:
            pTgt = pCtrl->mpCharacter_target;
            mot = 14;
            if (pTgt) {
                if ((short)Dir_ck(pTgt->mDir_y,
                                  ((short)Dir_get(pEm->mPos[0], pEm->mPos[2], pTgt->mPos[0], pTgt->mPos[2]) + 2048) & 0xfff,
                                  8) <= 0) {
                    mot = 14;
                } else {
                    mot = 15;
                }
            }
            break;
        }
        pEm->mpMotion->set(mot | 0xa00, 64);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0)) {
            Human_action_end(pEm, pCtrl);
            frame_add_set(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        break;
    }
    if (pTgt) {
        pEm->mWaist_dir_ctrl_flag = 1;
        Dir_move(&pEm->mDir_y, (short)Dir_get(pEm->mPos[0], pEm->mPos[2], pTgt->mPos[0], pTgt->mPos[2]), 128);
    }
}

#endif
