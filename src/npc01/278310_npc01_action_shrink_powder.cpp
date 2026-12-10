// Recovered from npc01.cpp: npc01_action_shrink_powder at 0x278310, 208 bytes.
// Identical body to Npc01_action_dmg_low (0x278130) with the case-0 frame changed from 2566 to 2601. The two retail functions differ by exactly that one immediate.

#ifndef RECOVERED_NPC01_ACTION_SHRINK_POWDER_CPP
#define RECOVERED_NPC01_ACTION_SHRINK_POWDER_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classEMNPC_EX {
public:
    char pad0[0x30];
    unsigned long long m30;
    char pad1[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x698 - 0x632];
    signed char mAction_end_flag;
};

void npc01_action_shrink_powder(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        pNpc->mpMotion->frame_add_set(2601, 64);
        pCtrl->mTask_rno1++;
    case 1:
        if (pNpc->mpMotion->v1(0) != 0) {
            pNpc->mpMotion->frame_add_set(1280, 64);
            pCtrl->mAction_end_flag = 1;
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        break;
    }
    *(unsigned long long *)((char *)pNpc + 0x30) |= 2;
}

#endif
