// Recovered from c_emnpc_unit.cpp: unit_move at 0x28d0d0, 492 bytes.
// unit NPC per-frame move

// Recovered from c_emnpc_unit.cpp: unit_move at 0x28d0d0, 492 bytes.
// Per-frame move of a unit NPC. Runs the controller code, then the move
// routine for the unit's current mode, and steps the virtual motion counter.
// When the unit has walked into a map link that its group may take, it jumps
// to a random appear point of the linked area (area_jump inlined); arriving in
// the player's area turns it into a full model, otherwise the walls are
// adjusted.

#ifndef RECOVERED_UNIT_MOVE_CPP
#define RECOVERED_UNIT_MOVE_CPP

#include "include/vu0.h"

#pragma inline_depth(8)

extern unsigned int DAT_004ec270;

struct LMAP_FILE_APPEAR_POINT {
    sceVu0FVECTOR pos;
};

struct LMAP_APPEAR_POINT_INFO {
    unsigned char _pad_0[8];
    unsigned int num;
    LMAP_FILE_APPEAR_POINT *pPoint;
};

struct LMAP_LINK_INFO {
    unsigned char _pad_0[1];
    unsigned char mGroup_mask;      // +0x01
    unsigned char _pad_2[6];
    int mArea;                      // +0x08
    int mGrp;                       // +0x0c
};

class classWORLD_MAP {
public:
    LMAP_LINK_INFO *map_link_area_in_check(int area, float *pos);
    LMAP_APPEAR_POINT_INFO *appear_point_info_calc(int area, int grp);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x63c];
    signed char mStop;              // +0x63c
    unsigned char _pad_63d[1];
    signed char mExec;              // +0x63e
    void prepare(void);
    void after(void);
};

extern "C" int emc_main_exec(classEM_CONTROLLER *);

class classEMNPC_UNIT;
class classENEMY_MAN {
public:
    void unit_change_model(classEMNPC_UNIT *);
};

extern classWORLD_MAP DAT_00526f20;
extern classENEMY_MAN DAT_004e7ce0;
extern unsigned short DAT_004be2e8;

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[0x44];
    int area;                       // +0x44
    unsigned char _pad_48[0x50 - 0x48];
    sceVu0FVECTOR pos;              // +0x50
    unsigned char _pad_60[0x84 - 0x60];
    unsigned char mChar_group;      // +0x84
    unsigned char _pad_85[0x90 - 0x85];
    classEM_CONTROLLER mCtrl;       // +0x90
    unsigned char _pad_6cf[0x6bc - 0x90 - sizeof(classEM_CONTROLLER)];
    int mMode;                      // +0x6bc
    unsigned char _pad_6c0[0xca0 - 0x6c0];
    short mVirtual_mot_frame;       // +0xca0
    short mVirtual_mot_cnt;         // +0xca2
    signed char mVirtual_mot_flag;  // +0xca4
    void unit_move(void);
    int wall_adj(void);
    inline int area_jump(int area, int grp);
    inline int link_jump(void);
};

inline int classEMNPC_UNIT::area_jump(int area, int grp)
{
    LMAP_APPEAR_POINT_INFO* pPoint_info = DAT_00526f20.appear_point_info_calc(area, grp);
    LMAP_FILE_APPEAR_POINT* pPoint;
    unsigned int rng;
    if (pPoint_info == 0) {
        return 0;
    }
    if (pPoint_info->pPoint == 0) {
        return 0;
    }
    rng = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5;
    DAT_004ec270 = rng;
    pPoint = pPoint_info->pPoint + rng % pPoint_info->num;
    sceVu0CopyVector(pos, pPoint->pos);
    this->area = area;
    return 1;
}

inline int classEMNPC_UNIT::link_jump(void)
{
    LMAP_LINK_INFO *pLink = DAT_00526f20.map_link_area_in_check(area, pos);
    if (pLink == 0) {
        return 0;
    }
    if (pLink->mGroup_mask & (1 << mChar_group)) {
        return 0;
    }
    return area_jump(pLink->mArea, pLink->mGrp);
}

typedef void (*UNIT_MOVE_FUNC)(classEMNPC_UNIT *, classEM_CONTROLLER *);
extern UNIT_MOVE_FUNC DAT_00459ba0[];

void classEMNPC_UNIT::unit_move(void)
{
    classEM_CONTROLLER *pCtrl = &mCtrl;

    if (!pCtrl->mStop && !pCtrl->mExec) {
        return;
    }
    pCtrl->prepare();
    emc_main_exec(pCtrl);
    pCtrl->after();
    if (pCtrl->mStop) {
        return;
    }
    UNIT_MOVE_FUNC fn = DAT_00459ba0[mMode];
    classEM_CONTROLLER *pC = &mCtrl;
    fn(this, pC);
    if (mVirtual_mot_cnt-- == 0) {
        mVirtual_mot_cnt = mVirtual_mot_frame;
        mVirtual_mot_flag |= 1;
    } else {
        mVirtual_mot_flag &= ~1;
    }
    if (link_jump()) {
        if (area == DAT_004be2e8) {
            DAT_004e7ce0.unit_change_model(this);
        }
    } else {
        wall_adj();
    }
}

#endif
