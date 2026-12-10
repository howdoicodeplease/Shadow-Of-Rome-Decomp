// Recovered from em01.cpp: Em01_action_appeal at 0x1adcf0, 240 bytes.
// State 0 calls func_1b6e60, requests frame 2602/blend 64, calls func_22da80(pCtrl,0) and motion_adj_neck_dir(pEm,-1), sets pEm+0x750 = 1 and falls through. State 1 calls the second motion virtual, func_23e230, advances and calls func_253ba0; every exit ORs 1 into pEm+0x20.

#ifndef RECOVERED_EM01_ACTION_APPEAL_CPP
#define RECOVERED_EM01_ACTION_APPEAL_CPP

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
    char pad2[0x750 - 0x220];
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
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_22da80(classEM_CONTROLLER *, int);
extern "C" void func_253ba0(void *, void *);

void Em01_action_appeal(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_1b6e60(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2602, 64);
        func_22da80(pCtrl, 0);
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 1;
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1++;
            func_253ba0(pEm, pCtrl);
        }
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
}

#endif
