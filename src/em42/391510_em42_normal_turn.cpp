#ifndef RECOVERED_EM42_NORMAL_TURN_CPP
#define RECOVERED_EM42_NORMAL_TURN_CPP

// Recovered from em42.cpp: em42_normal_turn at 0x391510, 384 bytes.
// State 0 sets the 0x4b1f0c +8 byte, calls com_wep_ex_motion_set and selects
// frame 0x1404/0x1403/0x1406/0x1405 for m73a 0/1/2/3 (blend 64).  State 1 calls
// the second motion virtual, and on success clears +8, sets pEm+0x750 = 1,
// calls motion_adj_neck_dir(11) and requests frame 0x3c00 with blend 64.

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
    char pad1[0x73a - 0x220];
    unsigned char m73a;
    unsigned char m73b;
    char pad2[0x750 - 0x73c];
    unsigned short m750;

    void motion_adj_neck_dir(int neck_no);
};

extern GAME_STATE *DAT_004b1f0c
    __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);

void em42_normal_turn(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f0c->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        switch (pEm->m73a) {
        case 0:
            pEm->mpMotion->frame_add_set(0x1404, 64);
            break;
        case 1:
            pEm->mpMotion->frame_add_set(0x1403, 64);
            break;
        case 2:
            pEm->mpMotion->frame_add_set(0x1406, 64);
            break;
        case 3:
            pEm->mpMotion->frame_add_set(0x1405, 64);
            break;
        }
        break;
    case 1:
        if (pEm->mpMotion->v1(0) == 0)
            break;
        DAT_004b1f0c->m8 = 0;
        pEm->m750 = 1;
        pEm->motion_adj_neck_dir(11);
        pEm->mpMotion->frame_add_set(0x3c00, 64);
        break;
    }
}

#endif
