// Recovered from c_weapon_man.cpp: place_world at 0x308260, 360 bytes.

// Recovered from c_weapon_man.cpp: classWEAPON_MAN::place_world at 0x308260, 360 bytes.
// Spawns the weapons waiting in the world-unit list that belong to the
// current map. A breakable weapon inside a break area is discarded; every
// other one becomes a live weapon object at the unit's position, and its
// unit is freed.

#ifndef RECOVERED_PLACE_WORLD_CPP
#define RECOVERED_PLACE_WORLD_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
struct WMAP_LOCAL_MAP_INFO;

class classWORLD_MAP {
public:
    WMAP_LOCAL_MAP_INFO *local_map_info_get(int map_id);
};

class classWORLD_UNIT {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char mType;            // +0x3
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[0x3b];
    short mParam0;                  // +0x40
    short mParam1;                  // +0x42
    int mMap_id;                    // +0x44
    unsigned char _pad_48[8];
    sceVu0FVECTOR mPos;             // +0x50
    short mDir_y;                   // +0x60
};

struct WORLD_UNIT_LIST {
    WORLD_UNIT_LIST *next;
    classWORLD_UNIT *pUnit;
};

class classWORLD_UNIT_MAN {
public:
    unsigned char _pad_0[0x10];
    WORLD_UNIT_LIST *mpList;        // +0x10

    void free_main(classWORLD_UNIT *pUnit);
};

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int type, unsigned int id, unsigned int a3, unsigned int a4);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x18];
    unsigned char mMode;            // +0x18
    unsigned char _pad_19[0x227];
    sceVu0FVECTOR mSpd;             // +0x240
    unsigned char _pad_250[0x130];
    short mParam0;                  // +0x380
    short mParam1;                  // +0x382
    unsigned char _pad_384[0x3c];
    sceVu0FVECTOR mPos;             // +0x3c0
    short mRot[3];                  // +0x3d0
};

class classWEAPON_MAN {
public:
    int wep_break_area_in_check(float *pos);
    void place_world(void);
};

extern classWORLD_MAP DAT_00526f20;
extern unsigned int DAT_00434d70[];
extern classWEAPON_MAN DAT_005558d0;
extern classWORLD_UNIT_MAN DAT_00526aa0;
extern classWORK_MAN DAT_004e69e0;
extern unsigned short DAT_004be2e8;

void classWEAPON_MAN::place_world(void)
{
    WORLD_UNIT_LIST *pList;
    classWORLD_UNIT *pUnit;
    classWEAPON *pWep;
    WMAP_LOCAL_MAP_INFO *pInfo;

    pList = DAT_00526aa0.mpList;
    while (pList != 0) {
        pUnit = pList->pUnit;
        pList = pList->next;
        pInfo = DAT_00526f20.local_map_info_get(pUnit->mMap_id);
        if ((pInfo == 0 && pUnit->mMap_id == DAT_004be2e8)
            || (pInfo != 0 && pInfo == DAT_00526f20.local_map_info_get(DAT_004be2e8))) {
            if (((unsigned long)DAT_00434d70[pUnit->mId] & 0x3000) == 0x1000
                && DAT_005558d0.wep_break_area_in_check(pUnit->mPos)) {
                DAT_00526aa0.free_main(pUnit);
                continue;
            }
            pWep = (classWEAPON *)DAT_004e69e0.malloc(4, pUnit->mId, pUnit->mType, pUnit->mKind);
            if (pWep != 0) {
                pWep->mParam0 = pUnit->mParam0;
                pWep->mParam1 = pUnit->mParam1;
                Vu0CopyVector(pWep->mPos, pUnit->mPos);
                pWep->mRot[0] = 0;
                pWep->mRot[1] = pUnit->mDir_y;
                pWep->mRot[2] = 0;
                pWep->mSpd[0] = pWep->mSpd[1] = pWep->mSpd[2] = 0.0f;
                pWep->mMode = 4;
                DAT_00526aa0.free_main(pUnit);
            }
        }
    }
}

#endif
