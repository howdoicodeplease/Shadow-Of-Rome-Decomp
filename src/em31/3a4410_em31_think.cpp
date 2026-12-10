// Recovered from em31.cpp: em31_think at 0x3a4410, 2016 bytes.
// em31 picks its next action. Every frame it saves its state, finds its
// partner (enemy 49 and 50 fight as a pair), measures the target and notes
// whether each of them is inside the indicated area. Standing more than 30
// away from the floor makes it fall (action 58). Otherwise, when idle: on
// the terrace it jumps down unless the target is still on the same terrace;
// unarmed it uses the unarmed logic; armed it tries a combination attack,
// then going round, then walking up to a target it cannot see, then a
// random action from the near, middle or far table, and finally an avoid.
// The chosen action is turned into the routine numbers.
// Built with tu_build_function.py: em31_combi_think must be in the same file
// (--callee em31_combi_think__FP15classEMNPC_CORE=0x3a4110).

#ifndef RECOVERED_EM31_THINK_CPP
#define RECOVERED_EM31_THINK_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classENEMY_PLOT;
class classWORK_MAN;
class classWORK_CORE;
class classPLAYER;
class classMODEL;
struct EMPLOT_INDICATE_AREA_WORK;
class classEMNPC_CORE;

struct WORK_MAN_LIST {
    char pad0[4];
    classEMNPC_CORE *mpWork;        // +0x4
};

struct TERRACE {
    char pad0[2];
    unsigned char mNo;              // +0x2
};

struct GAME_STATE {
    int mRno_save;                  // +0x0
    char pad0[8 - 4];
    unsigned char m8;
    unsigned char m9;
    unsigned char mIn_area;         // +0xa
    unsigned char mTgt_in_area;     // +0xb
    unsigned char m12;
    unsigned char m13;
    unsigned char m0e;
    char pad1[0x10 - 0xf];
    float mTgt_dist;                // +0x10
    short mTgt_dir;                 // +0x14
    short mTgt_dir_y;               // +0x16
    char pad2[0x1c - 0x18];
    classEMNPC_CORE *mpPartner;     // +0x1c
    TERRACE *mpTerrace;             // +0x20
    char pad3[0x45 - 0x24];
    unsigned char m45;
    char pad4[0x48 - 0x46];
    unsigned char m48;
};

class classEMNPC_CORE {
public:
    char pad0[2];
    unsigned char mId;
    char pad1[0x50 - 3];
    char mModel[0x40];              // +0x50 (classMODEL)
    sceVu0FVECTOR mPos;             // +0x90
    char pad2[0xb2 - 0xa0];
    short mB2;
    char pad3[0x4c8 - 0xb4];
    signed char mJump_flag;         // +0x4c8
    char pad4[0x514 - 0x4c9];
    classEMNPC_CORE *mpTarget;      // +0x514
    char pad5[0x51c - 0x518];
    void *mpWeapon;                 // +0x51c
    char pad6[0x738 - 0x520];
    int mEmnpc_rno;                 // +0x738 (rno0..rno3)
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classENEMY_PLOT DAT_00556a10;
extern classADJ_SCR_MAN DAT_004c8a60;
extern unsigned int DAT_004ec270;
extern unsigned char DAT_00483250[32];
extern unsigned char DAT_00483270[32];
extern unsigned char DAT_00483290[32];

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" WORK_MAN_LIST *list_search(classWORK_MAN *, unsigned char, unsigned char, unsigned char, WORK_MAN_LIST *);
extern "C" int pos_location_info_calc(classEMNPC_CORE *, float *, float *, short *, short *);
extern "C" EMPLOT_INDICATE_AREA_WORK *indicate_area_check(classENEMY_PLOT *, float *, int, int);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float *, float *);
extern "C" void parts_disp_right_hand(void *, int);
extern "C" void em31_think_around(classEMNPC_CORE *);
extern "C" int Obstruct_check(classEMNPC_CORE *, float *, float *, unsigned int);
extern "C" int em_sight_check(classEMNPC_CORE *, float *, int, float *, float, int, int, int, unsigned char);
extern "C" int em31_avoid_check(classEMNPC_CORE *);
extern "C" void em31_think_unarmed(classEMNPC_CORE *);

struct EM31_FREE {
    char pad0[13];
    unsigned char m13;
    unsigned char m14;
};

// em31_combi_think (0x3a4110) is defined in this file as in retail em31.cpp:
// MWCC sees that it leaves a0 alone, so em31_think does not reload pEm into
// a0 for em31_think_around and Obstruct_check.
static int em31_combi_think(classEMNPC_CORE *pEm)
{
    EM31_FREE *pBfw = (EM31_FREE *)((char *)DAT_004b1f4c->mpPartner + 2464);

    switch (DAT_004b1f4c->m12) {
    case 1:
        DAT_004b1f4c->m13 = DAT_004b1f4c->m12;
        if (pBfw->m13 == 1)
            DAT_004b1f4c->m9 = 40;
        else
            DAT_004b1f4c->m9 = 0;
        return 1;
    case 2:
        DAT_004b1f4c->m13 = DAT_004b1f4c->m12;
        if (pBfw->m13 == 2)
            DAT_004b1f4c->m9 = 41;
        else
            DAT_004b1f4c->m9 = 0;
        return 1;
    case 3:
        if (DAT_004b1f4c->mTgt_dist < 600.0f) {
            DAT_004b1f4c->m9 = 35;
            return 1;
        }
        break;
    case 4:
        DAT_004b1f4c->m9 = 36;
        return 1;
    case 5:
        DAT_004b1f4c->m13 = DAT_004b1f4c->m12;
        if (pBfw->m13 == 5)
            DAT_004b1f4c->m9 = (pEm->mId == 49) ? 33 : 34;
        else
            DAT_004b1f4c->m9 = 0;
        return 1;
    case 6:
        DAT_004b1f4c->m13 = DAT_004b1f4c->m12;
        if (pBfw->m13 == 6)
            DAT_004b1f4c->m9 = (pEm->mId == 49) ? 42 : 38;
        else
            DAT_004b1f4c->m9 = 0;
        return 1;
    case 7:
        if (DAT_004b1f4c->mIn_area == 1) {
            DAT_004b1f4c->m9 = 52;
            pBfw->m14 = 0;
            DAT_004b1f4c->m0e = 0;
            return 1;
        }
        break;
    case 0:
        DAT_004b1f4c->m13 = 0;
        break;
    }
    return 0;
}

void em31_think(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl;
    WORK_MAN_LIST *pList;
    EMPLOT_INDICATE_AREA_WORK *pEmplot_area[2];
    sceVu0FVECTOR vec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    DAT_004b1f4c->mRno_save = pEm->mEmnpc_rno;
    if (pEm->mId == 49) {
        pList = list_search(&DAT_004e69e0, 2, 50, 0, 0);
        if (pList) {
            DAT_004b1f4c->mpPartner = pList->mpWork;
        }
    } else {
        pList = list_search(&DAT_004e69e0, 2, 49, 0, 0);
        if (pList) {
            DAT_004b1f4c->mpPartner = pList->mpWork;
        }
    }
    if (pEm->mpTarget) {
        pos_location_info_calc(pEm, pEm->mpTarget->mPos, &DAT_004b1f4c->mTgt_dist,
                               &DAT_004b1f4c->mTgt_dir, &DAT_004b1f4c->mTgt_dir_y);
        pEmplot_area[0] = indicate_area_check(&DAT_00556a10, pEm->mPos, 0, 0);
        pEmplot_area[1] = indicate_area_check(&DAT_00556a10, pEm->mpTarget->mPos, 0, 0);
        DAT_004b1f4c->mIn_area = pEmplot_area[0] ? 0 : 1;
        DAT_004b1f4c->mTgt_in_area = pEmplot_area[1] ? 0 : 1;
    }
    if (pEm->mJump_flag == 0 && DAT_004b1f4c->m45 == 0) {
        sceVu0CopyVector(vec, pEm->mPos);
        vec[1] += 30.0f;
        if (Adj_scr_floor_height_check(&DAT_004c8a60, vec, is_pos, is_norm)) {
            float d = pEm->mPos[1] - is_pos[1];

            if ((d < 0.0f ? -d : d) > 30.0f) {
                DAT_004b1f4c->m9 = 58;
                pEm->mEmnpc_rno = 0xa02;
                DAT_004b1f4c->m13 = 0;
                DAT_004b1f4c->m12 = 0;
                return;
            }
        }
    }
    if (DAT_004b1f4c->m8) {
        return;
    }
    if (DAT_004b1f4c->m45) {
        EMPLOT_INDICATE_AREA_WORK *pArea =
            indicate_area_check(&DAT_00556a10, pEm->mpTarget->mPos, 0, DAT_004b1f4c->mpTerrace->mNo);

        if (DAT_004b1f4c->m48) {
            DAT_004b1f4c->m9 = 50;
        } else if ((EMPLOT_INDICATE_AREA_WORK *)DAT_004b1f4c->mpTerrace == pArea) {
            DAT_004b1f4c->m48 = 1;
            DAT_004b1f4c->m9 = 37;
        } else {
            DAT_004b1f4c->m9 = 50;
        }
    } else if (pEm->mpWeapon) {
        parts_disp_right_hand(pEm->mModel, 1);
        if (!em31_combi_think(pEm)) {
            if (DAT_004b1f4c->m0e) {
                em31_think_around(pEm);
            } else {
                if (pEm->mpTarget && !Obstruct_check(pEm, pEm->mpTarget->mPos, pEm->mPos, 7) &&
                    !em_sight_check(pEm, pEm->mPos, pEm->mB2, pEm->mpTarget->mPos, 5000.0f, 1024, 1024, 0, 0)) {
                    DAT_004b1f4c->m9 = 1;
                    pEm->mEmnpc_rno = 0x100;
                    return;
                }
                if (DAT_004b1f4c->mTgt_dist < 300.0f) {
                    DAT_004b1f4c->m9 = DAT_00483250[RAND_STEP() & 0x1f];
                } else if (DAT_004b1f4c->mTgt_dist < 600.0f) {
                    DAT_004b1f4c->m9 = DAT_00483270[RAND_STEP() & 0x1f];
                } else {
                    DAT_004b1f4c->m9 = DAT_00483290[RAND_STEP() & 0x1f];
                }
                if (em31_avoid_check(pEm)) {
                    DAT_004b1f4c->m9 = 60;
                }
            }
        }
    } else {
        parts_disp_right_hand(pEm->mModel, 0);
        DAT_004b1f4c->m0e = 0;
        em31_think_unarmed(pEm);
    }
    switch (DAT_004b1f4c->m9) {
    case 0: pEm->mEmnpc_rno = 0; break;
    case 8: pEm->mEmnpc_rno = 0x400; break;
    case 24: pEm->mEmnpc_rno = 0x300; break;
    case 25: pEm->mEmnpc_rno = 0x10300; break;
    case 26: pEm->mEmnpc_rno = 0x20300; break;
    case 27: pEm->mEmnpc_rno = 0x30300; break;
    case 9: pEm->mEmnpc_rno = 0x30500; break;
    case 2: pEm->mEmnpc_rno = 0x800; break;
    case 32: pEm->mEmnpc_rno = 0x1; break;
    case 33: pEm->mEmnpc_rno = 0x101; break;
    case 34: pEm->mEmnpc_rno = 0x201; break;
    case 35: pEm->mEmnpc_rno = 0x301; break;
    case 36: pEm->mEmnpc_rno = 0x401; break;
    case 37: pEm->mEmnpc_rno = 0x501; break;
    case 40: pEm->mEmnpc_rno = 0x801; break;
    case 41: pEm->mEmnpc_rno = 0x901; break;
    case 42: pEm->mEmnpc_rno = 0xa01; break;
    case 38: pEm->mEmnpc_rno = 0xb01; break;
    case 44: pEm->mEmnpc_rno = 0x1001; break;
    case 45: pEm->mEmnpc_rno = 0x1101; break;
    case 46: pEm->mEmnpc_rno = 0x1201; break;
    case 47: pEm->mEmnpc_rno = 0x1301; break;
    case 48: pEm->mEmnpc_rno = 0x2; break;
    case 49: pEm->mEmnpc_rno = 0x102; break;
    case 50: pEm->mEmnpc_rno = 0x202; break;
    case 51: pEm->mEmnpc_rno = 0x302; break;
    case 52: pEm->mEmnpc_rno = 0x402; break;
    case 53: pEm->mEmnpc_rno = 0x502; break;
    case 54: pEm->mEmnpc_rno = 0x602; break;
    case 55: pEm->mEmnpc_rno = 0x702; break;
    case 60: pEm->mEmnpc_rno = 0xc02; break;
    }
}

#endif
