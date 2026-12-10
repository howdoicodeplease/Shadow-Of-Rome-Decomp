// Recovered from c_weapon.cpp: weapon_move_put at 0x1a5480, 844 bytes.
// weapon_move_put

#ifndef RECOVERED_WEAPON_MOVE_PUT_CPP
#define RECOVERED_WEAPON_MOVE_PUT_CPP

#include "include/vu0.h"

class classADJ_SCR_LINE;
class classADJ_SCR_MAN;
class classMODEL_BASE;
class classOBJ_MODEL;
class classWEAPON_MAN;

class classWEAPON {
public:
    void weapon_move_put(void);
};

extern classADJ_SCR_MAN * Adjline;
extern unsigned int DAT_00434d70[];
extern classWEAPON_MAN DAT_005558d0;

extern "C" void jnt_parent_reset_all(classMODEL_BASE *);
extern "C" void release_set(classWEAPON *, classOBJ_MODEL *, unsigned char);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, int, float *, float *, float *, int);
extern "C" int floor_check_pos(classADJ_SCR_LINE *, float *, float *);
extern "C" int wep_break_area_in_check(classWEAPON_MAN *, float *);
extern "C" void life_set(classWEAPON *, int, int);
extern "C" void jnt_param_set(classWEAPON *, int);

#define F(o) (*(float *)((char *)this + (o)))
#define PF(p, o) (*(float *)((char *)(p) + (o)))
#define COND (*(unsigned long long *)((char *)this + 0x20))
#define STATUS (*(signed char *)((char *)this + 0x397))
#define RNO1 (*(unsigned char *)((char *)this + 0x15))

void classWEAPON::weapon_move_put(void)
{
    char * pChr;
    float * pOfs_tbl;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR pos2;
    float height;

    pOfs_tbl = (float *)(*(char **)((char *)this + 0x510) + 0x108);
    pChr = *(char **)((char *)this + 0x384);
    if (pChr) {
        if (pChr != (char *)this) {
            *(short *)((char *)this + 0xb2) = *(short *)(pChr + 0xb2);
            jnt_parent_reset_all((classMODEL_BASE *)((char *)this + 0x50));
            release_set(this, (classOBJ_MODEL *)pChr, 0);
        }
        *(unsigned char *)((char *)this + 0x4f9) = 0;
        pos0[0] = F(0x90);
        pos0[1] = 50.0f + (F(0x94) + pOfs_tbl[0]);
        pos0[2] = F(0x98);
        pos0[3] = 1.0f;
        if (!(pos0[1] <= F(0x94) + PF(pChr, 0x300))) {
            pos0[1] = F(0x94) + PF(pChr, 0x300);
        }
        pos1[0] = PF(pChr, 0x90);
        pos1[1] = pos0[1];
        pos1[2] = PF(pChr, 0x98);
        pos1[3] = 1.0f;
        if (*(unsigned long *)((char *)this + 0x4e8) & 0x40) {
            pos0[0] += (pos0[0] - pos1[0]) / 2.0f;
            pos0[2] += (pos0[2] - pos1[2]) / 2.0f;
        }
        if (Adj_scr_line_check(Adjline, 257, pos0, pos1, pos2, 0)) {
            F(0x90) = pos1[0] + (pos2[0] - pos1[0]) / 2.0f;
            F(0x98) = pos1[2] + (pos2[0] - pos1[0]) / 2.0f;
        } else {
            F(0x90) = pos0[0];
            F(0x98) = pos0[2];
        }
    }

    sceVu0CopyVector(pos0, &F(0x90));
    pos0[1] += 50.0f + F(0x3d8);
    if (floor_check_pos((classADJ_SCR_LINE *)((char *)this + 0x3f0), pos0, &height)) {
        height += F(0x3d8);
        if (F(0x94) < height + 100.0f) {
            F(0x94) = height;
        }
    }

    *(int *)((char *)this + 0x244) = 0;
    *(int *)((char *)this + 0x248) = 0;
    *(unsigned char *)((char *)this + 0x4e1) = 0;

    if (STATUS == 4) {
        *(unsigned int *)((char *)this + 0x384) = 0;
        if (((unsigned long)DAT_00434d70[*(unsigned char *)((char *)this + 2)] & 0x3000) == 0x1000) {
            sceVu0FVECTOR pos;
            sceVu0CopyVector(pos, &F(0x90));
            pos[1] -= F(0x3d8);
            if (*(signed char *)((char *)this + 0x518) || wep_break_area_in_check(&DAT_005558d0, pos)) {
                *(unsigned long *)((char *)this + 0x4e8) &= ~0x3000000000ULL;
                life_set(this, 1, 0);
            }
        }
        if (STATUS) {
            STATUS = 0;
            RNO1 = 0;
        }
        COND |= 1;
    } else {
        if (STATUS != 3) {
            STATUS = 3;
            RNO1 = 0;
        }
        COND |= 0x20ULL << 48;
    }
    jnt_param_set(this, 2);
}

#endif
