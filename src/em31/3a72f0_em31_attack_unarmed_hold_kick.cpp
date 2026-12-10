// Recovered from em31.cpp: em31_attack_unarmed_hold_kick at 0x3a72f0, 336 bytes.
// Hold-kick sibling of em31_attack_unarmed_flying_knee: frame 2634/64 followed by func_23e230(motion,224,0).

#ifndef RECOVERED_EM31_ATTACK_UNARMED_HOLD_KICK_CPP
#define RECOVERED_EM31_ATTACK_UNARMED_HOLD_KICK_CPP

// Recovered from em31.cpp: em31_attack_unarmed_hold_kick at 0x3a71b0, 320 bytes.
// Flying-knee sibling of em31_attack_hedge_thrust: com_attack_param_init(pEm,0,2), com_wep_ex_motion_set(pEm,1,0), Dir_move when bit 23 is set, clears m8/m13/m12; GAME_STATE m14 pad corrected.

#ifndef RECOVERED_EM31_ATTACK_UNARMED_FLYING_KNEE_CPP
#define RECOVERED_EM31_ATTACK_UNARMED_FLYING_KNEE_CPP

// Recovered from em31.cpp: em31_attack_unarmed_hold_kick at 0x3a94a0, 312 bytes.
// State 0 advances m73b, clears pEm+0x71d, sets state+8=1, calls func_1b9b10(pEm,1,2), com_wep_ex_motion_set and requests frame 2634/blend 64, then ORs 0x80000000 into pEm+0x20 and breaks. State 1 tests func_23e470 bit 23, runs Dir_move, func_1b9920, clears state+8/+13/+12 on a nonzero second virtual, then ORs 0x40000000.

#ifndef RECOVERED_EM31_ATTACK_HEDGE_THRUST_CPP
#define RECOVERED_EM31_ATTACK_HEDGE_THRUST_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0xc - 9];
    unsigned char m12;
    unsigned char m13;
    char pad2[0x14 - 0xe];
    short m14;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classEMNPC_CORE {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x71d - 0x220];
    unsigned char m71d;
    char pad4[0x73b - 0x71e];
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void func_1b9b10(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" void func_1b9920(classEMNPC_CORE *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

void em31_attack_unarmed_hold_kick(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->m71d = 0;
        DAT_004b1f4c->m8 = 1;
        func_1b9b10(pEm, 0, 2);
        com_wep_ex_motion_set(pEm, 1, 0);
        pEm->mpMotion->frame_add_set(2634, 64);
        func_23e230(pEm->mpMotion, 224, 0);
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        break;
    case 1:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
        func_1b9920(pEm);
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1f4c->m8 = 0;
            DAT_004b1f4c->m13 = 0;
            DAT_004b1f4c->m12 = 0;
        }
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x40000000ULL;
        break;
    }
}

#endif

#endif

#endif
