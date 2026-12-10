#ifndef RECOVERED_EMF2_NORMAL_SIT_WAIT_CPP
#define RECOVERED_EMF2_NORMAL_SIT_WAIT_CPP

// Recovered from emf2.cpp: emf2_normal_sit_wait at 0x381a60, 284 bytes.
// Same 0x4b1ee8 state skeleton: state 0 sets +8, calls
// com_wep_ex_motion_set and requests frame 0xa1f with blend 64 unless
// motion_no_get(0) is 31; state 1 runs Dir_move, then the second motion
// virtual, clearing +8 when the virtual is nonzero or the state +0x10 float is
// below 300.0f.  Every exit ORs 0x80 into pEm+0x20.

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x10 - 0x9];
    float m10;
    short m14;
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

void emf2_normal_sit_wait(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1ee8->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        if (pEm->mpMotion->motion_no_get(0) != 31)
            pEm->mpMotion->frame_add_set(0xa1f, 64);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        if (pEm->mpMotion->v1(0) != 0 || DAT_004b1ee8->m10 < 300.0f)
            DAT_004b1ee8->m8 = 0;
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 0x80;
}

#endif
