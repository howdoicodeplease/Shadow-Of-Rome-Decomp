// Recovered from em31.cpp: em31_normal_walk at 0x3aa110, 296 bytes.
// Identical body to em31_normal_step (0x3a9fe0) with the frame table moved from 0x483360 to 0x483350; the two retail functions differ by exactly that table address.

#ifndef RECOVERED_EM31_NORMAL_WALK_CPP
#define RECOVERED_EM31_NORMAL_WALK_CPP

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

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern int DAT_00483350[] __attribute__((section(".data")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int Dir_move(short *, short, short);
extern "C" int func_3a42c0(classEMNPC_CORE *);

void em31_normal_walk(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->u.b.m73b) {
    case 0:
        pEm->u.b.m73b++;
        DAT_004b1f4c->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(
            DAT_00483350[pEm->u.b.m73a] | 0xa00, 64);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
        if (func_3a42c0(pEm) != 0) {
            DAT_004b1f4c->m9 = 60;
            pEm->u.m738 = 3074;
            return;
        }
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1f4c->m8 = 0;
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 2;
}

#endif
