#ifndef RECOVERED_EM42_NORMAL_WAIT_CPP
#define RECOVERED_EM42_NORMAL_WAIT_CPP

// Recovered from em42.cpp: em42_normal_wait at 0x391690, 248 bytes.
// Same skeleton with the state pointer at 0x4b1f0c: state 0 sets +8, calls
// com_wep_ex_motion_set and, when motion_no_get(0) is nonzero, requests frame
// 0x1400 with blend 64; state 1 clears +8 when the second motion virtual is
// nonzero or the state +0x10 float is below 730.0f.

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x10 - 0x9];
    float m10;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);

    unsigned char motion_no_get(unsigned int work_attr);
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

void em42_normal_wait(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f0c->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        if (pEm->mpMotion->motion_no_get(0) != 0)
            pEm->mpMotion->frame_add_set(0x1400, 64);
        break;
    case 1:
        if (pEm->mpMotion->v1(0) != 0 || DAT_004b1f0c->m10 < 730.0f)
            DAT_004b1f0c->m8 = 0;
        break;
    }
}

#endif
