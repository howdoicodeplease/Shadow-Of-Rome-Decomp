#ifndef RECOVERED_EMF2_SPECIAL_GUARD_WAIT_CPP
#define RECOVERED_EMF2_SPECIAL_GUARD_WAIT_CPP

// Recovered from emf2.cpp: emf2_special_guard_wait at 0x37fe10, 248 bytes.
// State 0 sets the 0x4b1ee8 +8 byte, clears pEm+0x4c9 to 49, calls
// com_wep_ex_motion_set(pEm, 1, 0) and requests frame 0xade with blend 64;
// state 1 runs Dir_move with the state +0x14 short, then the second motion
// virtual, and only when that returns nonzero and state +0xe is zero clears
// the +8 byte and pEm+0x4c9.  Every exit ORs 0x20000000 into pEm+0x20.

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

extern GAME_STATE *DAT_004b1ee8
    __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int Dir_move(short *, short, short);

void emf2_special_guard_wait(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1ee8->m8 = 1;
        pEm->m4c9 = 49;
        com_wep_ex_motion_set(pEm, 1, 0);
        pEm->mpMotion->frame_add_set(0xade, 64);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        if (pEm->mpMotion->v1(0) != 0) {
            if (DAT_004b1ee8->mE == 0) {
                DAT_004b1ee8->m8 = 0;
                pEm->m4c9 = 0;
            }
        }
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 0x20000000;
}

#endif
