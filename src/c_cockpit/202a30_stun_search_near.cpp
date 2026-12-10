// Recovered from c_cockpit.cpp: stun_search_near at 0x202a30, 2044 bytes.
// stun_search_near; inline line check with ABS macro (call evaluated 3x), jnt_no local

#ifndef RECOVERED_STUN_SEARCH_NEAR_CPP
#define RECOVERED_STUN_SEARCH_NEAR_CPP

#include "include/vu0.h"

#define NEAR_NUM 1
#define ABS(x) ((x) < 0 ? -(x) : (x))

class classADJ_SCR_MAN;

class classCHARACTER {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[7];
    unsigned char mRes_group;      // +0x08
    unsigned char mRes_id;         // +0x09
    unsigned char _pad_a[0x30 - 0xa];
    unsigned long mCondition2;     // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    sceVu0FMATRIX * mpWmat;        // +0xe0
    unsigned char _pad_e4[0x514 - 0xe4];
    classCHARACTER * mpStun_target; // +0x514
};
typedef classCHARACTER classPLAYER;

struct WORK_MAN_LIST {
    WORK_MAN_LIST * next;
    classCHARACTER * pChr;
};

class classWORK_MAN {
public:
    unsigned char _pad_0[4];
    WORK_MAN_LIST * mpEm_list;     // +0x04
    WORK_MAN_LIST * mpNpc_list;    // +0x08
};

struct SEARCH_INFO {
    int type;                      // +0x0
    int id;                        // +0x4
    void * pObj;                   // +0x8
    float dist;                    // +0xc
};

extern classWORK_MAN DAT_004e69e0;
extern SEARCH_INFO DAT_004ff87c[];
extern unsigned char ** DAT_00432c40[];
extern classADJ_SCR_MAN DAT_004c8a60;
extern unsigned char DAT_005039ec;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" float Vu0_distance(float *, float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);

static inline int stun_line_check(classPLAYER * pPl, classCHARACTER * pChr)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR pos2;
    if (ABS(Dir_diff_get(pPl->mDir_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pChr->mPos[0], pChr->mPos[2]))) < 1024) {
        int jnt_no;
        jnt_no = DAT_00432c40[pChr->mRes_group][pChr->mRes_id][13];
        Vu0CopyVectorMove(pos, pChr->mpWmat[jnt_no][3]);
        jnt_no = DAT_00432c40[pPl->mRes_group][pPl->mRes_id][10];
        Vu0CopyVectorMove(pos2, pPl->mpWmat[jnt_no][3]);
        if (!Adj_scr_line_check(&DAT_004c8a60, 1, pos, pos2, 0, 0)) {
            return 0;
        }
    }
    return -1;
}

unsigned char stun_search_near(float dist, unsigned int cnt)
{
    WORK_MAN_LIST * pList;
    classCHARACTER * pChr;
    float wep_dist;
    float dd;
    unsigned int stun_cnt;
    float dist_long;
    unsigned char i;
    unsigned char j;
    classPLAYER * pPl;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR pos2;
    int jnt_no;

    stun_cnt = cnt;
    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (!pPl) {
        return 0;
    }
    dist_long = 0.0f;
    j = 0;
    for (i = 0; i < NEAR_NUM - 1; i++) {
        if (dist_long < DAT_004ff87c[i].dist) {
            dist_long = DAT_004ff87c[i].dist;
            j = i;
        }
    }
    pList = DAT_004e69e0.mpNpc_list;
    while (pList) {
        pChr = pList->pChr;
        if ((pChr->mFlag & 4) && (pChr->mCondition2 & 0x100000000)) {
            jnt_no = DAT_00432c40[pChr->mRes_group][pChr->mRes_id][13];
            sceVu0CopyVector(pos, pChr->mpWmat[jnt_no][3]);
            Vu0CopyVectorMove(pos2, pPl->mPos);
            dd = pos[1] - pos2[1];
            if (dd < 100.0f && !(dd <= -100.0f)) {
                pos2[1] = pos[1] = 0.0f;
                wep_dist = Vu0_distance(pos2, pos);
                if (wep_dist < dist && !stun_line_check(pPl, pChr)) {
                    pPl->mpStun_target = pChr;
                    if (stun_cnt) {
                        DAT_004ff87c[j].pObj = pChr;
                        DAT_004ff87c[j].type = 3;
                        DAT_004ff87c[j].id = 0xb00;
                        DAT_004ff87c[j].dist = wep_dist;
                        dist_long = 0.0f;
                        for (i = 0; i < NEAR_NUM; i++) {
                            if (dist_long < DAT_004ff87c[i].dist) {
                                dist_long = DAT_004ff87c[i].dist;
                                j = i;
                            }
                        }
                    } else {
                        DAT_004ff87c[stun_cnt].pObj = pChr;
                        DAT_004ff87c[stun_cnt].type = 3;
                        DAT_004ff87c[stun_cnt].id = 0xb00;
                        DAT_004ff87c[stun_cnt].dist = wep_dist;
                        if (dist_long < wep_dist) {
                            dist_long = wep_dist;
                            j = stun_cnt;
                        }
                        stun_cnt++;
                    }
                    DAT_005039ec = 1;
                }
            }
        }
        pList = pList->next;
    }
    pList = DAT_004e69e0.mpEm_list;
    while (pList) {
        pChr = pList->pChr;
        if ((pChr->mFlag & 4) && (pChr->mCondition2 & 0x100000000)) {
            jnt_no = DAT_00432c40[pChr->mRes_group][pChr->mRes_id][13];
            Vu0CopyVectorMove(pos, pChr->mpWmat[jnt_no][3]);
            wep_dist = Vu0_distance(pPl->mPos, pos);
            if (wep_dist < dist && !stun_line_check(pPl, pChr)) {
                pPl->mpStun_target = pChr;
                if (stun_cnt) {
                    DAT_004ff87c[j].pObj = pChr;
                    DAT_004ff87c[j].type = 3;
                    DAT_004ff87c[j].id = 0xb00;
                    DAT_004ff87c[j].dist = wep_dist;
                    dist_long = 0.0f;
                    for (i = 0; i < NEAR_NUM; i++) {
                        if (dist_long < DAT_004ff87c[i].dist) {
                            dist_long = DAT_004ff87c[i].dist;
                            j = i;
                        }
                    }
                } else {
                    DAT_004ff87c[stun_cnt].pObj = pChr;
                    DAT_004ff87c[stun_cnt].type = 3;
                    DAT_004ff87c[stun_cnt].id = 0xb00;
                    DAT_004ff87c[stun_cnt].dist = wep_dist;
                    if (dist_long < wep_dist) {
                        dist_long = wep_dist;
                        j = stun_cnt;
                    }
                    stun_cnt++;
                }
                DAT_005039ec = 1;
            }
        }
        pList = pList->next;
    }
    return stun_cnt - cnt;
}

#endif
