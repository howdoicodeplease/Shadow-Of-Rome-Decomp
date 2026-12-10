// Recovered from em31.cpp: em31_attack_double_stream at 0x3a7d50, 2092 bytes.
// em31 double stream attack

// Recovered from em31.cpp: em31_attack_double_stream at 0x3a7d50,
// 2092 bytes.
// The two em31s jump to either side of the arena and sweep it with streams
// from their mouths. State 0 picks route node 0 or 4, whichever is further
// from the target, offsets it 100 sideways by enemy (49 or its partner) and
// sets the facing and the sweep direction. State 1 jumps to that point, state
// 2 flies and lands, state 3 continues only while both partners are still
// in the combined attack, states 4 and 5 wind up (with the breath sound)
// and state 6 sweeps for 120 frames, turning back 512 either side of the
// facing.

#ifndef RECOVERED_EM31_ATTACK_DOUBLE_STREAM_CPP
#define RECOVERED_EM31_ATTACK_DOUBLE_STREAM_CPP

#include "include/vu0.h"

struct EMPLOT_EMR_NODE_WORK {
    char pad0[0x20];
    float mPos[4];                  // +0x20
};

class classENEMY_PLOT;
struct EMPLOT_EMR_COURSE_WORK;
class classWORK_MAN;
class classPLAYER;

struct MOTION_DATA {
    char pad0[0xb0];
    unsigned short mFrame_max;      // +0xb0
};

struct EM31_PARTNER {
    char pad0[0x15];
    unsigned char mCombi_flag;      // +0x15
};

struct GAME_STATE {
    char pad0[4];
    short mStream_timer;            // +0x4
    char pad0b[8 - 6];
    unsigned char m8;
    char pad1[0xc - 9];
    unsigned char m12;
    unsigned char m13;
    char pad2[0x14 - 0xe];
    short mAtk_dir;                 // +0x14
    char pad3[0x1c - 0x16];
    EM31_PARTNER *mpPartner;        // +0x1c
    char pad3a[0x24 - 0x20];
    EMPLOT_EMR_COURSE_WORK *mpCourse; // +0x24
    EMPLOT_EMR_NODE_WORK *mpNode;   // +0x28
    short mStream_spd;              // +0x2c
    short mRound_dir;               // +0x2e
    sceVu0FVECTOR mTgt_pos;         // +0x30
    char pad4[0x45 - 0x40];
    unsigned char m45;
    char pad5[0x48 - 0x46];
    unsigned char m48;
};

class classADJ_SCR_MAN;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
    char pad0[0x34 - 4];
    int m34;
};

struct EM31_PARTS {
    char pad0[0x2b0];
    sceVu0FVECTOR mMouth_pos;       // +0x2b0
};

class classEMNPC_CORE {
public:
    char pad0[2];
    unsigned char mId;
    char pad1[0x20 - 3];
    unsigned long long m20;
    char pad2[0x90 - 0x28];
    sceVu0FVECTOR mPos;
    sceVu0FVECTOR mOld_pos;
    char pad3[0xb2 - 0xb0];
    short mB2;
    char pad4a[0xe0 - 0xb4];
    EM31_PARTS *mpParts;            // +0xe0
    char pad4[0x210 - 0xe4];
    MOTION_DATA *mpMotion_data;     // +0x210
    char pad4b[0x21c - 0x214];
    classMOTION_SPLINE *mpMotion;
    char pad5[0x240 - 0x220];
    float mSpd_x;                   // +0x240
    float mSpd_y;                   // +0x244
    float mSpd_z;                   // +0x248
    char pad5b[0x254 - 0x24c];
    float mAcc_y;                   // +0x254
    char pad5c[0x4c8 - 0x258];
    signed char mJump_flag;
    char pad6[0x4cd - 0x4c9];
    signed char mMuteki_flag;
    char pad6b[0x514 - 0x4ce];
    classEMNPC_CORE *mpTarget;      // +0x514
    char pad7[0x71d - 0x518];
    unsigned char mAttack_hit_flag; // +0x71d
    char pad7b[0x730 - 0x71e];
    signed char m730;
    char pad8[0x738 - 0x731];
    unsigned char mEmnpc_rno0;      // +0x738
    unsigned char mEmnpc_rno1;      // +0x739
    char pad8b[0x73b - 0x73a];
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classENEMY_PLOT DAT_00556a10;
extern classADJ_SCR_MAN DAT_004c8a60;
extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" EMPLOT_EMR_NODE_WORK *node_work_get_id(classENEMY_PLOT *, EMPLOT_EMR_COURSE_WORK *, int);
extern "C" float Vu0_distance(float *, float *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void Dir_move(short *, short, short);
int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *, float *, float *, float (*)[4], float (*)[4]);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_attack_param_init(classEMNPC_CORE *, int, int);
extern "C" int Dir_diff_get(int, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

void em31_attack_double_stream(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl;
    EMPLOT_EMR_NODE_WORK *pEnw0;
    EMPLOT_EMR_NODE_WORK *pEnw1;
    sceVu0FVECTOR tgtvec;
    sceVu0FVECTOR ofsvec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;
    float dist0;
    float dist1;
    int dir;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->mAttack_hit_flag = 0;
        DAT_004b1f4c->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_set(2747, 64);
        pEnw0 = node_work_get_id(&DAT_00556a10, DAT_004b1f4c->mpCourse, 0);
        dist0 = Vu0_distance(pEm->mpTarget->mPos, pEnw0->mPos);
        pEnw1 = node_work_get_id(&DAT_00556a10, DAT_004b1f4c->mpCourse, 4);
        dist1 = Vu0_distance(pEm->mpTarget->mPos, pEnw1->mPos);
        if (dist0 > dist1) {
            DAT_004b1f4c->mpNode = pEnw0;
            sceVu0CopyVector(tgtvec, pEnw0->mPos);
            tgtvec[0] += (pEm->mId == 49) ? 100.0f : -100.0f;
            DAT_004b1f4c->mRound_dir = 2048;
            DAT_004b1f4c->mStream_spd = (pEm->mId == 49) ? -64 : 64;
        } else {
            DAT_004b1f4c->mpNode = pEnw1;
            sceVu0CopyVector(tgtvec, pEnw1->mPos);
            tgtvec[0] += (pEm->mId == 49) ? -100.0f : 100.0f;
            DAT_004b1f4c->mRound_dir = 0;
            DAT_004b1f4c->mStream_spd = (pEm->mId == 49) ? -64 : 64;
        }
        sceVu0CopyVector(DAT_004b1f4c->mTgt_pos, tgtvec);
        pEm->m730 |= 1;
        break;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->m73b++;
            pEm->mJump_flag = 1;
            se_call_setid_com(0x242f0600, (unsigned int)pEm, 2, pEm->mId, pEm->mPos, 0, 0, 0);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2748, 0x40000);
            sceVu0SubVector(ofsvec, DAT_004b1f4c->mTgt_pos, pEm->mPos);
            pEm->mSpd_x = ofsvec[0] / (unsigned int)pEm->mpMotion_data->mFrame_max;
            pEm->mSpd_z = ofsvec[2] / (unsigned int)pEm->mpMotion_data->mFrame_max;
            pEm->mSpd_y = 50.0f;
            pEm->mAcc_y = -(pEm->mSpd_y / ((unsigned int)pEm->mpMotion_data->mFrame_max / 2));
        }
        break;
    case 2:
        pEm->mpMotion->m34 |= 8;
        pEm->m730 |= 1;
        Dir_move(&pEm->mB2, DAT_004b1f4c->mRound_dir, 128);
        pEm->mPos[0] += pEm->mSpd_x;
        pEm->mPos[1] += pEm->mSpd_y;
        pEm->mPos[2] += pEm->mSpd_z;
        pEm->mSpd_y += pEm->mAcc_y;
        sceVu0CopyVector(tgtvec, pEm->mPos);
        tgtvec[1] = pEm->mOld_pos[1];
        if (pEm->mJump_flag &&
            Adj_scr_floor_height_check_main(&DAT_004c8a60, tgtvec, pEm->mPos, &is_pos, &is_norm)) {
            pEm->m73b++;
            pEm->mJump_flag = 0;
            sceVu0CopyVector(pEm->mPos, is_pos);
            pEm->mpMotion->m34 &= ~8;
            pEm->mSpd_x = pEm->mSpd_y = pEm->mSpd_z = 0.0f;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2741, 0x40000);
        }
        break;
    case 3:
        if (pEm->mpMotion->v1(0) != 0) {
            if (DAT_004b1f4c->mpPartner->mCombi_flag != 1) {
                DAT_004b1f4c->m8 = 0;
                DAT_004b1f4c->m13 = 0;
                DAT_004b1f4c->m12 = 0;
                break;
            }
            if (pEm->mEmnpc_rno0 != 1 || pEm->mEmnpc_rno1 != 9) {
                DAT_004b1f4c->m8 = 0;
                DAT_004b1f4c->m13 = 0;
                DAT_004b1f4c->m12 = 0;
                break;
            }
            pEm->m73b++;
            com_wep_ex_motion_set(pEm, 0, 0);
            if (pEm->mId == 49) {
                pEm->mpMotion->frame_set(0x70ac0, 64);
            } else {
                pEm->mpMotion->frame_set(0x70abf, 64);
                se_call_setid_com(0x2b31090b, (unsigned int)pEm, 2, pEm->mId, pEm->mpParts->mMouth_pos, 0, 0, 0);
            }
        }
        break;
    case 4:
        if (frame_no_get(pEm->mpMotion, 0) >= 40) {
            pEm->m73b++;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(0x1408ba, 64);
            if (pEm->mId == 49) {
                se_call_setid_com(0x2b31090b, (unsigned int)pEm, 2, pEm->mId, pEm->mpParts->mMouth_pos, 0, 0, 0);
            }
        }
        break;
    case 5:
        if (pEm->mpMotion->v1(0) != 0 || (seq_get(pEm->mpMotion, 0) & 0x40000)) {
            pEm->m73b++;
            DAT_004b1f4c->mStream_timer = 120;
            com_attack_param_init(pEm, 1, 16);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2612, 64);
        }
        break;
    case 6:
        if (DAT_004b1f4c->mStream_timer) {
            DAT_004b1f4c->mStream_timer--;
        }
        pEm->mB2 -= DAT_004b1f4c->mStream_spd;
        dir = Dir_diff_get(DAT_004b1f4c->mRound_dir, pEm->mB2);
        if (ABS(dir) >= 512) {
            DAT_004b1f4c->mStream_spd = -DAT_004b1f4c->mStream_spd;
            se_call_setid_com(0x2231090a, (unsigned int)pEm, 2, pEm->mId, pEm->mpParts->mMouth_pos, 0, 0, 0);
        }
        if (DAT_004b1f4c->mStream_timer == 0) {
            DAT_004b1f4c->m8 = 0;
            DAT_004b1f4c->m13 = 0;
            DAT_004b1f4c->m12 = 0;
        }
        break;
    default:
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1f4c->m8 = 0;
            DAT_004b1f4c->m13 = 0;
            DAT_004b1f4c->m12 = 0;
        }
        break;
    }
}

#endif
