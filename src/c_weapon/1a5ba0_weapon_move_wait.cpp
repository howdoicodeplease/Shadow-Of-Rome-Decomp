// Recovered from c_weapon.cpp: weapon_move_wait at 0x1a5ba0, 836 bytes.
// weapon_move_wait

#ifndef RECOVERED_WEAPON_MOVE_WAIT_CPP
#define RECOVERED_WEAPON_MOVE_WAIT_CPP

#include "include/vu0.h"

class classADJ_SCR_LINE;
class classMODEL_BASE;
class classOBJ_MODEL;

#define ABS(x) ((x) < 0 ? -(x) : (x))

class classWEAPON {
public:
    void weapon_move_wait(void);
};

extern int DAT_004ecd34;
extern short DAT_004e7cee;

extern "C" void jnt_parent_reset_all(classMODEL_BASE *);
extern "C" void release_set(classWEAPON *, classOBJ_MODEL *, unsigned char);
extern "C" void jnt_param_set(classWEAPON *, int);
extern "C" int floor_check_pos(classADJ_SCR_LINE *, float *, float *, float *);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" int Dir_diff_get(int, int);

#define F(o) (*(float *)((char *)this + (o)))
#define COND (*(unsigned long long *)((char *)this + 0x20))

void classWEAPON::weapon_move_wait(void)
{
    classWEAPON * pChr;
    char * pOfs_tbl;
    int scr_check_flag;
    sceVu0FVECTOR pos;
    float height0;
    float height1;

    if (*(unsigned char *)((char *)this + 0x15) == 0) {
        pChr = *(classWEAPON **)((char *)this + 0x384);
        if (pChr) {
            if (pChr != this) {
                jnt_parent_reset_all((classMODEL_BASE *)((char *)this + 0x50));
                release_set(this, (classOBJ_MODEL *)pChr, 0);
                jnt_param_set(this, 1);
            }
            *(unsigned char *)((char *)this + 0x4f9) = 0;
            *(unsigned int *)((char *)this + 0x384) = 0;
        }
        scr_check_flag = *(int *)((char *)this + 0xc) & 0x1f;
        *(short *)((char *)this + 0x270) = DAT_004e7cee;
        *(unsigned char *)((char *)this + 0x15) += 1;
    } else {
        scr_check_flag = DAT_004ecd34 & 0x1f;
    }

    if (*(signed char *)((char *)this + 0x397) == 0) {
    if (scr_check_flag == (*(int *)((char *)this + 0xc) & 0x1f)) {
        if ((*(unsigned long long *)((char *)this + 0x4f0) & 0x7000) != 0x4000) {
            sceVu0CopyVector(pos, &F(0x90));
            pos[1] += 50.0f;
            if (floor_check_pos((classADJ_SCR_LINE *)((char *)this + 0x3f0), pos, &height0, &F(0x520))) {
                F(0x52c) = height0;
                height0 += F(0x3d8);
                height1 = F(0x94);
                if (!(height1 <= height0 + 20.0f)) {
                    throw_param_set(this, -1, 0);
                    COND |= 2;
                    return;
                }
                F(0x94) = height0;
                COND |= 1;
            } else {
                COND |= 1;
            }
        } else {
            pOfs_tbl = *(char **)((char *)this + 0xe0);
            sceVu0CopyVector(pos, (float *)(pOfs_tbl + 0xf0));
            pos[1] += F(0x3d8);
            if (floor_check_pos((classADJ_SCR_LINE *)((char *)this + 0x3f0), pos, &height0, &F(0x520))) {
                F(0x52c) = height0;
                height1 = *(float *)(*(char **)((char *)this + 0xe0) + 0xf4);
                if (!(height1 <= height0 + F(0x3d8) / 2.0f + 50.0f)) {
                    throw_param_set(this, -1, 0);
                    COND |= 2;
                    return;
                }
                if (ABS(Dir_diff_get(*(short *)(*(char **)((char *)this + 0xd0) + 0xc0), 1024)) < 4) {
                    F(0x94) = height0 + F(0x3d8);
                }
                COND |= 1;
            } else {
                COND |= 1;
            }
        }
    } else {
        COND |= 1;
    }

    if (*(unsigned long long *)((char *)this + 0x4e8) & (0x400ULL << 32)) {
        if (--*(short *)((char *)this + 0x270) < 0) {
            *(short *)((char *)this + 0x270) = 128;
            if (*(signed char *)((char *)this + 0x397) != 12) {
                *(signed char *)((char *)this + 0x397) = 12;
                *(unsigned char *)((char *)this + 0x15) = 0;
            }
        }
    }
    } else {
        COND |= 0x20ULL << 48;
    }
}

#endif
