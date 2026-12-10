// Recovered from npc01.cpp: npc01_damage_swoon at 0x277770, 332 bytes.
// big10 clean C

// Recovered from npc01.cpp: npc01_damage_swoon at 0x277770, 336 bytes.
// npc01 swoons: it starts the swoon damage (kind 33) for 10 frames, waits
// for the damage to settle (or for an awake signal), then plays the get-up
// motion and resumes control.

#ifndef RECOVERED_NPC01_DAMAGE_SWOON_CPP
#define RECOVERED_NPC01_DAMAGE_SWOON_CPP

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
    char pad1[0x270 - 0x220];
    short mTimer0;                  // +0x270
    char pad2[0x48e - 0x272];
    signed char mHold_disable_flag; // +0x48e
    char pad3[0x4cd - 0x48f];
    signed char mMuteki_flag;       // +0x4cd
    char pad4[0x739 - 0x4ce];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char mEmnpc_rno2;      // +0x73a
    unsigned char mEmnpc_rno3;      // +0x73b
    char pad5[0x78a - 0x73c];
    signed char mAwake_flag;        // +0x78a
    char pad6[0xa00 - 0x78b];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
};
extern "C" void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);
extern "C" int com_damage_move(classEMNPC_EX *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void damage_quit(classEMNPC_EX *, int);
extern "C" void ctrl_resume(classEM_CONTROLLER *);
extern "C" void Em09_swoon_resume(classEMNPC_EX *, classEM_CONTROLLER *);

void npc01_damage_swoon(classEMNPC_EX *pNpc)
{
    classEM_CONTROLLER *pCtrl = pNpc->mpCtrl;

    switch (pNpc->mEmnpc_rno1) {
    case 0:
        Human_com_damage_set(pNpc, 33, pNpc->mEmnpc_rno3, pNpc->mTimer0, 6, 0);
        pNpc->mTimer0 = 10;
        pNpc->mEmnpc_rno1++;
    case 1:
        if (com_damage_move(pNpc)) {
            pNpc->mHold_disable_flag = 1;
            pNpc->mEmnpc_rno1++;
        }
        if (pNpc->mAwake_flag) {
            pNpc->mHold_disable_flag = 1;
            pNpc->mEmnpc_rno1 = 2;
            pNpc->mAwake_flag = 0;
        }
        break;
    case 2:
        pNpc->mpMotion->set(2606, 64);
        pNpc->mEmnpc_rno1++;
    case 3:
        if (pNpc->mpMotion->v1(0)) {
            frame_add_set(pNpc->mpMotion, 0, 0);
            pNpc->mHold_disable_flag = 0;
            pNpc->mMuteki_flag = 0;
            damage_quit(pNpc, 1);
            ctrl_resume(pCtrl);
            Em09_swoon_resume(pNpc, pCtrl);
        }
        break;
    }
}

#endif
