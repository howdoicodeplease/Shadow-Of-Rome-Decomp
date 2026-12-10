// Recovered from emf2.cpp: emf2_normal_stand_up at 0x381b80, 236 bytes.
// State 0 stores +8 = 1 before com_wep_ex_motion_set and puts state->m10 = 0 in the jal delay slot, then requests frame 0x160a1e with blend 192. State 1 runs Dir_move and clears +8 when the second motion virtual is nonzero. Every exit ORs 1 into pEm+0x20.

#ifndef RECOVERED_EMF2_NORMAL_STAND_UP_CPP
#define RECOVERED_EMF2_NORMAL_STAND_UP_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    unsigned char m10;
    char pad1[0x14 - 0xb];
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

void emf2_normal_stand_up(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0: {
        GAME_STATE *state;
        GAME_STATE *state2;
        pEm->m73b++;
        state = DAT_004b1ee8;
        state->m8 = 1;
        state2 = DAT_004b1ee8;
        state2->m10 = 0;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(0x160a1e, 192);
        break;
    }
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1ee8->m8 = 0;
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
}

#endif
