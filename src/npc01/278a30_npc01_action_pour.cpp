// Recovered from npc01.cpp: npc01_action_pour at 0x278a30, 196 bytes.
// Pour: state 0 plays frame 2680/64 and advances; state 1 calls func_23e230 and func_253ba0 then advances; no tail OR.

#ifndef RECOVERED_NPC01_ACTION_POUR_CPP
#define RECOVERED_NPC01_ACTION_POUR_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
};
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void npc01_action_pour(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        pNpc->mpMotion->frame_add_set(2680, 64);
        pCtrl->mTask_rno1++;
    case 1:
        if (pNpc->mpMotion->v1(0) != 0) {
            func_23e230(pNpc->mpMotion, 0, 0);
            func_253ba0(pNpc, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        break;
    }
}

#endif
