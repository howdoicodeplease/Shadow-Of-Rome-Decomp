// Recovered from npc11.cpp: npc11_dmg_low at 0x3d2410, 228 bytes.
// big10 clean C

// Recovered from npc11.cpp: npc11_dmg_low at 0x3d2410, 228 bytes.
// npc11 takes a light hit: plays the hit motion with the damage sound,
// then the recovery motion, ends the damage and resumes control.

#ifndef RECOVERED_NPC11_DMG_LOW_CPP
#define RECOVERED_NPC11_DMG_LOW_CPP

class classEM_CONTROLLER;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad1[0x4cd - 0x220];
    signed char mMuteki_flag;       // +0x4cd
    char pad2[0x739 - 0x4ce];
    unsigned char mEmnpc_rno1;      // +0x739
    char pad3[0xa00 - 0x73a];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
};
extern "C" void Call_dmg_se(classEMNPC_EX *, unsigned int, unsigned char);
extern "C" void damage_quit(classEMNPC_EX *, int);
extern "C" void ctrl_resume(classEM_CONTROLLER *);

void npc11_dmg_low(classEMNPC_EX *pNpc)
{
    classEM_CONTROLLER *pCtrl = pNpc->mpCtrl;

    switch (pNpc->mEmnpc_rno1) {
    case 0:
        pNpc->mpMotion->set(2566, 64);
        pNpc->mEmnpc_rno1++;
        Call_dmg_se(pNpc, 0x0500090d, 0);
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
