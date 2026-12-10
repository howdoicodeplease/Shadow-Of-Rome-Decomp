// Recovered from em09.cpp: em09_action_standup_chair at 0x3020c0, 228 bytes.
// Stand up from chair: OR 1 into +0x20, m4cd=1, m730|=6 at entry; state 0 calls com_wep_motion_set, plays frame 1482/64, masks the thread and sets state 1; state 1 advances after the motion.

#ifndef RECOVERED_EM09_ACTION_STANDUP_CHAIR_CPP
#define RECOVERED_EM09_ACTION_STANDUP_CHAIR_CPP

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
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x4cd - 0x220];
    unsigned char m4cd;
    char pad3[0x730 - 0x4ce];
    signed char m730;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
};
extern "C" void com_wep_motion_set(void *);
extern "C" void thread_mask(void *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void em09_action_standup_chair(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
    pEm->m4cd = 1;
    pEm->m730 |= 6;
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_motion_set(pEm);
        pEm->mpMotion->frame_add_set(1482, 64);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1 = 1;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
