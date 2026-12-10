// Recovered from em09.cpp: em09_action_look_around at 0x302c40, 228 bytes.
// Look around: OR 1 and m775=1 at entry; state 0 applies neck -1, clears m750 before com_wep_motion_set and plays frame 2756/64; state 1 plays 2560/64 and calls func_253ba0.

#ifndef RECOVERED_EM09_ACTION_LOOK_AROUND_CPP
#define RECOVERED_EM09_ACTION_LOOK_AROUND_CPP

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
extern "C" void motion_adj_neck_dir(void *, int);
extern "C" void com_wep_motion_set(void *);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void em09_action_look_around(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
    pEm->m775 = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 0;
        com_wep_motion_set(pEm);
        pEm->mpMotion->frame_add_set(2756, 64);
        pCtrl->mTask_rno1 = 1;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->mpMotion->frame_add_set(2560, 64);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif
