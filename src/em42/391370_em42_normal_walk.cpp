// Recovered from em42.cpp: em42_normal_walk at 0x391370, 416 bytes.
// normal_turn twin; ?: motion select

// em42_normal_walk at 0x391370, 416 bytes.

#ifndef RECOVERED_EM42_NORMAL_WALK_CPP
#define RECOVERED_EM42_NORMAL_WALK_CPP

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
    char pad0[0xb2];
    short mDir_y;                   // +0xb2
    char padb4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad1[0x73a - 0x220];
    unsigned char m73a;
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1f0c
    __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int Dir_move(short *, short, short);

void em42_normal_walk(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f0c->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(0xa00 | (pEm->m73a ? 14 : 12), 64);
        break;
    case 1:
        if (pEm->mpMotion->v1(0)) {
            pEm->m73b++;
            pEm->mpMotion->frame_add_set(0xa00 | (pEm->m73a ? 2 : 1), 64);
        }
        break;
    case 2:
        Dir_move(&pEm->mDir_y, DAT_004b1f0c->m14, 2);
        if (pEm->mpMotion->v1(0)) {
            pEm->m73b++;
            pEm->mpMotion->frame_add_set(0xa00 | (pEm->m73a ? 15 : 13), 64);
        }
        break;
    case 3:
        if (pEm->mpMotion->v1(0))
            DAT_004b1f0c->m8 = 0;
        break;
    }
}

#endif
