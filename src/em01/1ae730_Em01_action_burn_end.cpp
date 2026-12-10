// Recovered from em01.cpp: Em01_action_burn_end at 0x1ae730, 224 bytes.
// Cloned from em00_action_burn_end (0x19fee0); same body and constants, only the function name differs.

#ifndef RECOVERED_EM01_ACTION_BURN_END_CPP
#define RECOVERED_EM01_ACTION_BURN_END_CPP

// Recovered from em00.cpp: Em01_action_burn_end at 0x19fee0, 224 bytes.
// State 0 calls func_1b6e60(pEm,0,0), requests frame 2728/blend 64, calls motion_adj_neck_dir(pEm,-1), clears pEm+0x750 and falls through into state 1. State 1 calls the second motion virtual, func_23e230, advances the state and calls func_253ba0; every exit ORs 1 into pEm+0x20. This is the em4c watch_out body without the pEm+0x775 store.

#ifndef RECOVERED_EM00_ACTION_BURN_END_CPP
#define RECOVERED_EM00_ACTION_BURN_END_CPP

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
extern "C" void func_253ba0(void *, void *);

void Em01_action_burn_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_1b6e60(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2728, 64);
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 0;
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

#endif
