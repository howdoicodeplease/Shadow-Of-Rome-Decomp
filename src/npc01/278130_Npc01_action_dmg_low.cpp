// Recovered from npc01.cpp: Npc01_action_dmg_low at 0x278130, 208 bytes.
// State 0 requests frame 2566 with blend 64 and advances mTask_rno1; case 0 falls through into state 1, which calls the second motion virtual, requests frame 1280, sets mAction_end_flag and advances. Every exit ORs 2 into pNpc+0x30. The switch source order must be 0,1,2 with no break after case 0; the 2,1,0 orders reproduce the body but displace the dispatch chain.

#ifndef RECOVERED_NPC01_ACTION_DMG_LOW_CPP
#define RECOVERED_NPC01_ACTION_DMG_LOW_CPP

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

void Npc01_action_dmg_low(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        pNpc->mpMotion->frame_add_set(2566, 64);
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
