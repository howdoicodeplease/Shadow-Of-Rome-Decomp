#ifndef RECOVERED_EM42_SPECIAL_FAINT_CPP
#define RECOVERED_EM42_SPECIAL_FAINT_CPP

// Recovered from em42.cpp: em42_special_faint at 0x38f840, 248 bytes.
//
// Same prologue as em42_special_roar. State 0 advances m73b, sets the +8 byte
// of the 0x4b1f0c state and its +4 short to 360, calls
// com_wep_ex_motion_set(pEm, 0, 0) and requests frame 0xa0b with blend 64.
// State 1 decrements the +4 short when nonzero, calls the second motion
// virtual with 0, and only when it returns nonzero and the +4 short has
// reached 0 clears the +8 byte. The two state stores precede the call so the
// +4 store lands in the jal delay slot.

struct GAME_STATE {
    char pad0[4];
    short m4;
    char pad1[0x8 - 0x6];
    unsigned char m8;
    char pad2[0x14 - 0x9];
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

void em42_special_faint(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f0c->m8 = 1;
        DAT_004b1f0c->m4 = 360;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(0xa0b, 64);
        break;
    case 1:
        if (DAT_004b1f0c->m4 != 0)
            DAT_004b1f0c->m4--;
        if (pEm->mpMotion->v1(0) != 0) {
            if (DAT_004b1f0c->m4 == 0)
                DAT_004b1f0c->m8 = 0;
        }
        break;
    }
}

#endif
