// Recovered from om80.cpp: om80_door_wait at 0x299df0, 2440 bytes.
// om80_door_wait byte-exact

#ifndef RECOVERED_OM80_DOOR_WAIT_CPP
#define RECOVERED_OM80_DOOR_WAIT_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classLOCKON_MAN;
class classOBJ_MODEL;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(void *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
};

struct ACT_ATR_PARAM {
    unsigned char _p[4];
    unsigned short mFlag;
};

struct HIT_WORK {
    unsigned char _p[0x90];
    sceVu0FVECTOR pos;
};

class classPLAYER {
public:
    unsigned char _p0[32];
    unsigned long mStatus;
    unsigned char _p1[144 - 40];
    float mPos_x;
    float mPos_y;
    float mPos_z;
};

class classMODEL {
public:
    unsigned int mAttribute;
    unsigned char _pad_4[0x40 - 4];
    float mPos_x;
    float mPos_y;
    float mPos_z;
    float mPos_w;
    unsigned char _pad_50[0x62 - 0x50];
    short mDir_y;
    unsigned char _pad_64[0x94 - 0x64];
};

struct OM80_FREE {
    void *mpHeap;
    ACT_ATR_PARAM *mpAtr;
    unsigned char _pad_8[8];
    short mDir;
    short mTimer;
    unsigned int mFlag;
    unsigned char _pad_18[2];
    unsigned char mAdd_flag;
    unsigned char mSe_timer;
};

struct OM80_POS {
    unsigned char _pad_0[0x10];
    ADJ_SCR_PRIM_HANDLE handle[2];
};

struct OM80_DATA {
    sceVu0FVECTOR v[8];
};

class classOM {
public:
    unsigned char _pad_0[2];
    unsigned char mId;
    unsigned char _pad_3;
    unsigned char m4;
    unsigned char _pad_5[0x14 - 5];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mType;
    unsigned char mFlag_no;
    unsigned char mArea_no;
    unsigned char _pad_1b[0x50 - 0x1b];
    classMODEL mModel;
    unsigned char _pad_e4[0x28c - 0xe4];
    unsigned int mAdj_flag;
    unsigned char _pad_290[0x380 - 0x290];
    short mHp_max;
    short mHp;
    unsigned char _pad_384[0x3a2 - 0x384];
    short mDir_def;
    unsigned char _pad_3a4[0x430 - 0x3a4];
    unsigned char mHit[0xc];
    unsigned char mLockon[0x4cd - 0x43c];
    unsigned char mDamage_timer;
    unsigned char _pad_4ce[0x5a1 - 0x4ce];
    unsigned char mSw_flag;
    unsigned char _pad_5a2[2];
    classPLAYER *mpTarget;
    unsigned char _pad_5a8[0x76c - 0x5a8];
    OM80_POS *mpPos;
    unsigned char _pad_770[0x780 - 0x770];
    unsigned char mOm_free[32];
};

extern classWORK_MAN DAT_004e69e0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classLOCKON_MAN DAT_004e7080;
extern unsigned int DAT_00552230[];
extern unsigned int DAT_00552258[];
extern int DAT_00459e70[];
extern OM80_DATA DAT_0045a300[];
extern int DAT_0045a148[];

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int om80_door_open_check(classOM *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);
extern "C" void Peeping_Door_Move(void);
extern "C" void se_call_obj_door(int, classOM *);
extern "C" int damage_check(classOM *, unsigned int, unsigned int);
extern "C" HIT_WORK *get_hit_work_adr(void *, int);
extern "C" void Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void FUN_00173660(void *, int);
extern "C" void set_parts_disp(classMODEL *, classOM *);
extern "C" void parts_disp_change(classMODEL *, int, int);
extern "C" int lockon_entry(classLOCKON_MAN *, void *, unsigned char);

inline unsigned int flag_ck(unsigned int *tbl, unsigned int no)
{
    unsigned int *p = &tbl[no >> 5];
    return *p & (1 << (no & 31));
}

inline void flag_on(unsigned int *tbl, unsigned int no)
{
    tbl[no >> 5] |= 1 << (no & 31);
}

#define DATA(p) (DAT_0045a300[DAT_00459e70[(p)->mId]].v)

inline void om80_adj_add(classOM *pOm)
{
    OM80_POS *pos = pOm->mpPos;
    OM80_FREE *pOf = (OM80_FREE *)pOm->mOm_free;
    ADJ_SCR_PRIM_HANDLE *h = pos->handle;
    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model(pOm, h, &pOm->mModel.mPos_x,
                                    pOm->mModel.mDir_y, DATA(pOm)[6], DATA(pOm)[7], 128, 10);
        DAT_004c8ad0.add_cube_model(pOm, h + 1, &pOm->mModel.mPos_x,
                                    pOm->mModel.mDir_y, DATA(pOm)[6], DATA(pOm)[7], 16, 0);
        pOf->mAdd_flag = 1;
    }
}

inline void om80_adj_remove(classOM *pOm)
{
    OM80_POS *p = pOm->mpPos;
    OM80_FREE *tail = (OM80_FREE *)pOm->mOm_free;
    ADJ_SCR_PRIM_HANDLE *arg = p->handle;
    if (tail->mAdd_flag != 0 && p != 0) {
        DAT_004c8a60.remove_add_model(arg);
        DAT_004c8ad0.remove_add_model(arg + 1);
        tail->mAdd_flag = 0;
    }
}

inline void om80_timer_set(OM80_FREE *pOf)
{
    if (pOf->mFlag & 0x10) {
        pOf->mTimer = 64;
    } else if (pOf->mFlag & 0x40000) {
        pOf->mTimer = 48;
    } else {
        pOf->mTimer = 32;
    }
}

void om80_door_wait(classOM *pOm)
{
    sceVu0FVECTOR pos;
    OM80_FREE *pOf;
    classMODEL *pMod;
    classPLAYER *pl;
    classPLAYER *pObj2;
    int damage;
    int dir;
    int flag;
    float ratio;

    pOf = (OM80_FREE *)pOm->mOm_free;
    pl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    pMod = &pOm->mModel;
    switch (pOm->mRno3) {
    case 0:
        if (pOf->mpAtr) pOf->mpAtr->mFlag &= ~2;
        pOf->mSe_timer = 3;
        if ((pOf->mFlag & 0x8000) && flag_ck(DAT_00552230, DAT_0045a148[(pOm->mArea_no & 0x7f) * 4])) {
            if (pOf->mpAtr) pOf->mpAtr->mFlag |= 2;
        }
        flag = 0;
        if (!(pOf->mFlag & 4)) flag = om80_door_open_check(pOm);
        if (flag) {
            if (pOf->mFlag & 4) {
                pOf->mDir = (pOf->mFlag & 8) ? 1 : 0;
                om80_timer_set(pOf);
                pOm->mRno3 = 1;
                om80_adj_remove(pOm);
                if (pOf->mpAtr) pOf->mpAtr->mFlag |= 2;
                pOm->mAdj_flag &= ~1;
            } else if ((pObj2 = pOm->mpTarget) != 0) {
                if (pOf->mFlag & 0x10000) {
                    pOf->mDir = 1;
                } else if (pOf->mFlag & 0x20000) {
                    pOf->mDir = 0;
                } else {
                    dir = Dir_get(pMod->mPos_x, pMod->mPos_z, pObj2->mPos_x, pObj2->mPos_z);
                    pOf->mDir = (Dir_diff_get(pMod->mDir_y + 1024, (short)dir) < 0) ? 0 : 1;
                    if (pOf->mFlag & 8) pOf->mDir ^= 1;
                }
                om80_timer_set(pOf);
                pOm->mRno3 = 1;
                om80_adj_remove(pOm);
                if (pOf->mpAtr) pOf->mpAtr->mFlag |= 2;
                pOm->mAdj_flag &= ~1;
            }
            if (pMod->mAttribute & 1) {
                Peeping_Door_Move();
                pMod->mAttribute &= ~1;
            }
        } else if (pMod->mAttribute & 1) {
            if (!(get_pl_work_adr(&DAT_004e69e0, 0, 0)->mStatus & 0x0010000000000000UL)) {
                pMod->mAttribute &= ~1;
            }
        } else if (pOm->mSw_flag & 4) {
            pMod->mAttribute |= 1;
        }
        break;
    case 1:
        if (pOf->mDir) {
            pMod->mDir_y -= 32;
        } else {
            pMod->mDir_y += 32;
        }
        if (--pOf->mTimer <= 0) {
            pOf->mTimer = 180;
            pOm->mRno3 = 2;
        }
        if (--pOf->mSe_timer == 0) {
            pOf->mSe_timer = 0;
            se_call_obj_door(6, pOm);
        }
        break;
    case 2:
        if (pOf->mTimer <= 0) {
            if (!(pOf->mFlag & 4)) pOm->mRno3 = 3;
        } else {
            pOf->mTimer--;
        }
        break;
    case 3: {
        flag = 0;
        if ((pl->mPos_x - pMod->mPos_x) * (pl->mPos_x - pMod->mPos_x) + (pl->mPos_z - pMod->mPos_z) * (pl->mPos_z - pMod->mPos_z) <= (80.0f + (DATA(pOm)[7][0] - DATA(pOm)[6][0])) * (80.0f + (DATA(pOm)[7][0] - DATA(pOm)[6][0]))) {
            dir = Dir_diff_get(pMod->mDir_y + 1024, Dir_get(pMod->mPos_x, pMod->mPos_z, pl->mPos_x, pl->mPos_z));
            dir = pOf->mDir ? dir : -dir;
            if ((unsigned int)dir <= 1024) flag = 1;
        }
        if (!flag) {
            om80_timer_set(pOf);
            pOm->mRno3 = 4;
        }
        break;
    }
    case 4:
        if (pOf->mDir) {
            pMod->mDir_y += 32;
        } else {
            pMod->mDir_y -= 32;
        }
        if (--pOf->mTimer <= 0) {
            pMod->mDir_y = pOm->mDir_def;
            pOm->mRno3 = 0;
            om80_adj_add(pOm);
            se_call_obj_door(7, pOm);
            pOm->mAdj_flag |= 1;
        }
        break;
    }
    if (pOf->mFlag & 1) {
        damage = damage_check(pOm, 0, 1);
    } else {
        damage = 0;
    }
    if (damage) {
        pOm->mDamage_timer = 10;
        sceVu0CopyVector(pos, get_hit_work_adr(pOm->mHit, 0)->pos);
        ratio = 1.0f / pos[3];
        pos[0] *= ratio;
        pos[1] *= ratio;
        pos[2] *= ratio;
        pos[3] = 1.0f;
        Set_all_tbl_efc_pos(46, 0x100800, pos);
        if (pOm->mHp <= damage) {
            pOm->mHp = 0;
            if (pOm->mFlag_no) flag_on(DAT_00552258, pOm->mFlag_no * 2);
            if (pMod->mAttribute & 1) {
                Peeping_Door_Move();
                pMod->mAttribute &= ~1;
            }
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 2;
            pOm->mRno3 = 0;
            se_call_obj_door(0, pOm);
            om80_adj_remove(pOm);
            if (pOf->mpAtr) pOf->mpAtr->mFlag |= 2;
            Set_all_tbl_efc_pos(43, 0x100800, pos);
            FUN_00173660(pOm->mLockon, 0);
        } else {
            se_call_obj_door(3, pOm);
            pOm->mHp -= (short)damage;
            if ((pOf->mFlag & 0x40) && pOm->mHp < (pOm->mHp_max >> 1)) {
                pOm->m4 = 1;
                set_parts_disp(pMod, pOm);
                parts_disp_change(pMod, 0, 21);
            }
        }
    }
    if (pOf->mFlag & 1) lockon_entry(&DAT_004e7080, pOm->mLockon, 0);
}

#endif
