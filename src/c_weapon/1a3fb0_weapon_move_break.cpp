// Recovered from c_weapon.cpp: weapon_move_break at 0x1a3fb0, 600 bytes.
// weapon_move_break

#ifndef RECOVERED_WEAPON_MOVE_BREAK_CPP
#define RECOVERED_WEAPON_MOVE_BREAK_CPP

// Recovered from weapon.cpp: classWEAPON::weapon_move_break at 0x1a3fb0,
// 600 bytes. A weapon breaking apart. Its table entry gives the first
// joint and joint count that fly off, and a direction offset. The first
// frame drops the weapon from its holder (taking the holder's joint
// position and facing), unlinks its joints, allocates the pieces' work and
// starts the explosion with the broken parts shown and the break sound.
// Later frames move the pieces until they are done, then free the work.
// It ends whenever no pieces are left or the work cannot be allocated.

#include "include/vu0.h"

class classHEAP;
class classMODEL;
class classMODEL_BASE;
class classOBJ_MODEL;

class classCHARACTER {
public:
    unsigned char _pad_0[0xb2];
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];          // +0xe0
};

// Break-up parameters for each weapon.
struct WEP_BREAK_TBL {
    short dir;                     // +0x0
    signed char jnt_start;         // +0x2
    signed char jnt_num;           // +0x3
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x02
    unsigned char _pad_3[0x14 - 3];
    unsigned char mRno0;           // +0x14
    unsigned char mRno1;           // +0x15
    unsigned char _pad_16[0x30 - 0x16];
    unsigned long mCondition2;     // +0x30
    unsigned char _pad_38[0x50 - 0x38];
    unsigned char mModel[0x40];    // +0x50
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb0 - 0xa0];
    short mDir_x;                  // +0xb0
    short mDir_y;                  // +0xb2
    short mDir_z;                  // +0xb4
    unsigned char _pad_b6[0xba - 0xb6];
    unsigned short mJnt_num;       // +0xba
    unsigned char _pad_bc[0x384 - 0xbc];
    classCHARACTER * mpParent;     // +0x384
    unsigned char _pad_388[0x394 - 0x388];
    signed char mParent_jnt_no;    // +0x394
    unsigned char _pad_395[0x4f9 - 0x395];
    unsigned char mWep_blur_status; // +0x4f9
    unsigned char mWep_blur_flag;  // +0x4fa
    unsigned char _pad_4fb[0x514 - 0x4fb];
    float * pExplode_tbl;          // +0x514
    void weapon_move_break(void);
};

extern WEP_BREAK_TBL DAT_00432c50[];
extern int DAT_004bd6c0;

extern "C" void release_set(classWEAPON *, classOBJ_MODEL *, unsigned char);
extern "C" void jnt_parent_reset_all(classMODEL_BASE *);
extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
extern "C" void parts_disp_change(classMODEL *, int, int);
extern "C" void Se_call_broken(classWEAPON *);
extern "C" int Om_explode_init(classMODEL *, float *, unsigned int, unsigned int, short, short, float, float, unsigned int);
extern "C" int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);
extern "C" void free(classHEAP *, void *);

#define SET_RNO(n) (*(unsigned int *)&mRno0 = (n))

void classWEAPON::weapon_move_break(void)
{
    classCHARACTER * pChr;
    int jnt_start;
    int jnt_num;
    int dir;

    jnt_start = DAT_00432c50[mId].jnt_start;
    if (!(jnt_start < mJnt_num)) {
        jnt_start = 1;
    }
    jnt_num = DAT_00432c50[mId].jnt_num;
    if (jnt_num < 0) {
        jnt_num = mJnt_num - jnt_start;
    }
    if (!mRno1) {
        if ((pChr = mpParent)) {
            if (pChr != (classCHARACTER *)this) {
                sceVu0CopyVector(mPos, pChr->mpMtx[mParent_jnt_no][3]);
                dir = (mpParent->mDir_y + DAT_00432c50[mId].dir) & 0xfff;
                release_set(this, (classOBJ_MODEL *)pChr, 1);
            }
            mWep_blur_status = 0;
            mpParent = 0;
        } else {
            dir = (mDir_y + DAT_00432c50[mId].dir) & 0xfff;
        }
        jnt_parent_reset_all((classMODEL_BASE *)mModel);
        if (!jnt_num) {
            SET_RNO(2);
        } else {
            pExplode_tbl = (float *)malloc((classHEAP *)&DAT_004bd6c0, jnt_num << 5, 16);
            if (!pExplode_tbl) {
                SET_RNO(2);
            } else {
                parts_disp_change((classMODEL *)mModel, 1, 21);
                Se_call_broken(this);
                mDir_x = 0;
                mDir_z = 0;
                Om_explode_init((classMODEL *)mModel, pExplode_tbl, jnt_start, jnt_num, dir, 512, 6.0f, -0.8f, 0x24402f7);
                mRno1++;
            }
        }
        mWep_blur_flag = 255;
    } else {
        if (!Om_explode_move((classMODEL *)mModel, pExplode_tbl, jnt_start, jnt_num)) {
            SET_RNO(2);
            if (pExplode_tbl) {
                free((classHEAP *)&DAT_004bd6c0, pExplode_tbl);
            }
        }
    }
    mCondition2 |= 0x400000000UL;
}

#endif
