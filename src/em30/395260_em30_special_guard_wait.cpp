// Recovered from em30.cpp: em30_special_guard_wait at 0x395260, 292 bytes.
// emf2 sibling plus player guard check

// Recovered from em30.cpp: em30_special_guard_wait at 0x395260, 292 bytes.
// Same shape as emf2_special_guard_wait (0x37fe10); also drops the guard
// when the player stops holding guard (player +0x20 bits 30/31).

#ifndef RECOVERED_EM30_SPECIAL_GUARD_WAIT_CPP
#define RECOVERED_EM30_SPECIAL_GUARD_WAIT_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0xe - 9];
    unsigned short mE;
    char pad2[0x14 - 0x10];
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
    char pad2[0x4c9 - 0x220];
    unsigned char m4c9;
    char pad3[0x73b - 0x4ca];
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1f14
    __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
struct PL_WORK {
    char pad0[0x20];
    unsigned long long m20;
};

extern "C" PL_WORK *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int Dir_move(short *, short, short);

void em30_special_guard_wait(classEMNPC_CORE *pEm)
{
    PL_WORK *pPl;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f14->m8 = 1;
        pEm->m4c9 = 49;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(0xa60, 64);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1f14->m14, 64);
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1f14->m8 = 0;
            pEm->m4c9 = 0;
        }
        if (!(pPl->m20 & 0x80000000) && !(pPl->m20 & 0x40000000)) {
            DAT_004b1f14->m8 = 0;
            pEm->m4c9 = 0;
        }
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 0x20000000;
}

#endif
