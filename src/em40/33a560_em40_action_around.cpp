// Recovered from em40.cpp: em40_action_around at 0x33a560, 1168 bytes.
// group3 clean C

#ifndef RECOVERED_EM40_ACTION_AROUND_CPP
#define RECOVERED_EM40_ACTION_AROUND_CPP

#include "include/vu0.h"

class classCHARACTER {
public:
    char pad0[0x90];
    float mPos[4];
};

struct EM40_FREE {
    unsigned char _pad_0[6];
    short mAround_dir;              // +0x6
    float mAround_dist;             // +0x8
    float mAround_rate;             // +0xc
    unsigned char _pad_10[7];
    signed char mAround_rno;        // +0x17
};

class classEMNPC_EX {
public:
    char pad0[0x90];
    float mPos[4];                  // +0x90
    char pad1a[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    char pad1b[0x4c4 - 0xb4];
    int m4c4;                       // +0x4c4
    char pad2[0x9a0 - 0x4c8];
    EM40_FREE mFree;                // +0x9a0
};

struct TASK_WORK {
    char pad0[0x14];
    unsigned char m14;              // +0x14
    char pad1[0x39 - 0x15];
    unsigned char m39;              // +0x39
    char pad2[2];
    int m3c;                        // +0x3c
    int m40;                        // +0x40
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;       // +0x631
    char pad1[0x684 - 0x632];
    signed char m684;               // +0x684
    signed char m685;               // +0x685
    char pad2[0x69c - 0x686];
    classCHARACTER *mpCharacter_target; // +0x69c
    char pad3[0xb54 - 0x6a0];
    TASK_WORK *mpTask;              // +0xb54
};

extern int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" float sqrtf(float);
void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
void Human_move_type_set(classEMNPC_EX *, classEM_CONTROLLER *);
int Human_move_rot_spd_get(classEMNPC_EX *, classEM_CONTROLLER *);
void Vu0_make_matrix_Y(float (*)[4], short);
int Dir_get(float, float, float, float);
int Dir_move(short *, short, short);
int Dir_diff_get(int, int);
void smooth_walk_init(classEMNPC_EX *, classEM_CONTROLLER *, short);
int smooth_walk_move(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void sceVu0Normalize(float *, float *);
extern "C" void sceVu0InterVector(float *, float *, float *, float);

static inline float dist_get(float *a, float *b)
{
    float dx = a[0] - b[0];
    float dz = a[2] - b[2];

    return sqrtf(dx * dx + dz * dz);
}

void em40_action_around(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classCHARACTER *pChr;
    EM40_FREE *pFree;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR vec;
    sceVu0FVECTOR tmp;
    float dist;
    float diff;
    float rate;
    short rot;
    short dir;
    short ddir;
    short rdir;
    float adist;
    int addir;
    int ival;

    pChr = pCtrl->mpCharacter_target;
    pFree = &pEm->mFree;
    if (!pChr) {
        Human_action_end(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pCtrl->m684 == 3 && pCtrl->m685 - 64 == 1) {
            pCtrl->mTask_rno1 = pFree->mAround_rno;
            em40_action_around(pEm, pCtrl);
            return;
        }
        Human_move_type_set(pEm, pCtrl);
        switch (pCtrl->mpTask->m39) {
        case 0:
            pFree->mAround_dist = Vu0IntToFloat(pCtrl->mpTask->m40);
            break;
        case 1:
            pFree->mAround_dist = dist_get(pEm->mPos, pChr->mPos);
            break;
        default:
            pFree->mAround_dist = 300.0f;
            break;
        }
        switch (pCtrl->mpTask->m3c) {
        case 0:
            pFree->mAround_dir = 1024;
            break;
        case 1:
            pFree->mAround_dir = -1024;
            break;
        case 2:
            if (RAND_STEP() & 1) {
                rdir = 1024;
            } else {
                rdir = -1024;
            }
            pFree->mAround_dir = rdir;
            break;
        default:
            pFree->mAround_dir = 1024;
            break;
        }
        pFree->mAround_rate = 1.0f;
        pFree->mAround_rno = 1;
        pCtrl->mTask_rno1++;
    case 1:
        Vu0_make_matrix_Y(mat, pFree->mAround_dir);
        sceVu0SubVector(vec, pChr->mPos, pEm->mPos);
        sceVu0ApplyMatrix(vec, mat, vec);
        sceVu0Normalize(vec, vec);
        dist = dist_get(pEm->mPos, pChr->mPos);
        diff = pFree->mAround_dist - dist;
        if (dist < 0.0f) {
            adist = -dist;
        } else {
            adist = dist;
        }
        if (adist > 5.0f) {
            if (diff > 0.0f && pEm->m4c4 == 0) {
                sceVu0SubVector(tmp, pEm->mPos, pChr->mPos);
                sceVu0Normalize(tmp, tmp);
                rate = dist / pFree->mAround_dist;
                if (rate < pFree->mAround_rate) {
                    rate = pFree->mAround_rate;
                }
                sceVu0InterVector(vec, vec, tmp, rate);
                pFree->mAround_rate -= 0.001f;
                if (pFree->mAround_rate < 0.5f) {
                    pFree->mAround_rate = 0.5f;
                }
            } else {
                sceVu0SubVector(tmp, pChr->mPos, pEm->mPos);
                sceVu0Normalize(tmp, tmp);
                sceVu0AddVector(vec, vec, tmp);
                pFree->mAround_rate = 1.0f;
            }
        } else {
            pFree->mAround_rate = 1.0f;
        }
        if (dist > pFree->mAround_dist / 4.0f) {
            rot = Human_move_rot_spd_get(pEm, pCtrl);
            dir = Dir_get(0.0f, 0.0f, vec[0], vec[2]);
            Dir_move(&pEm->mDir_y, dir, rot);
            if (pCtrl->mpTask->m14 == 0) {
                ddir = Dir_diff_get(pEm->mDir_y, dir);
                if (ddir < 0) {
                    addir = -ddir;
                } else {
                    addir = ddir;
                }
                if (addir > 192) {
                    smooth_walk_init(pEm, pCtrl, ddir);
                    pCtrl->mTask_rno1 = 10;
                    pFree->mAround_rno = 10;
                }
            }
        }
        break;
    case 10:
        if (smooth_walk_move(pEm, pCtrl)) {
            pCtrl->mTask_rno1 = 1;
            pFree->mAround_rno = 1;
        }
        break;
    }
}

#endif
