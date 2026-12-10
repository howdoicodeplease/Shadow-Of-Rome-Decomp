// Recovered from c_cockpit.cpp: object_search_near at 0x203850, 1408 bytes.
// object_search_near; 8u subtract keeps -8 unfolded from gp table base

#ifndef RECOVERED_OBJECT_SEARCH_NEAR_CPP
#define RECOVERED_OBJECT_SEARCH_NEAR_CPP

#include "include/vu0.h"

#define NEAR_NUM 1

class classCHARACTER;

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
    unsigned char _pad_a0[0x300 - 0xa0];
    float mHeight;                 // +0x300
    unsigned char _pad_304[0x544 - 0x304];
    classWEAPON * mpEquip;         // +0x544
};

class classOM {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0xe0 - 1];
    MODEL_POS * mpModel;           // +0xe0
    unsigned char _pad_e4[0x696 - 0xe4];
    unsigned char mItem_no;        // +0x696
    unsigned char mKey_flag;       // +0x697
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST * next;
    void * pObj;
};

struct ITEM_TBL {
    unsigned int mFlag;
    unsigned int _pad_4;
};

class classWORK_MAN {
public:
    unsigned char _pad_0[0x10];
    WORK_MAN_LIST * mpWeapon_list; // +0x10
    unsigned char _pad_14[0x20 - 0x14];
    WORK_MAN_LIST * mpOm_list;     // +0x20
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
extern ITEM_TBL DAT_004bda04[];
extern unsigned char DAT_004b0d28[] __attribute__((section(".sdata")));
extern unsigned char DAT_005039ec;
extern "C" float Vu0_distance(float *, float *);

unsigned char object_search_near(float dist_max, unsigned int flg)
{
    WORK_MAN_LIST * pList;
    classOM * pOm;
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
    pList = DAT_004e69e0.mpOm_list;
    while (pList) {
        pOm = (classOM *)pList->pObj;
        if ((pOm->mFlag & 4) && pOm->mKey_flag) {
            switch (pPl->mType & 0x10) {
            case 0:
                i = DAT_004bda04[pOm->mItem_no].mFlag & 1;
                break;
            case 16:
                i = (DAT_004bda04[pOm->mItem_no].mFlag >> 1) & 1;
                break;
            }
            if (i == 0) {
                pList = pList->next;
                continue;
            }
            dist_y = pPl->mPos[1] + pPl->mHeight / 2.0f - pOm->mpModel->mPos[1];
            if (!(dist_y <= 30.0f + pPl->mHeight / 2.0f) || dist_y < -pPl->mHeight / 2.0f - 30.0f) {
                pList = pList->next;
                continue;
            }
            Vu0CopyVector(pos0, pPl->mPos);
            Vu0CopyVectorMove(pos1, pOm->mpModel->mPos);
            pos0[1] = pos1[1] = 0.0f;
            dist_xz = Vu0_distance(pos0, pos1);
            distance = dist_max;
            for (i = 0; i < NEAR_NUM; i++) {
                if (DAT_004ff87c[cnt].pObj == pOm) {
                    distance += 10.0f;
                    break;
                }
            }
            if (dist_xz < distance) {
                switch (pOm->mItem_no) {
                case 17:
                case 18:
                case 21:
                case 22:
                case 23:
                case 26:
                case 24:
                case 27:
                case 28:
                case 133:
                case 134:
                case 135:
                case 136:
                case 137:
                case 138:
                    if (cnt > 0) {
                        DAT_004ff87c[j].pObj = pOm;
                        DAT_004ff87c[j].type = 2;
                        DAT_004ff87c[j].dist = dist_xz;
                        dist_long = 0.0f;
                        for (i = 0; i < NEAR_NUM - 1; i++) {
                            if (dist_long < DAT_004ff87c[i].dist) {
                                dist_long = DAT_004ff87c[i].dist;
                                j = i;
                            }
                        }
                    } else {
                        DAT_004ff87c[cnt].pObj = pOm;
                        DAT_004ff87c[cnt].type = 2;
                        DAT_004ff87c[cnt].dist = dist_xz;
                        if (dist_long < dist_xz) {
                            dist_long = dist_xz;
                            j = cnt;
                        }
                        cnt++;
                    }
                    DAT_005039ec = 1;
                    break;
                case 8:
                case 9:
                case 10:
                    if (pPl->mType == DAT_004b0d28[pOm->mItem_no - 8u]) {
                        break;
                    }
                default:
                    if (cnt > 0) {
                        if (!(dist_long <= dist_xz)) {
                            DAT_004ff87c[j].pObj = pOm;
                            DAT_004ff87c[j].type = 2;
                            DAT_004ff87c[j].dist = dist_xz;
                        }
                        dist_long = 0.0f;
                        for (i = 0; i < NEAR_NUM - 1; i++) {
                            if (dist_long < DAT_004ff87c[i].dist) {
                                dist_long = DAT_004ff87c[i].dist;
                                j = i;
                            }
                        }
                    } else {
                        DAT_004ff87c[cnt].pObj = pOm;
                        DAT_004ff87c[cnt].type = 2;
                        DAT_004ff87c[cnt].dist = dist_xz;
                        if (dist_long < dist_xz) {
                            dist_long = dist_xz;
                            j = cnt;
                        }
                        cnt++;
                    }
                    break;
                }
            }
        }
        pList = pList->next;
    }
    return cnt - flg;
}

#endif
