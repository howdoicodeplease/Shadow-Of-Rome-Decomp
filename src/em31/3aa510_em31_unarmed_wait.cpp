// Recovered from em31.cpp: em31_unarmed_wait at 0x3aa510, 328 bytes.
// big10 clean C

// Recovered from em31.cpp: em31_unarmed_wait at 0x3aa660, 336 bytes.
// Normal wait: state 0 sets m8, com_wep(0,0) and plays frame 2608/64 unless motion_no_get(0) is 48, then falls into state 1: Dir_move to m14 with blend 64, func_3a42c0 success sets m9=60 and m738=3074 and returns before the tail, else clears m8 when the motion ends, m10 < 300.0f or m12 is set; tail ORs 1.

#ifndef RECOVERED_EM31_UNARMED_WAIT_CPP
#define RECOVERED_EM31_UNARMED_WAIT_CPP

// Recovered from em31.cpp: em31_normal_back_to_back at 0x3aa3c0, 332 bytes.
// Back to back: state 0 sets m8, com_wep(0,0) and plays frame 2608/64 unless motion_no_get(0) is 48, then falls into state 1: Dir_move toward Dir_get(p+m90,p+m98,DAT->m1c+m90/+m98) plus 2048 masked to 0xfff, clearing m8 when the motion ends, m10 < 300.0f or m12 is set; tail ORs 1.

#ifndef RECOVERED_EM31_NORMAL_BACK_TO_BACK_CPP
#define RECOVERED_EM31_NORMAL_BACK_TO_BACK_CPP

struct TARGET {
    char pad0[0x90];
    float m90;
    char padmid[0x98 - 0x94];
    float m98;
};
struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0xc - 0xa];
    unsigned char m12;
    char pad2[0x10 - 0xd];
    float m10;
    short m14;
    char pad3[0x1c - 0x16];
    TARGET *m1c;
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
    char pad1[0x90 - 0x28];
    float m90;
    char padmid[0x98 - 0x94];
    float m98;
    char pad2[0xb2 - 0x9c];
    short mB2;
    char pad3[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x738 - 0x220];
    union {
        int m738;
        struct {
            char pad[2];
            unsigned char m73a;
            unsigned char m73b;
        } b;
    } u;
};
extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" short Dir_get(float Pos_x, float Pos_z, float Tgt_x, float Tgt_z);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);
extern "C" int func_3a42c0(classEMNPC_CORE *pEm);

void em31_unarmed_wait(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->u.b.m73b) {
    case 0:
        pEm->u.b.m73b++;
        DAT_004b1f4c->m8 = 1;
        com_wep_ex_motion_set(pEm, 1, 0);
        if (pEm->mpMotion->motion_no_get(0) != 48)
            pEm->mpMotion->frame_add_set(2608, 64);
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
        if (func_3a42c0(pEm) != 0) {
            DAT_004b1f4c->m9 = 60;
            pEm->u.m738 = 3074;
            return;
        }
        if (pEm->mpMotion->v1(0) != 0
            || DAT_004b1f4c->m10 < 300.0f
            || DAT_004b1f4c->m12 != 0)
            DAT_004b1f4c->m8 = 0;
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
}

#endif

#endif
