// Recovered from em05.cpp: em05_action_sleep_wake at 0x2f2eb0, 380 bytes.
// big10 clean C

// Recovered from em05.cpp: em05_action_sleep_wake at 0x2f2eb0, 380 bytes.
// em05 wakes up: picks the wake motion from the sleep pose it is in
// (motions 239/240 have their own), then plays the stand-up motion and ends
// the action when that motion ends.

#ifndef RECOVERED_EM05_ACTION_SLEEP_WAKE_CPP
#define RECOVERED_EM05_ACTION_SLEEP_WAKE_CPP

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
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x750 - 0x220];
    short m750;
};
extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" void thread_mask(void *, int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void em05_action_sleep_wake(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->m20 |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 0;
        thread_mask(pCtrl, 0);
        switch (motion_no_get(pEm->mpMotion, 0)) {
        case 239:
        case 240:
            pEm->mpMotion->frame_add_set(2682, 64);
            break;
        default:
            pEm->mpMotion->frame_add_set(2679, 64);
            break;
        }
        pCtrl->mTask_rno1 = 1;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->mpMotion->frame_add_set(1405, 64);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
