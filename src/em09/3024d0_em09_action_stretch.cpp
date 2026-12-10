// Recovered from em09.cpp: em09_action_stretch at 0x3024d0, 204 bytes.
// ORs 1 into pEm+0x20, sets pEm+0x775 = 1, then state 0 calls func_1b6f40 and requests frame 2769 with blend 64 before falling through into state 1. State 1 calls the second motion virtual, then func_23e230(mpMotion,0,0) and func_253ba0(pEm,pCtrl), and advances mTask_rno1.

#ifndef RECOVERED_EM09_ACTION_STRETCH_CPP
#define RECOVERED_EM09_ACTION_STRETCH_CPP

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
    char pad2[0x775 - 0x220];
    unsigned char m775;
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
};

extern "C" void func_1b6f40(void *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void em09_action_stretch(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
    pEm->m775 = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_1b6f40(pEm);
        pEm->mpMotion->frame_add_set(2769, 64);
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
