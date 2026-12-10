// Recovered from c_cockpit.cpp: weapon_search_near at 0x203dd0, 1304 bytes.
// weapon_search_near; while loop with explicit next+continue, NEAR_NUM=1 table loops

#ifndef RECOVERED_WEAPON_SEARCH_NEAR_CPP
#define RECOVERED_WEAPON_SEARCH_NEAR_CPP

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

struct WORK_MAN_LIST {
    WORK_MAN_LIST * next;
    classWEAPON * pWep;
};

class classWORK_MAN {
public:
    unsigned char _pad_0[0x10];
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
extern "C" int weapon_equip_able_check(classPLAYER *, classWEAPON *);
extern "C" float Vu0_distance(float *, float *);

unsigned char weapon_search_near(float dist_max, unsigned int flg)
{
    WORK_MAN_LIST * pList;
    classWEAPON * pWep;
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
    pList = DAT_004e69e0.mpWeapon_list;
    while (pList) {
        pWep = pList->pWep;
        if ((pWep->mFlag & 4) && (pWep->mAttr & 1)) {
            if (!weapon_equip_able_check(pPl, pWep)) {
                if ((pPl->mType & 0xf0) != 0x10 || (pWep->mType != 7 && pWep->mType != 8)) {
                    pList = pList->next;
                    continue;
                }
            } else if ((pPl->mType & 0xf0) == 0x10 && pPl->mpEquip) {
                classWEAPON * pEquip = pPl->mpEquip;
                switch (pWep->mType) {
                case 0x87:
                    if (pEquip->mType == 0xc2) {
                        pList = pList->next;
                        continue;
                    }
                    break;
                case 0x90:
                    if (pEquip->mType == 0xc4) {
                        pList = pList->next;
                        continue;
                    }
                    break;
                case 0xa4:
                    if (pEquip->mType == 0xcf) {
                        pList = pList->next;
                        continue;
                    }
                    break;
                }
            }
            dist_y = pPl->mPos[1] + pPl->mHeight / 2.0f - pWep->mpModel->mPos[1];
            if (!(dist_y <= 60.0f + pPl->mHeight / 2.0f) || dist_y < -pPl->mHeight / 2.0f - 60.0f) {
                pList = pList->next;
                continue;
            }
            Vu0CopyVector(pos0, pPl->mPos);
            Vu0CopyVectorMove(pos1, pWep->mpModel->mPos);
            pos0[1] = pos1[1] = 0.0f;
            dist_xz = Vu0_distance(pos0, pos1);
            distance = dist_max;
            for (i = 0; i < NEAR_NUM; i++) {
                if (DAT_004ff87c[cnt].pObj == pWep) {
                    distance += 10.0f;
                    break;
                }
            }
            if (dist_xz < distance) {
                if (cnt > 0) {
                    if (!(dist_long <= dist_xz)) {
                        if ((pPl->mType & 0xf0) != 0x10 || (pWep->mType != 7 && pWep->mType != 8)) {
                            DAT_004ff87c[j].pObj = pWep;
                            DAT_004ff87c[j].type = 1;
                            DAT_004ff87c[j].dist = dist_xz;
                        } else {
                            DAT_004ff87c[j].id = 261;
                            DAT_004ff87c[j].pObj = pWep;
                            DAT_004ff87c[j].type = 3;
                            DAT_004ff87c[j].dist = dist_xz;
                        }
                    }
                    dist_long = 0.0f;
                    for (i = 0; i < NEAR_NUM; i++) {
                        if (dist_long < DAT_004ff87c[i].dist) {
                            dist_long = DAT_004ff87c[i].dist;
                            j = i;
                        }
                    }
                } else {
                    if ((pPl->mType & 0xf0) != 0x10 || (pWep->mType != 7 && pWep->mType != 8)) {
                        DAT_004ff87c[cnt].pObj = pWep;
                        DAT_004ff87c[cnt].type = 1;
                        DAT_004ff87c[cnt].dist = dist_xz;
                    } else {
                        DAT_004ff87c[j].id = 261;
                        DAT_004ff87c[j].pObj = pWep;
                        DAT_004ff87c[j].type = 3;
                        DAT_004ff87c[j].dist = dist_xz;
                    }
                    if (dist_long < dist_xz) {
                        dist_long = dist_xz;
                        j = cnt;
                    }
                    cnt++;
                }
            }
        }
        pList = pList->next;
    }
    return cnt - flg;
}

#endif
