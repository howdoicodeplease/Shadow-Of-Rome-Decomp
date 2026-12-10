#ifndef RECOVERED_EM42_NORMAL_STANDUP_CPP
#define RECOVERED_EM42_NORMAL_STANDUP_CPP

// Recovered from em42.cpp: em42_normal_standup at 0x391280, 240 bytes.
//
// Same skeleton as em42_special_roar. Calls get_pl_work_adr on the 0x4e69e0
// instance, then: state 0 advances m73b, sets the +8 byte of the gp-relative
// state pointer at 0x4b1f0c, calls com_wep_ex_motion_set(pEm, 0, 0) and picks
// frame 0xa48 when that state's +0x28 byte is zero, otherwise 0xa49, both
// with blend 64; state 1 calls the second motion virtual with 0 and clears the
// +8 byte when it returns nonzero. The m8 store precedes the call so it lands
// in the jal delay slot.

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x14 - 0x9];
    short m14;
    char pad2[0x28 - 0x16];
    unsigned char m28;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classEMNPC_CORE {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
    char pad1[0x73b - 0x220];
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1f0c
    __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);

void em42_normal_standup(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f0c->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        if (DAT_004b1f0c->m28 == 0)
            pEm->mpMotion->frame_add_set(0xa48, 64);
        else
            pEm->mpMotion->frame_add_set(0xa49, 64);
        break;
    case 1:
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1f0c->m8 = 0;
        break;
    }
}

#endif
