// Recovered from em05.cpp: em05_action_beckon_call at 0x2f2da0, 268 bytes.
// big10 clean C

// Recovered from em05.cpp: em05_action_beckon_call at 0x2f2da0, 268 bytes.
// Beckon call: like em05_action_whistle_call, with the beckon motion
// (0x3f0aea) and its sound; the action ends when the motion ends.

#ifndef RECOVERED_EM05_ACTION_BECKON_CALL_CPP
#define RECOVERED_EM05_ACTION_BECKON_CALL_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x90 - 0x28];
    float mPos[4];                  // +0x90
    char pad1b[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x750 - 0x220];
    short m750;
};
extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" void thread_mask(void *, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void em05_action_beckon_call(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->m20 |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        motion_adj_neck_dir(pEm, -1);
        thread_mask(pCtrl, 0);
        pEm->m750 = 0;
        com_wep_ex_motion_set(pEm, 4, 41);
        pEm->mpMotion->frame_add_set(0x3f0aea, 64);
        pCtrl->mTask_rno1 = 1;
        se_call(0x2c05090a, pEm, pEm->mPos, 0, 0, 0);
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 128, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
