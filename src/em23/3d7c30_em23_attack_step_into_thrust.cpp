// Recovered from em23.cpp: em23_attack_step_into_thrust at 0x3d7c30, 328 bytes.
// Identical body to em23_attack_invite_counter (0x3d7510) with func_1b9b10's third argument changed from 6 to 4 and the state-0 frame from 1381 to 2640; the two retail functions differ by exactly those immediates.

#ifndef RECOVERED_EM23_ATTACK_STEP_INTO_THRUST_CPP
#define RECOVERED_EM23_ATTACK_STEP_INTO_THRUST_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x14 - 9];
    short m14;
    char pad2[0x24 - 0x16];
    unsigned char m24;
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

extern GAME_STATE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void func_1b9b10(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" void func_1b9920(classEMNPC_CORE *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

void em23_attack_step_into_thrust(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->m71d = 0;
        DAT_004b1fe4->m8 = 1;
        func_1b9b10(pEm, 1, 4);
        com_wep_ex_motion_set(pEm, 4, 189);
        pEm->mpMotion->frame_add_set(2640, 64);
        func_23e230(pEm->mpMotion, DAT_004b1fe4->m24 ? 384 : 256, 0);
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
    case 1:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1fe4->m14, 48);
        func_1b9920(pEm);
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1fe4->m8 = 0;
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x40000000ULL;
        break;
    }
}

#endif
