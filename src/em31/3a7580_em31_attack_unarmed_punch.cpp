// Recovered from em31.cpp: em31_attack_unarmed_punch at 0x3a7580, 480 bytes.
// Unarmed punch: frame 2640/64, then when frame 45 and m71d bit 4 are hit it sets state+9=45, m738=0x1001101, m8=1 and plays frame 0xf0a51/64 before the OR.

#ifndef RECOVERED_EM31_ATTACK_UNARMED_PUNCH_CPP
#define RECOVERED_EM31_ATTACK_UNARMED_PUNCH_CPP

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
extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void func_1b9b10(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void Dir_move(short *, short, short);
extern "C" void func_1b9920(classEMNPC_CORE *);

void em31_attack_unarmed_punch(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->m71d = 0;
        DAT_004b1f4c->m8 = 1;
        func_1b9b10(pEm, 0, 0);
        com_wep_ex_motion_set(pEm, 1, 0);
        pEm->mpMotion->frame_add_set(2640, 64);
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        break;
    case 1:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
        if (frame_no_get(pEm->mpMotion, 0) == 45 && (pEm->m71d & 0x10) != 0) {
            DAT_004b1f4c->m9 = 45;
            *(int *)((char *)pEm + 0x738) = 0x1001101;
            pEm->m71d = 0;
            DAT_004b1f4c->m8 = 1;
            func_1b9b10(pEm, 0, 1);
            com_wep_ex_motion_set(pEm, 1, 0);
            pEm->mpMotion->frame_add_set(0xf0a51, 64);
            *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
            break;
        }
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
