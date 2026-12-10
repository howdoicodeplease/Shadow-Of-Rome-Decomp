// Recovered from em23.cpp: em23_normal_turn at 0x3d8460, 652 bytes.
// group3 clean C

#ifndef RECOVERED_EM23_NORMAL_TURN_CPP
#define RECOVERED_EM23_NORMAL_TURN_CPP

// em23_normal_turn at 0x3d8460, 652 bytes (em23.cpp).
// em23 turn: a small turn plays the step motion, otherwise the wait
// motion; then faces the player and dodges when em23_avoid_check fires.

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x10 - 0x9];
    float m10;
    short m14;
    short m16;
    char pad2[0x24 - 0x18];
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
    char pad4[0x750 - 0x73c];
    unsigned short m750;
    void motion_adj_neck_dir(int);
};
extern GAME_STATE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);
extern "C" int em23_avoid_check(classEMNPC_CORE *);
extern "C" void em23_avoid_think(classEMNPC_CORE *, unsigned char);

void em23_normal_turn(classEMNPC_CORE *pEm)
{
    int v;

    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0: {
        int d;
        pEm->m73b++;
        DAT_004b1fe4->m8 = 1;
        d = 0x800 - (DAT_004b1fe4->m16 & 0xfff);
        if (d < 0) d = -d;
        if ((short)d < 640) {
            pEm->m73b++;
            com_wep_ex_motion_set(pEm, 4, 189);
            pEm->mpMotion->frame_add_set(2563, 64);
            func_23e230(pEm->mpMotion, DAT_004b1fe4->m24 ? 576 : 384, 0);
        } else if (pEm->mpMotion->motion_no_get(0) != 48) {
            com_wep_ex_motion_set(pEm, 4, 189);
            pEm->mpMotion->frame_add_set(2608, 64);
            func_23e230(pEm->mpMotion, DAT_004b1fe4->m24 ? 384 : 256, 0);
        }
        break;
    }
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1fe4->m14, 48);
    case 2:
        if ((v = em23_avoid_check(pEm)) != 0) {
            pEm->m750 = 3;
            pEm->motion_adj_neck_dir(-1);
            com_wep_ex_motion_set(pEm, 4, 189);
            pEm->mpMotion->frame_add_set(2608, 64);
            em23_avoid_think(pEm, (unsigned char)v);
            return;
        }
        if (pEm->mpMotion->v1(0) != 0) {
            if (pEm->mpMotion->motion_no_get(0) == 3) {
                pEm->m750 = 3;
                pEm->motion_adj_neck_dir(-1);
                com_wep_ex_motion_set(pEm, 4, 189);
                pEm->mpMotion->frame_add_set(2608, 64);
                func_23e230(pEm->mpMotion, DAT_004b1fe4->m24 ? 384 : 256, 0);
            }
            DAT_004b1fe4->m8 = 0;
        }
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
}

#endif
