// Recovered from emf6.cpp: emf6_attack_left_low_kick at 0x3ae5a0, 368 bytes.
// Left-low kick: case 0 plays frame 2613/64; case 1 optionally stores m738=2817 and state+9=43 when m71d bit 4 is set and func_23e530 returns 38, skipping the tail OR.

#ifndef RECOVERED_EMF6_ATTACK_LEFT_LOW_KICK_CPP
#define RECOVERED_EMF6_ATTACK_LEFT_LOW_KICK_CPP

// Recovered from emf6.cpp: emf6_attack_left_low_kick at 0x3ae130, 304 bytes.
// Roll-kick sibling of em31_attack_hedge_thrust: com_attack_param_init(pEm,0,2), Dir_move when bit 23 is clear, only m8 cleared; GAME_STATE pad corrected so m14 is at 0x14.

#ifndef RECOVERED_EMF6_ATTACK_ROLL_KICK_CPP
#define RECOVERED_EMF6_ATTACK_ROLL_KICK_CPP

// Recovered from em31.cpp: emf6_attack_left_low_kick at 0x3a94a0, 2613 bytes.
// State 0 advances m73b, clears pEm+0x71d, sets state+8=1, calls func_1b9b10(pEm,1,2), com_wep_ex_motion_set and requests frame 2613/blend 64, then ORs 0x80000000 into pEm+0x20 and breaks. State 1 tests func_23e470 bit 23, runs Dir_move, func_1b9920, clears state+8/+13/+12 on a nonzero second virtual, then ORs 0x40000000.

#ifndef RECOVERED_EM31_ATTACK_HEDGE_THRUST_CPP
#define RECOVERED_EM31_ATTACK_HEDGE_THRUST_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0xc - 0xa];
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

extern GAME_STATE *DAT_004b1f58 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void func_1b9b10(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" void func_1b9920(classEMNPC_CORE *);
extern "C" int func_23e530(classMOTION_SPLINE *, int);

void emf6_attack_left_low_kick(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->m71d = 0;
        DAT_004b1f58->m8 = 1;
        func_1b9b10(pEm, 0, 2);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2613, 64);
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        break;
    case 1:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) == 0)
            Dir_move(&pEm->mB2, DAT_004b1f58->m14, 64);
        func_1b9920(pEm);
        if ((pEm->m71d & 0x10) != 0) {
            if (func_23e530(pEm->mpMotion, 0) == 38) {
                *(int *)((char *)pEm + 0x738) = 2817;
                DAT_004b1f58->m9 = 43;
                break;
            }
        }
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1f58->m8 = 0;
        }
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x40000000ULL;
        break;
    }
}

#endif

#endif

#endif
