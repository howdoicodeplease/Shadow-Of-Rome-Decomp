#ifndef RECOVERED_EMF6_NORMAL_DASH_CPP
#define RECOVERED_EMF6_NORMAL_DASH_CPP

// Recovered from emf6.cpp: emf6_normal_dash at 0x3aeb40, 220 bytes.
//
// Same skeleton as em42_special_roar, but the state pointer is the
// gp-relative global at 0x4b1f58 (`lw -27416(gp)`), state 0 requests frame
// 0xa02 with blend 64, state 1 first calls Dir_move on the +0xb2 short with
// the state's +0x14 short and 64, then calls the second motion virtual with
// 0 and clears the +8 byte when it returns nonzero, and every exit ORs 2 into
// the 64-bit word at pEm+0x20 (mCondition2).

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x14 - 0x9];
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
    char pad2[0x73b - 0x220];
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1f58
    __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int Dir_move(short *, short, short);

void emf6_normal_dash(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f58->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(0xa02, 64);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1f58->m14, 64);
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1f58->m8 = 0;
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 2;
}

#endif
