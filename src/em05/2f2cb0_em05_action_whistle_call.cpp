// Recovered from em05.cpp: em05_action_whistle_call at 0x2f2cb0, 228 bytes.
// Whistle call: ORs 1 into m20 then a 2-state task; state 0 runs motion_adj_neck_dir(-1), clears m750, thread_mask, com_wep(4,41), frame 2795/64 and sets state 1; state 1 on motion end runs func_23e230(128,0)/func_253ba0 and advances.

#ifndef RECOVERED_EM05_ACTION_WHISTLE_CALL_CPP
#define RECOVERED_EM05_ACTION_WHISTLE_CALL_CPP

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
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void em05_action_whistle_call(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->m20 |= 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 0;
        thread_mask(pCtrl, 0);
        com_wep_ex_motion_set(pEm, 4, 41);
        pEm->mpMotion->frame_add_set(2795, 64);
        pCtrl->mTask_rno1 = 1;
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
