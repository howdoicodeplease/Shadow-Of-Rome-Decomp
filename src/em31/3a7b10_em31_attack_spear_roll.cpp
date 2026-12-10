// Recovered from em31.cpp: em31_attack_spear_roll at 0x3a7b10, 568 bytes.
// Spear roll: state 0 advances, clears m71d, sets m8, func_1b9b10(1,19), com_wep(0,0), frame 2616/64, ORs 0x80000000 and spawns se_call_setid_com(0x2c31090b,2,p[2],mE0+0x2b0); state 1 Dir_move to m14/64, then on motion end sets m4=120, com_wep and frame 313/64; state 2 Dir_move, func_1b9920 and decrements m4 or advances with frame 2618/64 before OR 0x40000000; state 3 clears m13/m12/m8 on motion end.

#ifndef RECOVERED_EM31_ATTACK_SPEAR_ROLL_CPP
#define RECOVERED_EM31_ATTACK_SPEAR_ROLL_CPP

struct GAME_STATE {
    char pad00[4];
    short m4;
    char pad0[0x8 - 0x6];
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
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    char pad0[0x20 - 3];
    unsigned long long m20;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0xe0 - 0xb4];
    unsigned int mE0;
    char pad3[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x71d - 0x220];
    unsigned char m71d;
    char pad5[0x73b - 0x71e];
    unsigned char m73b;
};
extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void func_1b9b10(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);
extern "C" void func_1b9920(classEMNPC_CORE *);

void em31_attack_spear_roll(classEMNPC_CORE *pEm)
{
    unsigned char *p = (unsigned char *)pEm;
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->m71d = 0;
        DAT_004b1f4c->m8 = 1;
        func_1b9b10(pEm, 1, 19);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2616, 64);
        *(unsigned long long *)(p + 0x20) |= 0x80000000ULL;
        se_call_setid_com__FUiUiUcUcPfUiScUc(0x2c31090b, (unsigned int)pEm,
            2, p[2],
            (float *)(*(unsigned int *)(p + 0xe0) + 0x2b0), 0, 0, 0);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->m73b++;
            DAT_004b1f4c->m4 = 120;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_add_set(313, 64);
        }
        break;
    case 2:
        Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
        func_1b9920(pEm);
        if (DAT_004b1f4c->m4 != 0)
            DAT_004b1f4c->m4--;
        else {
            pEm->m73b++;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_add_set(2618, 64);
        }
        *(unsigned long long *)(p + 0x20) |= 0x40000000ULL;
        break;
    case 3:
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1f4c->m13 = 0;
            DAT_004b1f4c->m12 = 0;
            DAT_004b1f4c->m8 = 0;
        }
        break;
    }
}

#endif
