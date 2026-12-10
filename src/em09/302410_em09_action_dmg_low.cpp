// Recovered from em09.cpp: em09_action_dmg_low at 0x302410, 180 bytes.
// families.py template port + hand fix

#ifndef RECOVERED_EM09_ACTION_DMG_LOW_CPP
#define RECOVERED_EM09_ACTION_DMG_LOW_CPP

// Sibling clone of em09_action_dmg_middle (0x302350) onto em09_action_dmg_low (0x302410) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from em09.cpp: em09_action_dmg_low at 0x302350, 180 bytes.
// pointer local to the 0x9a0 struct

// Recovered from em09.cpp: em09_action_dmg_low at 0x302350, 180 bytes.
// State 0 sets a middle damage and falls into state 1, which plays frame
// 2560/64 once com_damage_move reports the damage motion done.

#ifndef RECOVERED_EM09_ACTION_DMG_MIDDLE_CPP
#define RECOVERED_EM09_ACTION_DMG_MIDDLE_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
struct EM_DMG_INFO {
    char m0;
    char m1;
    signed char m2;
};
class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
    char pad1[0x738 - 0x220];
    unsigned int m738;
    char pad2[0x9a0 - 0x73c];
    EM_DMG_INFO mDmg;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
};
extern "C" void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);
extern "C" int com_damage_move(classEMNPC_EX *);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void em09_action_dmg_low(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    EM_DMG_INFO *pDmg = &pEm->mDmg;
    switch (pCtrl->mTask_rno1) {
    case 0:
        Human_com_damage_set(pEm, 0, pDmg->m2, 0, 6, 0);
        pEm->m738 = 0;
        pCtrl->mTask_rno1++;
    case 1:
        if (com_damage_move(pEm) != 0) {
            pEm->mpMotion->frame_add_set(2560, 64);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif

#endif
