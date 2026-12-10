// Recovered from em49.cpp: em49_action_sit_wait at 0x3cba30, 376 bytes.
// big10 clean C

// Recovered from em49.cpp: em49_action_sit_wait at 0x3cba30, 376 bytes.
// em49 (the dog) sits and waits: unless it is already sitting it plays the
// sit-down motion, then the sitting loop, and makes a sound every 20 frames.

#ifndef RECOVERED_EM49_ACTION_SIT_WAIT_CPP
#define RECOVERED_EM49_ACTION_SIT_WAIT_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad0b[0x90 - 0x28];
    float mPos[4];                  // +0x90
    char pad1[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;
    char pad1b[0x270 - 0x220];
    short mTimer0;                  // +0x270
    char pad2[0x750 - 0x272];
    short m750;
    char pad3[0x775 - 0x752];
    unsigned char m775;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
};
extern "C" void func_1b6e60(void *, int, int);
extern "C" void motion_adj_neck_dir(void *, int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);

void em49_action_sit_wait(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->m775 = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (motion_no_get(pEm->mpMotion, 0) == 1) {
            pCtrl->mTask_rno1 = 2;
            break;
        }
        func_1b6e60(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2562, 64);
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 0;
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_1b6e60(pEm, 0, 0);
            pEm->mpMotion->frame_add_set(2561, 64);
            pCtrl->mTask_rno1++;
            pEm->mTimer0 = 20;
        }
        break;
    case 2:
        if (--pEm->mTimer0 == 0) {
            se_call(0x1249090a, pEm, pEm->mPos, 0, 0, 0);
            pEm->mTimer0 = 20;
        }
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
}

#endif
