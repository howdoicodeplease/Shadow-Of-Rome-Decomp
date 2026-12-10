// Recovered from em42.cpp: em42_attack_trunk at 0x390c20, 392 bytes.
// Trunk: state 0 chooses param 8/param 7 and frame 5138/5139 from m73a; state 1 runs Dir_move with blend 2 and spawns the effect at mE0+0x730, then clears m8.

#ifndef RECOVERED_EM42_ATTACK_TRUNK_CPP
#define RECOVERED_EM42_ATTACK_TRUNK_CPP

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
    char pad5[0x73a - 0x71e];
    unsigned char m73a;
    unsigned char m73b;
};
extern GAME_STATE *DAT_004b1f0c __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void func_1b9b10(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" void func_1b9920(classEMNPC_CORE *);
extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void em42_attack_trunk(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->m71d = 0;
        DAT_004b1f0c->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        if (pEm->m73a == 0) {
            func_1b9b10(pEm, 0, 8);
            pEm->mpMotion->frame_add_set(5138, 64);
        } else {
            func_1b9b10(pEm, 0, 7);
            pEm->mpMotion->frame_add_set(5139, 64);
        }
        break;
    case 1:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1f0c->m14, 2);
        if ((pEm->m71d & 0x1) != 0) {
            se_call_setid_com__FUiUiUcUcPfUiScUc(0x3542090a, (unsigned int)pEm,
                *(unsigned char *)((char *)pEm + 1),
                *(unsigned char *)((char *)pEm + 2),
                (float *)((char *)*(unsigned int *)((char *)pEm + 0xe0) + 0x730),
                0, 0, 0);
        }
        func_1b9920(pEm);
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1f0c->m8 = 0;
        break;
    }
}

#endif
