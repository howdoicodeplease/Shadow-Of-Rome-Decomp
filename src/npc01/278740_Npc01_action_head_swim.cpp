// Recovered from npc01.cpp: Npc01_action_head_swim at 0x278740, 272 bytes.
// Action head swim: a local HEAD_SWIM pointer at pNpc+0x9a0 is hoisted; state 0 plays frame 0x000f0a25 (or 0xa24 when +4 is zero) with blend 64 and advances; state 1 on motion end runs func_23e230/func_253ba0 and advances; state 2 falls to the tail; tail ORs 2 into pNpc+0x30.

#ifndef RECOVERED_NPC01_ACTION_HEAD_SWIM_CPP
#define RECOVERED_NPC01_ACTION_HEAD_SWIM_CPP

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
struct HEAD_SWIM {
    char pad0[4];
    signed char m4;
};
class classEMNPC_EX {
public:
    char pad0[0x30];
    unsigned long long m30;
    char pad1[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x9a0 - 0x220];
    HEAD_SWIM m9a0;
};
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void Npc01_action_head_swim(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    HEAD_SWIM *h = &pNpc->m9a0;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (h->m4 != 0)
            pNpc->mpMotion->frame_add_set(0xf0a25, 64);
        else
            pNpc->mpMotion->frame_add_set(0xf0a24, 64);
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
    *(unsigned long long *)((char *)pNpc + 0x30) |= 2;
}

#endif
