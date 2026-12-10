// Recovered from npc11.cpp: npc11_dmg_high at 0x3d22f0, 276 bytes.
// big10 clean C

// npc11_dmg_high at 0x3d22f0, 276 bytes.
// High hit on npc11: plays damage motion 2567 with its damage sound (and
// the extra hit sound when attribute bit 1 is set), then on motion end goes
// back to motion 1280, drops invincibility and resumes its controller.

#ifndef RECOVERED_NPC11_DMG_HIGH_CPP
#define RECOVERED_NPC11_DMG_HIGH_CPP

class classEM_CONTROLLER;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
class classEMNPC_EX {
public:
    char pad0[0x90];
    float mPos[4];                  // +0x90
    char pad0a[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad1[0x460 - 0x220];
    unsigned long mAttr;            // +0x460
    char pad1a[0x4cd - 0x468];
    signed char mMuteki_flag;       // +0x4cd
    char pad2[0x739 - 0x4ce];
    unsigned char mEmnpc_rno1;      // +0x739
    char pad3[0xa00 - 0x73a];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
};
extern "C" void Call_dmg_se(classEMNPC_EX *, unsigned int, unsigned char);
extern "C" void damage_quit(classEMNPC_EX *, int);
extern "C" void ctrl_resume(classEM_CONTROLLER *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void npc11_dmg_high(classEMNPC_EX *pNpc)
{
    classEM_CONTROLLER *pCtrl = pNpc->mpCtrl;

    switch (pNpc->mEmnpc_rno1) {
    case 0:
        pNpc->mpMotion->set(2567, 64);
        pNpc->mEmnpc_rno1++;
        Call_dmg_se(pNpc, 0x0900090d, 0);
        if (pNpc->mAttr & 2) {
            se_call(0x1490b00, (unsigned int)pNpc, pNpc->mPos, 0, 0, 0);
        }
    case 1:
        if (pNpc->mpMotion->v1(0)) {
            pNpc->mpMotion->set(1280, 64);
            pNpc->mMuteki_flag = 0;
            damage_quit(pNpc, 1);
            ctrl_resume(pCtrl);
            pNpc->mEmnpc_rno1++;
        }
        break;
    case 2:
        break;
    }
}

#endif
