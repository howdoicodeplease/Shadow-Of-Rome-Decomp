// Recovered from em23.cpp: em23_normal_step at 0x3d8150, 296 bytes.
// Sibling of em31_normal_step: com_wep_ex_motion_set(pEm,4,189) and frame table entry with blend 64.

#ifndef RECOVERED_EM23_NORMAL_STEP_CPP
#define RECOVERED_EM23_NORMAL_STEP_CPP

// Recovered from em31.cpp: em23_normal_step at 0x3a9fe0, 296 bytes.
// State 0 advances m73b, sets the 0x4b1fe4 +8 byte, calls com_wep_ex_motion_set and requests table 0x485730[m73a] | 0xa00 with blend 48. State 1 runs Dir_move, calls em23_avoid_check; on success it sets state+9=48 and pEm+0x738=2 and returns without the OR, otherwise clears state+8 when the second motion virtual is nonzero. The tail ORs 2 into pEm+0x20.

#ifndef RECOVERED_EM31_NORMAL_STEP_CPP
#define RECOVERED_EM31_NORMAL_STEP_CPP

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
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x738 - 0x220];
    union {
        int m738;
        struct {
            char pad[2];
            unsigned char m73a;
            unsigned char m73b;
        } b;
    } u;
};

extern GAME_STATE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern int DAT_00485730[] __attribute__((section(".data")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int Dir_move(short *, short, short);
extern "C" int em23_avoid_check(classEMNPC_CORE *);

void em23_normal_step(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->u.b.m73b) {
    case 0:
        pEm->u.b.m73b++;
        DAT_004b1fe4->m8 = 1;
        com_wep_ex_motion_set(pEm, 4, 189);
        pEm->mpMotion->frame_add_set(
            DAT_00485730[pEm->u.b.m73a] | 0xa00, 64);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1fe4->m14, 48);
        if (em23_avoid_check(pEm) != 0) {
            DAT_004b1fe4->m9 = 48;
            pEm->u.m738 = 2;
            return;
        }
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1fe4->m8 = 0;
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 2;
}

#endif

#endif
