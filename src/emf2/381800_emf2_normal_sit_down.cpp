#ifndef RECOVERED_EMF2_NORMAL_SIT_DOWN_CPP
#define RECOVERED_EMF2_NORMAL_SIT_DOWN_CPP

// Recovered from emf2.cpp: emf2_normal_sit_down at 0x381800, 236 bytes.
// Same skeleton as the em42/emf6 normal state machines, with the state pointer
// at 0x4b1ee8 (gp -27528): state 0 sets its +8 byte, calls
// com_wep_ex_motion_set and requests frame 0xa1e with blend 64; state 1 runs
// Dir_move on the +0xb2 short with the state +0x14 short and 64, then the
// second motion virtual, and on success sets state +9 = 44 and the int at
// pEm+0x738 to 5121.  Every exit ORs 0x80 into the qword at pEm+0x20.

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0x14 - 0xa];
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

void emf2_normal_sit_down(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1ee8->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(0xa1e, 64);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1ee8->m9 = 44;
            *(int *)((char *)pEm + 0x738) = 5121;
        }
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 0x80;
}

#endif
