// Recovered from em30.cpp: em30_attack_dive at 0x396140, 264 bytes.
// State 0 advances m73b, clears pEm+0x71d, sets the 0x4b1f14 +8 byte, calls func_1b9b10(pEm,1,13), com_wep_ex_motion_set and requests frame 2633/blend 64. State 1 calls func_23e470(mpMotion,0), and when bit 23 is set runs Dir_move; then func_1b9920 and, on a nonzero second motion virtual, clears state+8.

#ifndef RECOVERED_EM30_ATTACK_DIVE_CPP
#define RECOVERED_EM30_ATTACK_DIVE_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x14 - 9];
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
    char pad0[0xb2];
    short mB2;
    char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x71d - 0x220];
    unsigned char m71d;
    char pad3[0x73b - 0x71e];
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1f14 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void func_1b9b10(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" void func_1b9920(classEMNPC_CORE *);

void em30_attack_dive(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->m71d = 0;
        DAT_004b1f14->m8 = 1;
        func_1b9b10(pEm, 1, 13);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2633, 64);
        break;
    case 1:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1f14->m14, 64);
        func_1b9920(pEm);
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1f14->m8 = 0;
        break;
    }
}

#endif
