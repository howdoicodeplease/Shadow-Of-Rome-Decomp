#ifndef RECOVERED_EMF2_NORMAL_DASH_CPP
#define RECOVERED_EMF2_NORMAL_DASH_CPP

// Recovered from emf2.cpp: emf2_normal_dash at 0x381e40, 276 bytes.
// State 0 sets the 0x4b1ee8 +8 byte, its +4 short to 120, calls
// com_wep_ex_motion_set and requests frame 0xa02 with blend 64; state 1 runs
// Dir_move with blend 32, decrements the +4 short, and clears +8 when the
// state +0x10 float is below 400.0f or the +4 short has reached 0.  Every exit
// ORs 0x10 into pEm+0x20.  The +4 store must precede the call so it lands in
// the jal delay slot.

struct GAME_STATE {
    char pad0[4];
    short m4;
    char pad1[8 - 6];
    unsigned char m8;
    char pad2[0x10 - 0x9];
    float m10;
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

extern GAME_STATE *DAT_004b1ee8
    __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int Dir_move(short *, short, short);

void emf2_normal_dash(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1ee8->m8 = 1;
        DAT_004b1ee8->m4 = 120;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(0xa02, 64);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 32);
        if (DAT_004b1ee8->m4 != 0)
            DAT_004b1ee8->m4--;
        if (DAT_004b1ee8->m10 < 400.0f || DAT_004b1ee8->m4 == 0)
            DAT_004b1ee8->m8 = 0;
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 0x10;
}

#endif
