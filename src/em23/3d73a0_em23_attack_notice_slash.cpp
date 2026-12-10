// Recovered from em23.cpp: em23_attack_notice_slash at 0x3d73a0, 368 bytes.
// Notice slash: state 0 advances, clears m71d, sets m8, calls func_1b9b10(1,8), com_wep(4,189), frame 2665/64, func_23e230(384/256), ORs 0x80000000 and spawns se_call_setid_com(0x2a230900,mE0+0x2b0); state 1 runs Dir_move on bit 23 with blend 48, func_1b9920, clears m8 and ORs 0x40000000.

#ifndef RECOVERED_EM23_ATTACK_NOTICE_SLASH_CPP
#define RECOVERED_EM23_ATTACK_NOTICE_SLASH_CPP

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
extern GAME_STATE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void func_1b9b10(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" void func_1b9920(classEMNPC_CORE *);

void em23_attack_notice_slash(classEMNPC_CORE *pEm)
{
    unsigned char *p = (unsigned char *)pEm;
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (p[0x73b]) {
    case 0:
        p[0x73b]++;
        p[0x71d] = 0;
        DAT_004b1fe4->m8 = 1;
        func_1b9b10(pEm, 1, 8);
        com_wep_ex_motion_set(pEm, 4, 189);
        pEm->mpMotion->frame_add_set(2665, 64);
        func_23e230(pEm->mpMotion, DAT_004b1fe4->m24 ? 384 : 256, 0);
        *(unsigned long long *)(p + 0x20) |= 0x80000000ULL;
        se_call_setid_com__FUiUiUcUcPfUiScUc(0x2a230900, (unsigned int)pEm,
            p[1], p[2],
            (float *)(*(unsigned int *)(p + 0xe0) + 0x2b0), 0, 0, 0);
    case 1:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1fe4->m14, 48);
        func_1b9920(pEm);
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1fe4->m8 = 0;
        *(unsigned long long *)(p + 0x20) |= 0x40000000ULL;
        break;
    }
}

#endif
