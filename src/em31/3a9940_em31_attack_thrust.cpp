// Recovered from em31.cpp: em31_attack_thrust at 0x3a9940, 728 bytes.
// Thrust: state 0 advances, clears m71d, sets m8, func_1b9b10(1,10), com_wep(0,0), frame 2625/64 and ORs 0x80000000; state 1 Dir_move on bit 23, func_1b9920, then on bit 18 with m71d bit 4 advances, clears m71d, com_wep and plays frame 66/64, else clears m8 on motion end and ORs 0x40000000; state 2 Dir_move then on motion end advances with func_1b9b10(1,11), com_wep and frame 67/64, ORs 0x40000000; state 3 Dir_move, func_1b9920, then on motion end clears m8/m13/m12 and ORs 0x40000000.

#ifndef RECOVERED_EM31_ATTACK_THRUST_CPP
#define RECOVERED_EM31_ATTACK_THRUST_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0xc - 0x9];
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
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);
extern "C" void func_1b9920(classEMNPC_CORE *);

void em31_attack_thrust(classEMNPC_CORE *pEm)
{
    unsigned char *p = (unsigned char *)pEm;
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->m71d = 0;
        DAT_004b1f4c->m8 = 1;
        func_1b9b10(pEm, 1, 10);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2625, 64);
        *(unsigned long long *)(p + 0x20) |= 0x80000000ULL;
        break;
    case 1:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
        func_1b9920(pEm);
        if ((func_23e470(pEm->mpMotion, 0) & 0x40000) != 0
            && (pEm->m71d & 0x10) != 0) {
            pEm->m73b++;
            pEm->m71d = 0;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_add_set(66, 64);
            break;
        }
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1f4c->m8 = 0;
        *(unsigned long long *)(p + 0x20) |= 0x40000000ULL;
        break;
    case 2:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->m73b++;
            func_1b9b10(pEm, 1, 11);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_add_set(67, 64);
        }
        *(unsigned long long *)(p + 0x20) |= 0x40000000ULL;
        break;
    case 3:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
        func_1b9920(pEm);
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1f4c->m8 = 0;
            DAT_004b1f4c->m13 = 0;
            DAT_004b1f4c->m12 = 0;
        }
        *(unsigned long long *)(p + 0x20) |= 0x40000000ULL;
        break;
    }
}

#endif
