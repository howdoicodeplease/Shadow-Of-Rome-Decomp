// Recovered from em00.cpp: Em00_action_caution at 0x1a09d0, 300 bytes.
// Action caution: a nonzero m4ca calls func_253ba0 and returns before the tail; state 0 runs com_wep(0,0), picks frame 2600 (work+0x39==0) or 2601 with blend 80, motion_adj_neck_dir(-1) and advances; state 1 on motion end runs func_23e230(0,0), advances and calls func_253ba0; tail ORs 1 into m20.

#ifndef RECOVERED_EM00_ACTION_CAUTION_CPP
#define RECOVERED_EM00_ACTION_CAUTION_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classWORK {
public:
    char pad0[0x39];
    unsigned char m39;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0xb54 - 0x632];
    classWORK *mB54;
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x4ca - 0x220];
    signed char m4ca;
};
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

void Em00_action_caution(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pEm->m4ca != 0) {
        func_253ba0(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set(pEm, 0, 0);
        if (pCtrl->mB54->m39 == 0)
            pEm->mpMotion->frame_add_set(2600, 80);
        else
            pEm->mpMotion->frame_add_set(2601, 80);
        motion_adj_neck_dir(pEm, -1);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1++;
            func_253ba0(pEm, pCtrl);
        }
        break;
    }
    pEm->m20 |= 1;
}

#endif
