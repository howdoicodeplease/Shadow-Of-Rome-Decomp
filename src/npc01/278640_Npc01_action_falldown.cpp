// Recovered from npc01.cpp: Npc01_action_falldown at 0x278640, 248 bytes.
// big10 clean C

// Recovered from npc01.cpp: Npc01_action_falldown at 0x278640, 248 bytes.
// npc01 falls over: plays the fall motion with its sound, then switches to
// routine 4 when the motion ends.

#ifndef RECOVERED_NPC01_ACTION_FALLDOWN_CPP
#define RECOVERED_NPC01_ACTION_FALLDOWN_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
struct NPC01_FREE {
    char pad0[4];
    signed char m4;                 // +0x4
};
class classEMNPC_EX {
public:
    unsigned char mBe_flag;
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    char pad0[0x30 - 3];
    unsigned long mCondition2;      // +0x30
    char pad1[0x90 - 0x38];
    float mPos[4];                  // +0x90
    char pad2[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad3[0x730 - 0x220];
    signed char mAdj_off_flag;      // +0x730
    char pad4[0x738 - 0x731];
    unsigned char mEmnpc_rno0;      // +0x738
    char pad5[0x750 - 0x739];
    short mNeck_adj_flag;           // +0x750
    char pad6[0x9a0 - 0x752];
    NPC01_FREE mFree;               // +0x9a0
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;       // +0x631
    char pad1[0x698 - 0x632];
    signed char mAction_end_flag;   // +0x698
};
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void se_call_setid_com(unsigned int, classEMNPC_EX *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void Npc01_action_falldown(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    pNpc->mAdj_off_flag |= 4;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pNpc->mpMotion->set(0xf0a26, 64);
        se_call_setid_com(0x4010a0d, pNpc, pNpc->mGroup, pNpc->mId, pNpc->mPos, 0, 0, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pNpc->mpMotion->v1(0)) {
            frame_add_set(pNpc->mpMotion, 0, 0);
            *(unsigned int *)&pNpc->mEmnpc_rno0 = 4;
        }
        break;
    case 2:
        break;
    }
    pNpc->mCondition2 |= 2;
}

#endif
