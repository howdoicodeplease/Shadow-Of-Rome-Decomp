// Recovered from c_efc03_src.cpp: efc_set_particle_move_event at 0x17bb00, 4496 bytes.
// efc set particle move (event)

#ifndef RECOVERED_EFC_SET_PARTICLE_MOVE_EVENT_CPP
#define RECOVERED_EFC_SET_PARTICLE_MOVE_EVENT_CPP

// classEFC_SET_PARTICLE::efc_set_particle_move_event at 0x17bb00, 4496 bytes.
// Per-frame update of a particle emitter: allocates its packet pool on the
// first frame, decides visibility, steps the colour table, fetches the
// parent matrix when connected, runs the wait / emit / rest state machine
// (each emitted particle gets fade timings, a launch speed along a random
// spread and a random start in the emitter box), then moves every live
// particle with the frame's acceleration through the type's mover.

#include "include/vu0.h"

class classEFFECT;

struct EFC_PCKT_SYS {
    unsigned char _pad_0;
    unsigned char vtx_num;         // +0x1
};
typedef EFC_PCKT_SYS classEFC_PCKT_SYS;

struct EFC_PCKT_FADE {
    unsigned char type;            // +0x0
    unsigned char _pad_1;
    unsigned char alpha;           // +0x2
    unsigned char step;            // +0x3
    unsigned short time;           // +0x4
};

struct EFC_PCKT_PARTICLE {
    unsigned char _pad_0[6];
    unsigned char alpha;           // +0x6
    unsigned char fade_out;        // +0x7
    EFC_PCKT_FADE fade;            // +0x8
    unsigned char _pad_e[2];
    sceVu0FVECTOR spd;             // +0x10
    sceVu0FVECTOR pos[1];          // +0x20
};

struct EFC_SET_DATA_PARTICLE {
    unsigned char _pad_0[0xd];
    unsigned char disp_mode;       // +0x0d
    unsigned char _pad_e;
    unsigned char disp_mask;       // +0x0f
    unsigned char _pad_10[0x21 - 0x10];
    unsigned char wind_flag;       // +0x21
    unsigned char _pad_22[2];
    unsigned short count;          // +0x24
    unsigned char _pad_26[0x38 - 0x26];
    unsigned char type;            // +0x38
    unsigned char _pad_39;
    unsigned short num;            // +0x3a
    unsigned short wait;           // +0x3c
    unsigned short rest;           // +0x3e
    unsigned short interval;       // +0x40
    unsigned short fade_in;        // +0x42
    unsigned short fade_time;      // +0x44
    unsigned short fade_out;       // +0x46
    float box_x;                   // +0x48
    float box_y;                   // +0x4c
    float box_z;                   // +0x50
    unsigned short spread_x;       // +0x54
    unsigned short spread_y;       // +0x56
    float spd;                     // +0x58
    float spd_rand;                // +0x5c
    float add;                     // +0x60
    float add_rand;                // +0x64
    float gravity;                 // +0x68
    float gravity_rand;            // +0x6c
};

class classOBJ_MODEL {
public:
    sceVu0FMATRIX mWorld;          // +0x0
    unsigned char _pad_40[8];
    short mDir[3];                 // +0x48
    unsigned char _pad_4e[0xb0 - 0x4e];
    short mAng[2];                 // +0xb0
    unsigned char _pad_b4[0xe0 - 0xb4];
    sceVu0FMATRIX * mpBone_mat;    // +0xe0
};

class classEFC_SET_PARTICLE {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x20 - 0x12];
    unsigned int mRgba;            // +0x20
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char mMode;           // +0x2d
    unsigned char _pad_2e[0x38 - 0x2e];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[4];
    classOBJ_MODEL * mpObj;        // +0x40
    unsigned char _pad_44[4];
    short mDir_x;                  // +0x48
    short mDir_y;                  // +0x4a
    unsigned char _pad_4c[4];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x20];
    sceVu0FVECTOR mSpd;            // +0x80
    EFC_SET_DATA_PARTICLE * mpData; // +0x90
    short mTimer;                  // +0x94
    short mInterval;               // +0x96
    unsigned char mCol_flag;       // +0x98
    unsigned char mCol_add;        // +0x99
    signed char mCol_wait;         // +0x9a
    unsigned char mCol_no;         // +0x9b
    unsigned int * mpCol_tbl;      // +0x9c
    unsigned short mPckt_num;      // +0xa0
    unsigned short mCount;         // +0xa2
    unsigned char _pad_a4[4];
    unsigned char mJnt_no;         // +0xa8
    unsigned char mParent_type;    // +0xa9
    unsigned char _pad_aa[4];
    unsigned short mAlive;         // +0xae
    void efc_set_particle_move_event(void);
};

extern float DAT_004272f0[64];
extern sceVu0FVECTOR DAT_004e74d0;
extern sceVu0FVECTOR DAT_004e74e0;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004e74a5;

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" void Vu0_make_matrix_YXZ(void *, short *);
extern "C" EFC_PCKT_PARTICLE * call(classEFC_PCKT_SYS *);
extern "C" unsigned int move_particle_alpha(classEFC_PCKT_SYS *, float *);
extern "C" unsigned int move_line2_alpha(classEFC_PCKT_SYS *, float *);
extern "C" unsigned int move_line4_alpha(classEFC_PCKT_SYS *, float *);
extern "C" unsigned int move_line8_alpha(classEFC_PCKT_SYS *, float *);

extern unsigned int DAT_004ec274;
#define RAND_STEP() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR_OFS   ((float *)0x70000000)
#define SPR_ROT   ((float (*)[4])0x70000200)
#define SPR_MAT   ((float (*)[4])0x70000240)
#define SPR_ANGLE ((short *)0x70000280)

inline int disp_check(unsigned char mode, unsigned char mask)
{
    if (mode) {
        if (DAT_004ea16c & 0x40000000) {
            if (mode & 2) {
                return 0;
            }
        } else {
            if (mode & 1) {
                return 0;
            }
        }
    }
    if (mask) {
        if (!(unsigned char)~(mask | DAT_004e74a5)) {
            return 0;
        }
    }
    return 1;
}

inline unsigned short spread_calc(unsigned short a, unsigned short r)
{
    if (!(a & 0xf000)) {
        return a & 0xfff;
    } else {
        return (a & 0xfff) + (r & (0xfff >> (12 - (a >> 12))));
    }
}

inline int flag_ck(unsigned char flag, unsigned char mask)
{
    if (flag & mask) {
        return 1;
    }
    return 0;
}

inline void fade_set(EFC_PCKT_PARTICLE * pPckt, unsigned char alpha, unsigned short fin, unsigned short ftime, unsigned short fout)
{
    EFC_PCKT_FADE * pFade = &pPckt->fade;

    if (fin) {
        pPckt->alpha = 0;
        pFade->alpha = alpha;
        if (fin > alpha) {
            pFade->step = 1;
        } else {
            pFade->step = alpha / (unsigned char)fin;
        }
        pFade->time = ftime;
        pFade->type = 0;
    } else {
        pPckt->alpha = alpha;
        if (ftime) {
            pFade->time = ftime;
            pFade->type = 1;
        } else {
            pFade->type = 2;
        }
    }
    if (fout) {
        if (fout > alpha) {
            pPckt->fade_out = 1;
        } else {
            pPckt->fade_out = alpha / (unsigned char)fout;
        }
    } else {
        pPckt->fade_out = alpha;
    }
}

void classEFC_SET_PARTICLE::efc_set_particle_move_event(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_PARTICLE * pPckt;
    int num;
    int ctr;
    unsigned int mat_flag;
    sceVu0FVECTOR add;
    float * pFrnd = DAT_004272f0;

    if (mRno0 == 0) {
        if (!packet_malloc((classEFFECT *)this, mpData->type, mPckt_num, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mStatus |= 1;
        mRno0 = 1;
    }
    pSys = mpSys;
    if (disp_check(mpData->disp_mode, mpData->disp_mask)) {
        mStatus |= 1;
    } else {
        mStatus &= 0xfffe;
    }
    if (flag_ck(mCol_flag, 0x40) && flag_ck(mCol_flag, 0x80)) {
        if (--mCol_wait <= 0) {
            unsigned int no = mCol_no + mCol_add;
            unsigned int max = 0xff >> ((mCol_flag & 0x30) >> 4);
            if (max < no) {
                if (mCol_flag & 0x80) {
                    no = no - max - 1;
                } else {
                    no = max;
                    mCol_flag &= 0xbf;
                }
            }
            mCol_no = no;
            mCol_wait = mCol_flag & 0xf;
        }
        mRgba = (mRgba & 0xff000000) | (mpCol_tbl[mCol_no] & 0xffffff);
    }
    mat_flag = 0;
    if (mpObj) {
        switch (mParent_type & 3) {
        case 1:
            if (((mParent_type >> 2) & 3) == 2) {
                sceVu0CopyMatrix(SPR_MAT, mpObj->mpBone_mat[mJnt_no]);
                mat_flag = 1;
            } else if (((mParent_type >> 2) & 3) == 3) {
                SPR_ANGLE[0] = mpObj->mAng[0];
                SPR_ANGLE[1] = mpObj->mAng[1];
                SPR_ANGLE[2] = 0;
                Vu0_make_matrix_YXZ(SPR_MAT, SPR_ANGLE);
                mat_flag = 1;
            }
            break;
        case 2:
            if (((mParent_type >> 2) & 3) == 2) {
                sceVu0CopyMatrix(SPR_MAT, mpObj->mWorld);
                mat_flag = 1;
            }
            break;
        case 3:
            if (((mParent_type >> 2) & 3) == 2 || ((mParent_type >> 2) & 3) == 3) {
                Vu0_make_matrix_YXZ(SPR_MAT, mpObj->mDir);
                mat_flag = 1;
            }
            break;
        }
    }
    switch (mMode) {
    case 0:
        if ((mTimer = spread_calc(mpData->rest, RAND_STEP())) == 0) {
            mTimer = spread_calc(mpData->wait, RAND_STEP() >> 3);
            mInterval = spread_calc(mpData->interval, RAND_STEP() >> 6);
            mMode = 1;
        } else {
            mMode = 2;
        }
        break;
    case 1:
        if (mInterval == 0) {
            ((int *)SPR_OFS)[0] = ((int *)SPR_OFS)[1] = ((int *)SPR_OFS)[3] = 0;
            SPR_ANGLE[2] = 0;
            num = spread_calc(mpData->num, RAND_STEP());
            if (!num) {
                num = 1;
            }
            do {
                if ((pPckt = call(pSys))) {
                    fade_set(pPckt, ((unsigned char *)this)[0x23],
                             spread_calc(mpData->fade_in, RAND_STEP()),
                             spread_calc(mpData->fade_time, RAND_STEP() >> 3),
                             spread_calc(mpData->fade_out, RAND_STEP() >> 6));
                    SPR_OFS[2] = mpData->spd + mpData->spd_rand * pFrnd[RAND_STEP() & 0x3f];
                    SPR_ANGLE[0] = mDir_x + spread_calc(mpData->spread_x, RAND_STEP() >> 3);
                    SPR_ANGLE[1] = mDir_y + spread_calc(mpData->spread_y, RAND_STEP() >> 6);
                    Vu0_make_matrix_YXZ(SPR_ROT, SPR_ANGLE);
                    sceVu0ApplyMatrix(pPckt->spd, SPR_ROT, SPR_OFS);
                    if (mat_flag) {
                        sceVu0ApplyMatrix(pPckt->spd, SPR_MAT, pPckt->spd);
                    }
                    if (mpData->wind_flag) {
                        Vu0AddVector(pPckt->spd, pPckt->spd, DAT_004e74d0);
                    }
                    Vu0CopyVectorMove(pPckt->pos[0], mPos);
                    pPckt->pos[0][0] += mpData->box_x * (2.0f * pFrnd[(RAND_STEP() >> 3) & 0x3f] - 1.0f);
                    pPckt->pos[0][1] += mpData->box_y * (2.0f * pFrnd[(RAND_STEP() >> 6) & 0x3f] - 1.0f);
                    pPckt->pos[0][2] += mpData->box_z * (2.0f * pFrnd[(RAND_STEP() >> 9) & 0x3f] - 1.0f);
                    for (ctr = pSys->vtx_num - 1; ctr; ctr--) {
                        Vu0CopyVectorMove(pPckt->pos[ctr], pPckt->pos[0]);
                    }
                }
            } while (--num);
            mInterval = spread_calc(mpData->interval, RAND_STEP());
        } else {
            mInterval--;
        }
        if (mpData->count) {
            if (++mCount == mpData->count) {
                mMode = 3;
                break;
            }
        }
        if (--mTimer <= 0) {
            if ((mTimer = spread_calc(mpData->rest, RAND_STEP())) == 0) {
                mTimer = spread_calc(mpData->wait, RAND_STEP() >> 3);
                mInterval = spread_calc(mpData->interval, RAND_STEP() >> 6);
                mMode = 1;
            } else {
                mMode = 2;
            }
        }
        break;
    case 2:
        if (--mTimer <= 0) {
            mTimer = spread_calc(mpData->wait, RAND_STEP() >> 3);
            mInterval = spread_calc(mpData->interval, RAND_STEP() >> 6);
            mMode = 1;
        }
        break;
    case 3:
        if (mAlive == 0) {
            mStatus |= 0x8000;
            return;
        }
        break;
    }
    sceVu0ScaleVector(add, mSpd, mpData->add + mpData->add_rand * pFrnd[RAND_STEP() & 0x3f]);
    if (mat_flag) {
        sceVu0ApplyMatrix(add, SPR_MAT, add);
    }
    if (mpData->wind_flag) {
        Vu0AddVector(add, add, DAT_004e74e0);
    }
    add[1] -= mpData->gravity + mpData->gravity_rand * pFrnd[(RAND_STEP() >> 3) & 0x3f];
    switch (mpData->type) {
    case 0:
        mAlive = move_particle_alpha(pSys, add);
        break;
    case 1:
        mAlive = move_line2_alpha(pSys, add);
        break;
    case 2:
        mAlive = move_line4_alpha(pSys, add);
        break;
    default:
        mAlive = move_line8_alpha(pSys, add);
        break;
    }
}

#endif
