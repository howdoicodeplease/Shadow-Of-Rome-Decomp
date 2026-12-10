// Recovered from em4c.cpp: em4c_action_pick_body at 0x3c97d0, 224 bytes.
// Identical body to em4c_action_watch_out (0x3c96f0) with the state-0 frame changed from 2569 to 2568; the two retail functions differ by exactly that immediate.

#ifndef RECOVERED_EM4C_ACTION_PICK_BODY_CPP
#define RECOVERED_EM4C_ACTION_PICK_BODY_CPP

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

void em4c_action_pick_body(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    pEm->m775 = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_1b6e60(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2568, 64);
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
