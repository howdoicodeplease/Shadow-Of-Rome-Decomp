// Recovered from em40.cpp: em40_last_func at 0x336c20, 828 bytes.
// em40 guard head turn; standalone class views (no inheritance: the 8-byte aligned base would pad to 0x308)

// Recovered from em40.cpp: em40_last_func at 0x336c20, 828 bytes.
// End-of-frame update for em40: after the human update it marks the guard
// as ready, then turns the guard's head and body towards the character it
// is guarding against (pitch clamped to -64..384, yaw to +-448), or back
// to straight ahead when there is none, it is hit, or the target is behind.

#ifndef RECOVERED_EM40_LAST_FUNC_CPP
#define RECOVERED_EM40_LAST_FUNC_CPP

#include "include/vu0.h"

class classMOTION_SPLINE;

struct EM_JNT_TBL {
    unsigned char _pad_0[0xb];
    unsigned char mJnt_body;        // +0xb
    unsigned char _pad_c[2];
    unsigned char mJnt_head;        // +0xe
};

#define CHARACTER_FIELDS     unsigned char _pad_0[1];     unsigned char mType;            /* +0x1 */     unsigned char _pad_2[6];     unsigned char mKind;            /* +0x8 */     unsigned char mKind_sub;        /* +0x9 */     unsigned char _pad_a[0x20 - 0xa];     unsigned long mCondition;       /* +0x20 */     unsigned char _pad_28[8];     unsigned long mCondition2;      /* +0x30 */     unsigned char _pad_38[0xb2 - 0x38];     short mDir_y;                   /* +0xb2 */     unsigned char _pad_b4[0xe0 - 0xb4];     float (*mpJnt_mat)[4][4];       /* +0xe0 */     unsigned char _pad_e4[0x21c - 0xe4];     classMOTION_SPLINE *mpMotion;   /* +0x21c */     unsigned char _pad_220[0x300 - 0x220];     float mHeight;                  /* +0x300 */

class classCHARACTER {
public:
    CHARACTER_FIELDS
};

class classEMNPC_EX {
public:
    CHARACTER_FIELDS
    unsigned char _pad_304[0x4f4 - 0x304];
    signed char mGuard;             // +0x4f4
    unsigned char _pad_4f5;
    short mHead_dir_x;              // +0x4f6
    short mHead_dir_y;              // +0x4f8
    short mBody_dir;                // +0x4fa
    unsigned char _pad_4fc[0x514 - 0x4fc];
    classCHARACTER *mpGuard_chr;    // +0x514
    unsigned char _pad_518[0x750 - 0x518];
    short m750;                     // +0x750
    unsigned char _pad_752[0x775 - 0x752];
    signed char m775;               // +0x775
};

extern EM_JNT_TBL **DAT_00432c40[];

void Human_last_func(classEMNPC_EX *pEm);
int Dir_get_xy(float *pos, float *tgt, short *pDir_x, short *pDir_y);
int Dir_value_get(int ang);
int Dir_diff_get(int ang1, int ang2);
extern "C" int frame_add_get(classMOTION_SPLINE *, unsigned int);
int Dir_move(short *pDir, short tgt_dir, short add_dir);

void em40_last_func(classEMNPC_EX *pEm)
{
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    int jnt;
    short guard_dir_x;
    short guard_dir_y;
    classCHARACTER *pChr;

    pChr = pEm->mpGuard_chr;
    Human_last_func(pEm);
    if (pEm->m775 == 0 && !(pEm->mCondition2 & 0x14000004feUL) && pEm->m750 == 0) {
        pEm->mGuard |= 1;
    }
    if (pChr) {
        switch (pChr->mType) {
        case 0:
        case 1:
        case 2:
            break;
        default:
            return;
        }
        jnt = DAT_00432c40[pEm->mKind][pEm->mKind_sub]->mJnt_head;
        sceVu0CopyVector(pos0, pEm->mpJnt_mat[jnt][3]);
        if (pChr->mKind < 3) {
            jnt = DAT_00432c40[pChr->mKind][pChr->mKind_sub]->mJnt_body;
        } else {
            jnt = 0;
        }
        sceVu0CopyVector(pos1, pChr->mpJnt_mat[jnt][3]);
        if (pChr->mKind < 3) {
            pos1[1] += pEm->mHeight / 4.0f;
        }
        Dir_get_xy(pos0, pos1, &guard_dir_x, &guard_dir_y);
        guard_dir_x = Dir_value_get(guard_dir_x);
        guard_dir_y = Dir_diff_get(guard_dir_y, pEm->mDir_y);
        if (!frame_add_get(pEm->mpMotion, 0)) {
            return;
        }
        if ((pEm->mCondition & 0x40040000) && !(pEm->mCondition & 0x200000000UL)) {
            Dir_move(&pEm->mHead_dir_x, 0, 12);
            Dir_move(&pEm->mHead_dir_y, 0, 20);
            return;
        }
        if (guard_dir_x > 384) guard_dir_x = 384;
        if (guard_dir_x < -64) guard_dir_x = -64;
        if (guard_dir_y > 448) guard_dir_y = 448;
        if (guard_dir_y < -448) guard_dir_y = -448;
        if (pEm->mGuard && (guard_dir_y < 0 ? -guard_dir_y : guard_dir_y) < 448) {
            Dir_move(&pEm->mHead_dir_x, guard_dir_x, 16);
            Dir_move(&pEm->mHead_dir_y, guard_dir_y, 32);
        } else {
            Dir_move(&pEm->mHead_dir_x, 0, 12);
            Dir_move(&pEm->mHead_dir_y, 0, 20);
        }
        Dir_move(&pEm->mBody_dir, 0, 16);
    } else {
        Dir_move(&pEm->mBody_dir, 0, 16);
        Dir_move(&pEm->mHead_dir_x, 0, 32);
        Dir_move(&pEm->mHead_dir_y, 0, 96);
    }
}

#endif
