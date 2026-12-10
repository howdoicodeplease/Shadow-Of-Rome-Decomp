// Recovered from em23.cpp: em23_attack_double_kick at 0x3d69b0, 640 bytes.
// Double kick: state 0 sets m8, func_1b9b10(0,1), com_wep(4,189), frame 2643/64, func_23e230(384/256) and ORs 0x80000000; state 1 runs Dir_move blend 96, func_1b9920 and, on frame 55 with m71d bit 4, advances and plays frame 2632/64 with func_23e230 and Dir_move blend 4096 before OR 0x80000000; state 2 repeats the Dir_move/func_1b9920/clear/OR-0x40000000 tail.

#ifndef RECOVERED_EM23_ATTACK_DOUBLE_KICK_CPP
#define RECOVERED_EM23_ATTACK_DOUBLE_KICK_CPP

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
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void Dir_move(short *, short, short);
extern "C" void func_1b9920(classEMNPC_CORE *);

void em23_attack_double_kick(classEMNPC_CORE *pEm)
{
    unsigned char *p = (unsigned char *)pEm;
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (p[0x73b]) {
    case 0:
        p[0x73b]++;
        p[0x71d] = 0;
        DAT_004b1fe4->m8 = 1;
        func_1b9b10(pEm, 0, 1);
        com_wep_ex_motion_set(pEm, 4, 189);
        pEm->mpMotion->frame_add_set(2643, 64);
        func_23e230(pEm->mpMotion, DAT_004b1fe4->m24 ? 384 : 256, 0);
        *(unsigned long long *)(p + 0x20) |= 0x80000000ULL;
    case 1:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1fe4->m14, 96);
        func_1b9920(pEm);
        if (frame_no_get(pEm->mpMotion, 0) == 55 && (pEm->m71d & 0x10) != 0) {
            p[0x73b]++;
            p[0x71d] = 0;
            func_1b9b10(pEm, 0, 0);
            com_wep_ex_motion_set(pEm, 4, 189);
            pEm->mpMotion->frame_add_set(2632, 64);
            func_23e230(pEm->mpMotion, DAT_004b1fe4->m24 ? 384 : 256, 0);
            Dir_move(&pEm->mB2, DAT_004b1fe4->m14, 4096);
            *(unsigned long long *)(p + 0x20) |= 0x80000000ULL;
        }
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1fe4->m8 = 0;
        *(unsigned long long *)(p + 0x20) |= 0x40000000ULL;
        break;
    case 2:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1fe4->m14, 96);
        func_1b9920(pEm);
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1fe4->m8 = 0;
        *(unsigned long long *)(p + 0x20) |= 0x40000000ULL;
        break;
    default:
        goto done;
    }
done:;
}

#endif
