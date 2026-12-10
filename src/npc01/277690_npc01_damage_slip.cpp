// Recovered from npc01.cpp: npc01_damage_slip at 0x277690, 212 bytes.
// big10 clean C

// Recovered from npc01.cpp: npc01_damage_slip at 0x277690, 224 bytes.
// npc01 slips: it plays the slip motion untouchable, and when the motion
// ends it becomes vulnerable again and switches to routine 4.

#ifndef RECOVERED_NPC01_DAMAGE_SLIP_CPP
#define RECOVERED_NPC01_DAMAGE_SLIP_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
class classEMNPC_EX {
public:
    char pad0[0x30];
    unsigned long mCondition2;      // +0x30
    char pad1[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad2[0x4cd - 0x220];
    signed char mMuteki_flag;       // +0x4cd
    char pad3[0x730 - 0x4ce];
    signed char mAdj_off_flag;      // +0x730
    char pad4[0x738 - 0x731];
    unsigned char mEmnpc_rno0;      // +0x738
    unsigned char mEmnpc_rno1;      // +0x739
};
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);

void npc01_damage_slip(classEMNPC_EX *pNpc)
{
    pNpc->mAdj_off_flag |= 4;
    switch (pNpc->mEmnpc_rno1) {
    case 0:
        pNpc->mpMotion->set(2765, 64);
        pNpc->mEmnpc_rno1++;
        pNpc->mMuteki_flag = -1;
        pNpc->mCondition2 |= 1;
    case 1:
        if (pNpc->mpMotion->v1(0)) {
            pNpc->mMuteki_flag = 0;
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
