#ifndef RECOVERED_EM42_SPECIAL_ROAR_CPP
#define RECOVERED_EM42_SPECIAL_ROAR_CPP

// Recovered from em42.cpp: em42_special_roar at 0x38f5f0, 192 bytes.
//
// Calls get_pl_work_adr on the 0x4e69e0 instance, then runs the two-state
// roar: state 0 advances m73b, sets the state pointer's +8 byte, calls
// com_wep_ex_motion_set(pEm, 0, 0) and requests frame 0xa10 with blend 64
// through the third motion virtual; state 1 calls the second motion virtual
// with 0 and, when it returns nonzero, clears the +8 byte.
//
// The state pointer is the gp-relative global at 0x4b1f0c (retail
// `lw v0,-27492(gp)`), the neighbour of the 0x4b1f14 pointer used by
// em30_ele_normal_wait; reusing that seed symbol leaves the two loads eight
// bytes off. The `m8 = 1` store must precede the call in the source so MWCC
// moves it into the jal delay slot, and the switch must stay in source order
// 0 then 1 to reproduce retail's compare sequence.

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

void em42_special_roar(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f0c->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(0xa10, 64);
        break;
    case 1:
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1f0c->m8 = 0;
        break;
    }
}

#endif
