// Recovered from c_colosseum.cpp: pl_winner_demo at 0x36d220, 1084 bytes.
// Fable clean C

#ifndef RECOVERED_PL_WINNER_DEMO_CPP
#define RECOVERED_PL_WINNER_DEMO_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classCAMERA_CTRL;
class classOBJ_MODEL;
class classWORK_MAN;

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0x4cd - 0xb4];
    signed char m4cd;              // +0x4cd
};
class classPLAYER : public classCHARACTER {};

class classCOLOSSEUM {
public:
    unsigned char _pad_0[3];
    unsigned char mRno3; // +0x3
    unsigned char _pad_4[16];
    short mTimer0; // +0x14
    int pl_winner_demo(void);
};

extern classPLAYER *DAT_004e6e60;
extern unsigned int DAT_004ea168;
extern classADJ_SCR_MAN *DAT_004bd8c0;
extern int DAT_00523230;
extern int DAT_004e69e0;
extern float DAT_004232f0[];

inline float SIN(int a) { return DAT_004232f0[a & 0xfff]; }
inline float COS(int a) { return DAT_004232f0[(a + 1024) & 0xfff]; }

extern "C" void pl_winner_control(void);
extern "C" int aux_control_shift_check(classCHARACTER *);
extern "C" int aux_control_start(classCHARACTER *, classOBJ_MODEL *, void *, unsigned int, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" int FUN_00269370(classCAMERA_CTRL *, float, unsigned char);
extern "C" void aux_control_end(classCHARACTER *, int);
extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" int aux_control_move(classCAMERA_CTRL *, float *, short, short, float, unsigned char);
extern "C" int FUN_00269240(classCAMERA_CTRL *);

int classCOLOSSEUM::pl_winner_demo(void)
{
    int ret = 0;
    classPLAYER *pPl = DAT_004e6e60;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR pos_t;

    if (!pPl) return -1;
    switch (mRno3) {
    case 0:
        mRno3 = 1;
        mTimer0 = 4096;
        DAT_004ea168 |= 0x400;
        break;
    case 1:
        switch (aux_control_shift_check(pPl)) {
        case 1:
            if (!aux_control_start(pPl, 0, (void *)pl_winner_control, 0, (unsigned int)-1)) {
                mRno3 = 2;
                se_call(0x10000c00, 0xff00, 0, 0, 0, 0);
                FUN_00269370((classCAMERA_CTRL *)&DAT_00523230, 1.0f, 0);
            } else {
                aux_control_end(pPl, 0);
            }
            break;
        case 0:
            mRno3 = 2;
            se_call(0x10000c00, 0xff00, 0, 0, 0, 0);
            FUN_00269370((classCAMERA_CTRL *)&DAT_00523230, 1.0f, 0);
            break;
        case -1:
            break;
        }
        break;
    case 2: {
        short dir_x;
        short dir_y;
        classPLAYER *pPl2;
        float dist;
        int hit;
        sceVu0FVECTOR is_pos;
        sceVu0FVECTOR is_normal;

        pPl->m4cd = -1;
        mTimer0 -= 12;
        pPl2 = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);
        sceVu0CopyVector(pos_t, pPl2->mPos);
        pos_t[1] += 150.0f;
        dir_x = -64 - (mTimer0 >> 3);
        dir_y = mTimer0 - pPl2->mDir_y;
        dist = 150.0f + 0.1f * mTimer0;
        pos[0] = pos_t[0] - dist * SIN(dir_y) * COS(dir_x);
        pos[2] = pos_t[2] - dist * COS(dir_y) * COS(dir_x);
        pos[1] = pos_t[1] - dist * SIN(dir_x);
        pos[3] = 1.0f;
        hit = 0;
        if ((hit = Adj_scr_line_check(DAT_004bd8c0, 263, pos, pos_t, is_pos, is_normal)) & 7) {
            sceVu0CopyVector(pos, is_pos);
        }
        aux_control_move((classCAMERA_CTRL *)&DAT_00523230, pos, dir_x, (dir_y + 2048) & 0xfff, -1.0f, 0);
        if (mTimer0 <= 0) mRno3 = 3;
        break;
    }
    case 3:
        mTimer0 = 0;
        FUN_00269240((classCAMERA_CTRL *)&DAT_00523230);
        aux_control_end(pPl, 0);
        DAT_004ea168 &= ~0x400;
        ret = -1;
        mRno3 = 0;
        break;
    }
    return ret;
}

#endif
