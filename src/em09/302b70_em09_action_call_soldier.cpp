// Recovered from em09.cpp: em09_action_call_soldier at 0x302b70, 204 bytes.
// Identical body to em09_action_stretch (0x3024d0) with the state-0 frame changed from 2769 to 2757; the two retail functions differ by exactly that immediate.

#ifndef RECOVERED_EM09_ACTION_CALL_SOLDIER_CPP
#define RECOVERED_EM09_ACTION_CALL_SOLDIER_CPP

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

void em09_action_call_soldier(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
    pEm->m775 = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_1b6f40(pEm);
        pEm->mpMotion->frame_add_set(2757, 64);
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
