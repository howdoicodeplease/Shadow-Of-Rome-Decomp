// Recovered from c_character.cpp: weapon_throw_search at 0x1b61c0, 656 bytes.

#ifndef RECOVERED_WEAPON_THROW_SEARCH_CPP
#define RECOVERED_WEAPON_THROW_SEARCH_CPP

// Recovered from c_character.cpp: classCHARACTER::weapon_throw_search at 0x1b61c0, 652 bytes.
// Picks the target for a thrown weapon: the nearest active, standing
// character whose chest joint lies within 90 degrees of dir_y as seen from
// pos0, is on screen, appears within its projected height of the screen
// centre, and can be reached in a straight line without hitting scenery.
// Returns it, or 0 when there is none.

#include "include/vu0.h"

class classOBJ_MODEL;

struct EM_RES_INFO {
    unsigned char _pad_0[0xb];
    unsigned char chest_jnt;        // +0xb
};

extern EM_RES_INFO ** DAT_00432c40[];

class classCHARACTER {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[7];
    unsigned char mRes_group;       // +0x8
    unsigned char mRes_id;          // +0x9
    unsigned char _pad_a[0x26];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0xa8];
    sceVu0FMATRIX * mpMtx;          // +0xe0
    unsigned char _pad_e4[0x21c];
    float mHeight;                  // +0x300

    classOBJ_MODEL * weapon_throw_search(float * pos0, short dir_y);
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST * mpNext;         // +0x0
    classCHARACTER * mpChr;         // +0x4
};

class classADJ_SCR_LINE {
public:
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mPos0;            // +0x30
    sceVu0FVECTOR mPos1;            // +0x40

    int cross_check(unsigned int type, float * is_pos, float * is_normal);
};

extern WORK_MAN_LIST * DAT_004e69e8;
extern classADJ_SCR_LINE DAT_004bd960;

short Dir_get(float x0, float z0, float x1, float z1);
int Dir_diff_get(int dir0, int dir1);
int Vu0_rot_trans_pers_NClip(int * ipos, float * pos, float * q);
float Vu0_distance(float * pos0, float * pos1);

#define ABS(x) ((x) < 0 ? -(x) : (x))

classOBJ_MODEL * classCHARACTER::weapon_throw_search(float * pos0, short dir_y)
{
    WORK_MAN_LIST * pList;
    classCHARACTER * pChr;
    classCHARACTER * pThrow;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_normal;
    sceVu0FVECTOR pos1;
    sceVu0IVECTOR ipos0;
    sceVu0IVECTOR ipos1;
    float dist_em;
    float dist;
    float q;
    int x0;
    int y0;
    int r0;

    dist_em = 3.4028235e38f;
    pThrow = 0;
    for (pList = DAT_004e69e8; pList != 0; pList = pList->mpNext) {
        pChr = pList->mpChr;
        if (!(pChr->mFlag & 4) || (pChr->mFlag & 8) || (pChr->mCondition2 & 0x1000000000UL)) {
            continue;
        }
        sceVu0CopyVector(pos1, pChr->mpMtx[DAT_00432c40[pChr->mRes_group][pChr->mRes_id]->chest_jnt][3]);
        if (ABS(Dir_diff_get(Dir_get(pos0[0], pos0[2], pos1[0], pos1[2]), dir_y)) >= 1024) {
            continue;
        }
        if (Vu0_rot_trans_pers_NClip(ipos0, pos1, &q) == 0) {
            continue;
        }
        pos1[1] += mHeight / 1.5f;
        Vu0_rot_trans_pers_NClip(ipos1, pos1, &q);
        x0 = ipos0[0] - 32768;
        y0 = ipos0[1] - 32768;
        r0 = ipos1[1] - ipos0[1];
        if (x0 * x0 + y0 * y0 >= r0 * r0) {
            continue;
        }
        dist = Vu0_distance(pos0, pos1);
        if (dist_em > dist) {
            Vu0CopyVectorMove(DAT_004bd960.mPos0, pos0);
            Vu0CopyVectorMove(DAT_004bd960.mPos1, pos1);
            if (DAT_004bd960.cross_check(1, is_pos, is_normal) == 0) {
                dist_em = dist;
                pThrow = pChr;
            }
        }
    }
    return (classOBJ_MODEL *)pThrow;
}

#endif
