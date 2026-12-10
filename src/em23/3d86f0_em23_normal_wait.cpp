// Recovered from em23.cpp: em23_normal_wait at 0x3d86f0, 344 bytes.
// Normal wait: state 0 advances m73b, sets m8, com_wep(4,189), and unless motion_no_get(0) is 48 plays frame 2608/64 with func_23e230(384/256 by m24), then falls into state 1: Dir_move to m14 with blend 48; a nonzero em23_avoid_check returns after em23_avoid_think(avoid_no), else clears m8 when the motion ends or m10 < 220.0f; tail ORs 1.

#ifndef RECOVERED_EM23_NORMAL_WAIT_CPP
#define RECOVERED_EM23_NORMAL_WAIT_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x10 - 0x9];
    float m10;
    short m14;
    char pad2[0x24 - 0x16];
    unsigned char m24;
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
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x73b - 0x220];
    unsigned char m73b;
};
extern GAME_STATE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);
extern "C" int em23_avoid_check(classEMNPC_CORE *);
extern "C" void em23_avoid_think(classEMNPC_CORE *, unsigned char);

void em23_normal_wait(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1fe4->m8 = 1;
        com_wep_ex_motion_set(pEm, 4, 189);
        if (pEm->mpMotion->motion_no_get(0) != 48) {
            pEm->mpMotion->frame_add_set(2608, 64);
            func_23e230(pEm->mpMotion, DAT_004b1fe4->m24 ? 384 : 256, 0);
        }
    case 1: {
        Dir_move(&pEm->mB2, DAT_004b1fe4->m14, 48);
        int v = em23_avoid_check(pEm);
        if (v != 0) {
            em23_avoid_think(pEm, (unsigned char)v);
            return;
        }
        if (pEm->mpMotion->v1(0) != 0 || DAT_004b1fe4->m10 < 220.0f)
            DAT_004b1fe4->m8 = 0;
        break;
    }
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
}

#endif
