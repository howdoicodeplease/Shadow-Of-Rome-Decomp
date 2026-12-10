// Recovered from em31.cpp: em31_special_guard_wait at 0x3a4bf0, 288 bytes.
// Guard wait: state 0 sets m8, chooses m4c9=33/com_wep(0,0) or m4c9=16/com_wep(1,0) from pEm+0x51c, then frame 2780/64; state 1 runs Dir_move and clears m8/m4c9 when state+0x49 is zero; tail ORs 0x20000000.

#ifndef RECOVERED_EM31_SPECIAL_GUARD_WAIT_CPP
#define RECOVERED_EM31_SPECIAL_GUARD_WAIT_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x14 - 9];
    short m14;
    char pad2[0x49 - 0x16];
    unsigned char m49;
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
    char pad3[0x4c9 - 0x220];
    unsigned char m4c9;
    char pad4[0x51c - 0x4ca];
    unsigned int m51c;
    char pad5[0x73b - 0x520];
    unsigned char m73b;
};
extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void Dir_move(short *, short, short);

void em31_special_guard_wait(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f4c->m8 = 1;
        if (pEm->m51c != 0) {
            pEm->m4c9 = 33;
            com_wep_ex_motion_set(pEm, 0, 0);
        } else {
            pEm->m4c9 = 16;
            com_wep_ex_motion_set(pEm, 1, 0);
        }
        pEm->mpMotion->frame_add_set(2780, 64);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
        if (pEm->mpMotion->v1(0) != 0 && DAT_004b1f4c->m49 == 0) {
            DAT_004b1f4c->m8 = 0;
            pEm->m4c9 = 0;
        }
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 0x20000000ULL;
}

#endif
