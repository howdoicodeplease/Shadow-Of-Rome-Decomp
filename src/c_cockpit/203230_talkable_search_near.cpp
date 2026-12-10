// Recovered from c_cockpit.cpp: talkable_search_near at 0x203230, 1556 bytes.
// talkable_search_near; dead distance+=10 keeps the break branch shape, abs via ternary

#ifndef RECOVERED_TALKABLE_SEARCH_NEAR_CPP
#define RECOVERED_TALKABLE_SEARCH_NEAR_CPP

#include "include/vu0.h"

#define NEAR_NUM 1

class classCHARACTER;
class classEMNPC_CORE;
struct WORK_MAN_LIST;

struct MODEL_POS {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mPos;            // +0x30
};

class classWEAPON {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1;
    unsigned char mType;           // +0x02
    unsigned char _pad_3[0x20 - 3];
    unsigned long mAttr;           // +0x20
    unsigned char _pad_28[0xe0 - 0x28];
    MODEL_POS * mpModel;           // +0xe0
};

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mType;           // +0x02
    unsigned char _pad_3[0x90 - 3];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0x300 - 0xb4];
    float mHeight;                 // +0x300
    unsigned char _pad_304[0x544 - 0x304];
    classWEAPON * mpEquip;         // +0x544
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST * next;
    void * pObj;
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0x30 - 1];
    unsigned long mAttr;           // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    MODEL_POS * mpModel;           // +0xe0
    unsigned char _pad_e4[0x754 - 0xe4];
    signed char m754;              // +0x754
    signed char m755;              // +0x755
};

class classWORK_MAN {
public:
    unsigned char _pad_0[4];
    WORK_MAN_LIST * mpEm_list;     // +0x04
    WORK_MAN_LIST * mpNpc_list;    // +0x08
    unsigned char _pad_c[0x10 - 0xc];
    WORK_MAN_LIST * mpWeapon_list; // +0x10
};

struct SEARCH_INFO {
    int type;                      // +0x0
    int id;                        // +0x4
    void * pObj;                   // +0x8
    float dist;                    // +0xc
};

extern classWORK_MAN DAT_004e69e0;
extern SEARCH_INFO DAT_004ff87c[];

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);
extern "C" float Vu0_distance(float *, float *);

unsigned char talkable_search_near(float dist_max, unsigned int flg)
{
    WORK_MAN_LIST * pList;
    classEMNPC_CORE * pEm;
    classEMNPC_CORE * pNpc;
    classPLAYER * pPl;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    float dist_xz;
    float dist_y;
    float dist_long;
    int cnt;
    unsigned char i;
    unsigned char j;
    float distance;
    int dir_diff;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    dist_long = 0.0f;
    cnt = flg;
    if (!pPl) {
        return 0;
    }
    j = 0;
    for (i = 0; i < NEAR_NUM - 1; i++) {
        if (dist_long < DAT_004ff87c[i].dist) {
            dist_long = DAT_004ff87c[i].dist;
            j = i;
        }
    }
    pList = DAT_004e69e0.mpEm_list;
    while (pList) {
        pEm = (classEMNPC_CORE *)pList->pObj;
        if ((pEm->mFlag & 4) && !(pEm->mAttr & 0x1000000000) && !(pEm->mAttr & 0x400000000)
            && pEm->m754 == 1 && pEm->m755 == 0) {
            Vu0CopyVector(pos0, pPl->mPos);
            Vu0CopyVectorMove(pos1, pEm->mpModel->mPos);
            pos0[1] = pos1[1] = 0.0f;
            dist_xz = Vu0_distance(pos0, pos1);
            if (dist_xz < dist_max) {
                dir_diff = Dir_diff_get(pPl->mDir_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pEm->mPos[0], pEm->mPos[2]));
                dir_diff = dir_diff < 0 ? -dir_diff : dir_diff;
                if (dir_diff < 683) {
                    dist_y = pPl->mPos[1] - pEm->mpModel->mPos[1];
                    if (!(dist_y <= 20.0f) || dist_y < -200.0f) {
                        pList = pList->next;
                        continue;
                    }
                    distance = dist_max;
                    for (i = 0; i < NEAR_NUM; i++) {
                        if (DAT_004ff87c[cnt].pObj == pEm) {
                            distance += 10.0f;
                            break;
                        }
                    }
                    if (cnt > 0) {
                        if (!(dist_long <= dist_xz)) {
                            DAT_004ff87c[j].pObj = pEm;
                            DAT_004ff87c[j].type = 4;
                            DAT_004ff87c[j].dist = dist_xz;
                        }
                        dist_long = 0.0f;
                        for (i = 0; i < NEAR_NUM; i++) {
                            if (dist_long < DAT_004ff87c[i].dist) {
                                dist_long = DAT_004ff87c[i].dist;
                                j = i;
                            }
                        }
                    } else {
                        DAT_004ff87c[cnt].pObj = pEm;
                        DAT_004ff87c[cnt].type = 4;
                        DAT_004ff87c[cnt].dist = dist_xz;
                        if (dist_long < dist_xz) {
                            dist_long = dist_xz;
                            j = cnt;
                        }
                        cnt++;
                    }
                }
            }
        }
        pList = pList->next;
    }
    pList = DAT_004e69e0.mpNpc_list;
    while (pList) {
        pNpc = (classEMNPC_CORE *)pList->pObj;
        if ((pNpc->mFlag & 4) && !(pNpc->mAttr & 0x1000000000) && !(pNpc->mAttr & 0x400000000)
            && pNpc->m754 == 1 && pNpc->m755 == 0) {
            Vu0CopyVectorMove(pos0, pPl->mPos);
            Vu0CopyVectorMove(pos1, pNpc->mpModel->mPos);
            pos0[1] = pos1[1] = 0.0f;
            dist_xz = Vu0_distance(pos0, pos1);
            if (dist_xz < dist_max) {
                dir_diff = Dir_diff_get(pPl->mDir_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pNpc->mPos[0], pNpc->mPos[2]));
                dir_diff = dir_diff < 0 ? -dir_diff : dir_diff;
                if (dir_diff < 683) {
                    dist_y = pPl->mPos[1] - pNpc->mpModel->mPos[1];
                    if (!(dist_y <= 20.0f) || dist_y < -200.0f) {
                        pList = pList->next;
                        continue;
                    }
                    distance = dist_max;
                    for (i = 0; i < NEAR_NUM; i++) {
                        if (DAT_004ff87c[cnt].pObj == pNpc) {
                            distance += 10.0f;
                            break;
                        }
                    }
                    if (cnt > 0) {
                        if (!(dist_long <= dist_xz)) {
                            DAT_004ff87c[j].pObj = pNpc;
                            DAT_004ff87c[j].type = 4;
                            DAT_004ff87c[j].dist = dist_xz;
                        }
                        dist_long = 0.0f;
                        for (i = 0; i < NEAR_NUM; i++) {
                            if (dist_long < DAT_004ff87c[i].dist) {
                                dist_long = DAT_004ff87c[i].dist;
                                j = i;
                            }
                        }
                    } else {
                        DAT_004ff87c[cnt].pObj = pNpc;
                        DAT_004ff87c[cnt].type = 4;
                        DAT_004ff87c[cnt].dist = dist_xz;
                        if (dist_long < dist_xz) {
                            dist_long = dist_xz;
                            j = cnt;
                        }
                        cnt++;
                    }
                }
            }
        }
        pList = pList->next;
    }
    return cnt - flg;
}

#endif
