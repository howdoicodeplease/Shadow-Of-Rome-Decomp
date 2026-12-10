// Recovered from c_emnpc_unit.cpp: core_move at 0x28d2d0, 1176 bytes.
// unit NPC per-frame update

// Recovered from c_emnpc_unit.cpp: core_move at 0x28d2d0, 1176 bytes.
// Per-frame update of a unit NPC (an NPC tracked by the world map while its
// model is not loaded). It saves the old position and direction, switches the
// controller between world and local mode on request (into_world and
// into_local inlined), and while the controller runs as a local NPC copies the
// life back from it, quitting the unit when the NPC is gone. Then it runs the
// move, damage or die routine for rno1. A unit shadowing a local NPC follows
// it and is unlinked from the model when it walks through a map link;
// otherwise it takes layer links (moving to the linked layer's grid
// position once per link).

#ifndef RECOVERED_CORE_MOVE_CPP
#define RECOVERED_CORE_MOVE_CPP

#include "include/vu0.h"

#pragma inline_depth(8)

extern unsigned int DAT_004ec270;
extern int DAT_004ea170;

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

struct LMAP_FILE_LAYER_LINK_POINT_INFO {
    unsigned char _pad_0[8];
    short mGrid_x;                  // +0x08
    short mGrid_z;                  // +0x0a
    short mLayer;                   // +0x0c
};

struct WMAP_LAYER_INFO {
    unsigned char _pad_0[2];
    short mGrid_y;                  // +0x02
    unsigned char _pad_4[0x40 - 0x4];
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[0x38];
    WMAP_LAYER_INFO *pLayer;        // +0x38
};

class classWORLD_MAP {
public:
    LMAP_LINK_INFO *map_link_area_in_check(int area, float *pos);
    LMAP_APPEAR_POINT_INFO *appear_point_info_calc(int area, int grp);
    LMAP_FILE_LAYER_LINK_POINT_INFO *layer_link_area_in_check(int area, float *pos);
    WMAP_LOCAL_MAP_INFO *local_map_info_get(int area);
    void local_map_grid_to_pos(float *pos, WMAP_LOCAL_MAP_INFO *pInfo, int *grid);
};

class classEMNPC_CORE {
public:
    unsigned char mBe_flag;         // +0x00
    unsigned char _pad_1[0x90 - 0x1];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir;                     // +0xb2
    unsigned char _pad_b4[0x380 - 0xb4];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x75f - 0x384];
    signed char mSuspicion_level;   // +0x75f
    unsigned char _pad_760[0xa00 - 0x760];
    int mUnit_link;                 // +0xa00
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x630];
    unsigned char m630;             // +0x630
    unsigned char _pad_631[0x63c - 0x631];
    signed char mCtrl_env_type;     // +0x63c
    signed char m63d;               // +0x63d
    unsigned char _pad_63e[1];
    signed char m63f;               // +0x63f
    classEMNPC_CORE *mpCtrl_env_class; // +0x640
    float mVirtual_spd;             // +0x644
    unsigned char _pad_648[0x698 - 0x648];
    signed char m698;               // +0x698
    unsigned char _pad_699[0x6a0 - 0x699];
    void target_recalc(void);
    void sensor_suspend(void);
    void ctrl_resume(void);
};

extern "C" void thread_all_suspend(classEM_CONTROLLER *);

class classEMNPC_UNIT;
class classENEMY_MAN {
public:
    void unit_unlink_model(classEMNPC_UNIT *);
};

extern classWORLD_MAP DAT_00526f20;
extern classENEMY_MAN DAT_004e7ce0;

class classEMNPC_UNIT {
public:
    unsigned char mBe_flag;         // +0x00
    unsigned char _pad_1[0x14 - 0x1];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char _pad_16[0x20 - 0x16];
    unsigned long mCondition;       // +0x20
    unsigned long mCondition_old;   // +0x28
    unsigned long mCondition2;      // +0x30
    unsigned long mCondition2_old;  // +0x38
    short mLife_max;                // +0x40
    short mLife;                    // +0x42
    int area;                       // +0x44
    unsigned char _pad_48[0x50 - 0x48];
    sceVu0FVECTOR pos;              // +0x50
    short mDir;                     // +0x60
    unsigned char _pad_62[0x84 - 0x62];
    unsigned char mChar_group;      // +0x84
    unsigned char _pad_85[0x90 - 0x85];
    classEM_CONTROLLER mEm_controller; // +0x90
    unsigned char _pad_730[0xc70 - 0x90 - sizeof(classEM_CONTROLLER)];
    sceVu0FVECTOR mPos_old;         // +0xc70
    short mDir_old;                 // +0xc80
    unsigned char _pad_c82[0xc88 - 0xc82];
    unsigned long mContinue_condition;  // +0xc88
    unsigned long mContinue_condition2; // +0xc90
    unsigned char _pad_c98[0xc9c - 0xc98];
    float mVirtual_spd;             // +0xc9c
    short mVirtual_mot_frame;       // +0xca0
    short mVirtual_mot_cnt;         // +0xca2
    signed char mVirtual_mot_flag;  // +0xca4
    signed char mCall_flag;         // +0xca5
    signed char mLayer_jump_cancel_flag; // +0xca6
    unsigned char _pad_ca7[0xcc0 - 0xca7];
    signed char mSuspicion_level;   // +0xcc0
    void core_move(void);
    void unit_move(void);
    void unit_damage(void);
    void unit_die(void);
    inline void into_world(void);
    inline void into_local(void);
    inline void emnpc_unit_quit(void);
    inline void core_erase(void);
    inline int area_jump(int area, int grp);
    inline int link_jump(void);
};

inline void classEMNPC_UNIT::into_world(void)
{
    classEM_CONTROLLER *pCtrl = &mEm_controller;

    switch (mContinue_condition2) {
    case 0x1000000000UL:
        *(unsigned int *)&mRno0 = mRno0 + 0x200;
        break;
    }
    mCondition = mCondition_old = mContinue_condition;
    mCondition2 = mCondition2_old = mContinue_condition2;
    pCtrl->target_recalc();
    mVirtual_mot_frame = 0x82;
    mVirtual_mot_cnt = 0x82;
    mVirtual_mot_flag &= ~1;
    pCtrl->m630 = 0;
    if (pCtrl->m698 == 0) {
        mVirtual_mot_frame = 0x3c;
        mVirtual_mot_cnt = 0x3c;
        mVirtual_mot_flag &= ~1;
    }
    mVirtual_mot_frame = 0x82;
    mVirtual_mot_cnt = 0x82;
    mVirtual_mot_flag &= ~1;
    pCtrl->m63d = 0;
}

inline void classEMNPC_UNIT::into_local(void)
{
    classEM_CONTROLLER *pCtrl = &mEm_controller;

    pCtrl->target_recalc();
    thread_all_suspend(pCtrl);
    pCtrl->sensor_suspend();
    pCtrl->m698 = 1;
    pCtrl->ctrl_resume();
    pCtrl->m63d = 0;
}

inline void classEMNPC_UNIT::emnpc_unit_quit(void)
{
    *(unsigned int *)&mRno0 = 2;
    if (mEm_controller.mCtrl_env_type == 1) {
        mEm_controller.mpCtrl_env_class->mUnit_link = 0;
    } else {
        mBe_flag = 8;
    }
}

inline void classEMNPC_UNIT::core_erase(void)
{
    mBe_flag = 8;
}

inline int classEMNPC_UNIT::area_jump(int area, int grp)
{
    LMAP_APPEAR_POINT_INFO *pPoint_info = DAT_00526f20.appear_point_info_calc(area, grp);
    LMAP_FILE_APPEAR_POINT *pPoint;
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

void classEMNPC_UNIT::core_move(void)
{
    void (classEMNPC_UNIT::*pMove_func[3])(void) = {
        &classEMNPC_UNIT::unit_move,
        &classEMNPC_UNIT::unit_damage,
        &classEMNPC_UNIT::unit_die,
    };
    classEM_CONTROLLER *pCtrl = &mEm_controller;
    classEMNPC_CORE *pEm;
    int grid[4];                    // only grid[0..2] are used; [3] gives the retail frame layout

    if (DAT_004ea170 & 0x40000000) {
        return;
    }
    sceVu0CopyVector(mPos_old, pos);
    mDir_old = mDir;
    if (pCtrl->m63f == 0) {
        return;
    }
    if (pCtrl->m63d) {
        if (pCtrl->mCtrl_env_type == 0) {
            into_world();
        } else {
            into_local();
        }
    }
    if (pCtrl->mCtrl_env_type == 1) {
        pEm = pCtrl->mpCtrl_env_class;
        mLife_max = pEm->mLife_max;
        mLife = pEm->mLife;
        if (pEm->mBe_flag & 8) {
            emnpc_unit_quit();
            core_erase();
            return;
        }
    }
    if (mRno1 != 2) {
        if (mLife < 0) {
            *(unsigned int *)&mRno0 = mRno0 + 0x200;
        }
    }
    (this->*pMove_func[mRno1])();
    if (pCtrl->mCtrl_env_type == 1) {
        pEm = pCtrl->mpCtrl_env_class;
        sceVu0CopyVector(pos, pEm->mPos);
        mDir = pEm->mDir;
        mSuspicion_level = pEm->mSuspicion_level;
        if (link_jump()) {
            DAT_004e7ce0.unit_unlink_model(this);
        }
    } else {
        LMAP_FILE_LAYER_LINK_POINT_INFO *pLayer_link = DAT_00526f20.layer_link_area_in_check(area, pos);
        if (pLayer_link == 0) {
            mLayer_jump_cancel_flag = 0;
        } else if (mLayer_jump_cancel_flag == 0) {
            WMAP_LOCAL_MAP_INFO *pInfo;
            mLayer_jump_cancel_flag = 1;
            pInfo = DAT_00526f20.local_map_info_get(area);
            if (pInfo) {
                WMAP_LAYER_INFO *pL = &pInfo->pLayer[pLayer_link->mLayer];
                grid[0] = pLayer_link->mGrid_x;
                grid[1] = pL->mGrid_y;
                grid[2] = pLayer_link->mGrid_z;
                DAT_00526f20.local_map_grid_to_pos(pos, pInfo, grid);
            }
        }
        pCtrl->mVirtual_spd = mVirtual_spd;
    }
}

#endif
