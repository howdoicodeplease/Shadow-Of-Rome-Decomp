// Recovered from em40.cpp: em40_move_approach_core at 0x33ab70, 972 bytes.
// group 1: em40 approach turn

#ifndef RECOVERED_EM40_MOVE_APPROACH_CORE_CPP
#define RECOVERED_EM40_MOVE_APPROACH_CORE_CPP

// Recovered from em40.cpp: em40_move_approach_core at 0x33ab70, 972 bytes.
// Turns em40 toward its destination. With a clear line of sight it heads
// straight for dst_pos (turning twice as fast when close) and keeps the
// route search running; otherwise it follows the route search, or gives
// up (returns 1) when the destination area cannot be reached. Close to
// the goal the turn speed is raised so the turn finishes before arrival.

#include "include/vu0.h"

class classEM_SHARING;
class classWORLD_MAP;
class classAVOID_OBJ;
class classAVOID_OBJ_MAN;
class classEMNPC_CORE;

struct EM_RES_INFO {
    unsigned char _pad_0[0xa];
    unsigned char sight_jnt;        // +0xa
};

extern EM_RES_INFO **DAT_00432c40[];

class classEMNPC_EX {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;       // +0x8
    unsigned char mRes_id;          // +0x9
    unsigned char _pad_a[0x16];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mB2;                      // +0xb2
    unsigned char _pad_b4[0x410];
    int mScr_adj_flag;              // +0x4c4
    unsigned char _pad_4c8[0x274];
    float mMove_spd;                // +0x73c
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x648];
    classEM_SHARING *mpSharing_class;   // +0x648
    float mSight_dist;                  // +0x64c
    unsigned char _pad_650[4];
    short mSight_ang_x;                 // +0x654
    short mSight_ang_y;                 // +0x656
    unsigned char _pad_658[0x534];
    short mTask_move_adj_dir;           // +0xb8c
    unsigned char _pad_b8e;
    signed char mMove_task_continue_flag;   // +0xb8f
};

extern char DAT_00556c50[];
extern char DAT_00526f50[];
extern char DAT_00526f20[];

float Vu0_distance(float *a, float *b);
int Human_move_rot_spd_get(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
extern "C" int avoid_check__18classAVOID_OBJ_MANFP14classAVOID_OBJ(void *, void *);
int em_sight_check(classEMNPC_CORE *pEm, float *pos, int dir, float *tgt, float dist, int ang_y, int ang_x, int flag, unsigned char jnt);
short Dir_get(float x0, float z0, float x1, float z1);
extern "C" void route_search_continue__15classEM_SHARINGFiPfiPf(classEM_SHARING *, int, float *, int, float *);
extern "C" int route_search__15classEM_SHARINGFPfiPfiPf(classEM_SHARING *, float *, int, float *, int, float *);
extern "C" int route_area_same_make__13classROUTE_MANFiPfiPf(void *, int, float *, int, float *);
extern "C" int route_area_num_get__13classWORLD_MAPFi(void *, int);
int Dir_diff_get(int dir, int tgt);
int Dir_move(short *pDir, short tgt_dir, short add_dir);

#define ABS(x) ((x) < 0 ? -(x) : (x))

int em40_move_approach_core(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl, float *dst_pos, int dst_area, float *now_dst)
{
    short tdir;
    short dir_diff;
    int rot_spd;
    float dist;
    float tdist;
    sceVu0FVECTOR next_pos;
    sceVu0FVECTOR vec0;
    int jnt_no;

    pEm->mCondition |= 2;
    sceVu0CopyVector(now_dst, dst_pos);
    dist = Vu0_distance(pEm->mPos, dst_pos);
    rot_spd = Human_move_rot_spd_get(pEm, pCtrl);
    if (!avoid_check__18classAVOID_OBJ_MANFP14classAVOID_OBJ(DAT_00556c50, (char *)pEm + 0x7f0)) {
        if (*(short *)((char *)pEm + 0x854) < 30) {
            *(short *)((char *)pEm + 0x854) = 0;
        }
    }
    *(int *)((char *)pEm + 0x850) = 0;
    *(short *)((char *)pEm + 0x854) = 0;
    jnt_no = DAT_00432c40[pEm->mRes_group][pEm->mRes_id]->sight_jnt;
    sceVu0CopyVector(vec0, pEm->mPos);
    vec0[1] += 10.0f;
    if (em_sight_check((classEMNPC_CORE *)pEm, vec0, pEm->mB2, dst_pos, pCtrl->mSight_dist,
                       pCtrl->mSight_ang_y, pCtrl->mSight_ang_x, 1, 0) &&
        pEm->mScr_adj_flag == 0) {
        tdir = Dir_get(pEm->mPos[0], pEm->mPos[2], dst_pos[0], dst_pos[2]);
        if (dist < 300.0f) {
            rot_spd *= 2;
        }
        if (pCtrl->mpSharing_class) {
            route_search_continue__15classEM_SHARINGFiPfiPf(pCtrl->mpSharing_class, -1, pEm->mPos, dst_area, dst_pos);
        }
    } else if (pCtrl->mpSharing_class &&
               route_search__15classEM_SHARINGFPfiPfiPf(pCtrl->mpSharing_class, next_pos, -1, pEm->mPos, dst_area, dst_pos) > 0) {
        tdir = Dir_get(pEm->mPos[0], pEm->mPos[2], next_pos[0], next_pos[2]);
        sceVu0CopyVector(now_dst, next_pos);
    } else {
        tdir = Dir_get(pEm->mPos[0], pEm->mPos[2], dst_pos[0], dst_pos[2]);
        if (route_area_same_make__13classROUTE_MANFiPfiPf(DAT_00526f50, -1, pEm->mPos, dst_area, dst_pos) <= 0 &&
            pCtrl->mMove_task_continue_flag == 0 &&
            route_area_num_get__13classWORLD_MAPFi(DAT_00526f20, dst_area)) {
            return 1;
        }
    }
    if (dist < 100.0f) {
        tdir = Dir_get(pEm->mPos[0], pEm->mPos[2], dst_pos[0], dst_pos[2]);
        tdist = dist / pEm->mMove_spd;
        dir_diff = ABS(Dir_diff_get(pEm->mB2, tdir));
        if (!(tdist < 1.0f)) {
            dir_diff /= (short)tdist;
            rot_spd = (dir_diff < rot_spd) ? rot_spd : dir_diff;
            if (rot_spd > 128) {
                rot_spd = 128;
            }
        }
    }
    Dir_move(&pEm->mB2, (tdir + pCtrl->mTask_move_adj_dir) & 0xfff, rot_spd);
    return 0;
}

#endif
