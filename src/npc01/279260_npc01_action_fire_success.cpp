// Recovered from npc01.cpp: npc01_action_fire_success at 0x279260, 308 bytes.
// big10 clean C

#ifndef RECOVERED_NPC01_ACTION_FIRE_SUCCESS_CPP
#define RECOVERED_NPC01_ACTION_FIRE_SUCCESS_CPP

// Recovered from npc01.cpp: npc01_action_fire_success at 0x279260, 320 bytes.
// npc01 plays the fire-success motion; at frame 340 it lights its torch flag
// (sound 0x550c00), at frame 360 it clears it again, and when the motion ends it
// finishes the action.

#ifndef RECOVERED_npc01_action_fire_success_CPP
#define RECOVERED_npc01_action_fire_success_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_EX {
public:
    char pad0[0x90];
    float mPos[4];                  // +0x90
    char pad1[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad2[0x320 - 0x220];
    unsigned int m320;              // +0x320
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
};
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);

void npc01_action_fire_success(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        pNpc->mpMotion->frame_add_set(2576, 64);
        pCtrl->mTask_rno1++;
    case 1:
        switch (frame_no_get(pNpc->mpMotion, 0)) {
        case 340:
            pNpc->m320 |= 1;
            se_call(0x550c00, pNpc, pNpc->mPos, 0, 0, 0);
            break;
        case 360:
            pNpc->m320 &= ~1;
            break;
        }
        if (pNpc->mpMotion->v1(0) != 0) {
            func_23e230(pNpc->mpMotion, 0, 0);
            pCtrl->mTask_rno1++;
            func_253ba0(pNpc, pCtrl);
        }
        break;
    case 2:
        break;
    }
}

#endif

#endif
