// Recovered from c_weapon.cpp: weapon_move_fall at 0x1a44d0, 4012 bytes.
// classWEAPON::weapon_move_fall; sndatr[8] for the 0x50 slot, mGroup <= 3 gives slti at, switch case order reversed in compare chain

// classWEAPON::weapon_move_fall at 0x1a44d0, 4012 bytes (c_weapon.cpp).

#ifndef RECOVERED_WEAPON_MOVE_FALL_CPP
#define RECOVERED_WEAPON_MOVE_FALL_CPP

#include "include/vu0.h"

class classMODEL_BASE;
class classOBJ_MODEL;
class classSAVEDATA;
class classEFFECT;
struct VIB_WORK;

struct HIT_WORK {
    unsigned char mFlag;                    // +0x00
    unsigned char _pad_1[0x60 - 1];
    void * mpOwner;                         // +0x60
    unsigned char _pad_64[4];
    short mPower;                           // +0x68
    unsigned char _pad_6a[2];
    short mTime;                            // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr0;                   // +0x70
    unsigned long mAttr1;                   // +0x78
    unsigned char mLevel;                   // +0x80
    unsigned char _pad_81[7];
    class classCHARACTER * mpChr;           // +0x88
};

class classHIT { public: unsigned int mWork_num; HIT_WORK * mpWork_adr; void * mpParent; };

class classCHARACTER {
public:
    unsigned char mBe_flag;
    unsigned char mGroup;                   // +0x001
    unsigned char mId;                      // +0x002
    unsigned char _pad_3[0x20 - 3];
    unsigned long mCondition;               // +0x020
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                          // +0x090
    unsigned char _pad_a0[0x382 - 0xa0];
    short mLife;                            // +0x382
    unsigned char _pad_384[0x448 - 0x384];
    unsigned long mAttribute;               // +0x448
};

struct WEP_DATA_TBL { short mPower; short _pad_2; short mLife; unsigned char _pad[34]; };

class classWEAPON {
public:
    unsigned char mBe_flag;
    unsigned char mGroup;                   // +0x001
    unsigned char mId;                      // +0x002
    unsigned char _pad_3[0x15 - 3];
    unsigned char mRno1;                    // +0x015
    unsigned char _pad_16[0x20 - 0x16];
    unsigned long mCondition;               // +0x020
    unsigned char _pad_28[0x50 - 0x28];
    unsigned char mModel[0x40];             // +0x050
    float mPos[4];                          // +0x090
    float mOld[4];                          // +0x0a0
    short mDir_x;                           // +0x0b0
    short mDir_y;                           // +0x0b2
    unsigned char _pad_b4[0xd0 - 0xb4];
    unsigned char * mpJnt;                  // +0x0d0
    unsigned char _pad_d4[0xe0 - 0xd4];
    float (*mpWmat)[4];                     // +0x0e0
    unsigned char _pad_e4[0x240 - 0xe4];
    float mSpd_x;                           // +0x240
    float mSpd_y;                           // +0x244
    float mSpd_z;                           // +0x248
    float mSpd_w;
    float mRate_x;                          // +0x250
    float mRate_y;                          // +0x254
    float mRate_z;                          // +0x258
    float mRate_w;
    unsigned char _pad_260[0x270 - 0x260];
    short mTimer0;                          // +0x270
    unsigned char _pad_272[0x382 - 0x272];
    short mLife;                            // +0x382
    classCHARACTER * mpParent;              // +0x384
    classCHARACTER * mpParent_throw;        // +0x388
    unsigned char _pad_38c[0x397 - 0x38c];
    signed char mParent_jnt_status;         // +0x397
    unsigned char _pad_398[0x3e0 - 0x398];
    signed char mWep_hit_cancel_flag;       // +0x3e0
    signed char mWep_hit_set_flag;          // +0x3e1
    signed char mWep_hit_throw_flag;        // +0x3e2
    unsigned char _pad_3e3[0x4b0 - 0x3e3];
    classHIT mHit;                          // +0x4b0
    unsigned char _pad_4bc[0x4e1 - 0x4bc];
    signed char mJump_flag;                 // +0x4e1
    unsigned char _pad_4e2[0x4e8 - 0x4e2];
    unsigned long mWep_equip_flag;          // +0x4e8
    unsigned long mWep_throw_flag;          // +0x4f0
    unsigned char mWep_throw_group;         // +0x4f8
    unsigned char mWep_blur_status;         // +0x4f9
    unsigned char _pad_4fa[0x51a - 0x4fa];
    signed char mReflect_flag;              // +0x51a
    unsigned char _pad_51b[0x550 - 0x51b];
    signed char mWater_check;               // +0x550
    void weapon_move_fall(void);
    int fall_pos_set(int init_flag);
    void scr_hit_efc_set(signed char disp_mode);
};

struct PLAYER_WORK { unsigned char _pad[0x6c2]; unsigned char m6c2; };

extern WEP_DATA_TBL DAT_00451fc2[];
extern unsigned long DAT_00434570[];
extern unsigned short DAT_004be2e8;
extern PLAYER_WORK * DAT_004e6e60;
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));
extern unsigned char DAT_00551c00[];
extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void se_call_setid_com(unsigned int, classWEAPON *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void jnt_parent_reset_all(classMODEL_BASE *);
extern "C" void release_set(classWEAPON *, classOBJ_MODEL *, unsigned char);
extern "C" signed char Effect_get_water_height(float *, float *);
extern "C" int Attack_result_check(unsigned long, unsigned long, unsigned int);
extern "C" int gain_career(classSAVEDATA *, int, int);
extern "C" void life_set(classWEAPON *, int, int);
extern "C" void jnt_param_set(classWEAPON *, int);
extern "C" void Pos_set(classWEAPON *, float, float, float);
extern "C" int Get_sndatr_id(unsigned char *, float *, float);
extern "C" void se_call(unsigned int, classWEAPON *, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int Set_maul_efc(float *);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, int);
extern "C" classEFFECT * Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);

#define JNT_POS(o) ((float *)(mpJnt + (o)))

void classWEAPON::weapon_move_fall(void)
{
    classCHARACTER * pChr;
    HIT_WORK * pHit_wk;
    unsigned int count;
    unsigned long attr0;
    unsigned long attr1;
    int destory;
    unsigned char req_no;
    float water_height;
    unsigned char sndatr[8];
    sceVu0FVECTOR wep_pos;
    signed char water_check_local;

    switch (mRno1) {
    case 0:
        for (count = 0; count < mHit.mWork_num; count++) {
            get_hit_work_adr(&mHit, count)->mFlag = 0;
        }
        if (mWep_throw_group != 15) {
            get_hit_work_adr(&mHit, 0)->mFlag = 1;
            get_hit_work_adr(&mHit, 0)->mpOwner = mpParent;
            get_hit_work_adr(&mHit, 0)->mPower = DAT_00451fc2[mId].mPower;
            get_hit_work_adr(&mHit, 0)->mTime = 300;
            get_hit_work_adr(&mHit, 0)->mLevel = 5;
            se_call_setid_com(0xd000600, this, mGroup, mId, mPos, 0, 0, 0);
        } else {
            mWep_hit_cancel_flag = -1;
        }
        if ((pChr = mpParent)) {
            jnt_parent_reset_all((classMODEL_BASE *)mModel);
            release_set(this, (classOBJ_MODEL *)pChr, mId == 37 && mLife == 1);
            mpParent_throw = mpParent;
            if (!mpParent->mGroup && (pChr->mCondition & 0x8000000)) {
                mPos[0] = pChr->mPos[0];
                mPos[2] = pChr->mPos[2];
            }
        } else {
            mpParent_throw = (classCHARACTER *)this;
        }
        mpParent = (classCHARACTER *)this;
        mWep_blur_status = 1;
        mWep_hit_throw_flag = 0;
        mWater_check = Effect_get_water_height(mPos, &water_height);
        mReflect_flag = 0;
        mRno1++;
    case 1:
        if ((pHit_wk = get_hit_work_adr(&mHit, 0)) && pHit_wk->mFlag) {
            attr0 = pHit_wk->mAttr0;
            attr1 = pHit_wk->mAttr1;
            if ((attr1 & 0x8000000000000000UL) && (attr1 & 0xf0000000000000UL)) {
                pChr = pHit_wk->mpChr;
                if (!(mWep_equip_flag & 0x10000)) {
                    switch (Attack_result_check(attr0, attr1, 0)) {
                    case 0:
                    case 1:
                        mDir_y = RAND_STEP() & 0xfff;
                        mSpd_y = -mSpd_y / 2.0f;
                        mSpd_z = mSpd_z / 4.0f;
                        se_call_setid_com(0x16000600, this, mGroup, mId, mPos, 0, 0, 0);
                        if (mId == 14) {
                            se_call_setid_com(0x13000600, this, mGroup, 15, mPos, 0, 0, 0);
                        }
                        if (mId == 40) {
                            se_call_setid_com(0x13000600, this, mGroup, 24, mPos, 0, 0, 0);
                        }
                        break;
                    case 2:
                        if (!(pChr->mLife < 0 && !(pChr->mAttribute & 0x200) && (mWep_equip_flag & 0x80000)
                            && (pChr->mGroup <= 3 || (mWep_equip_flag & 0x200000000UL)))) {
                            mDir_y = RAND_STEP() & 0xfff;
                            mSpd_z = mSpd_z / 4.0f;
                        } else {
                            mSpd_y = 0.0f;
                            mSpd_z = 0.0f;
                            mpParent = pChr;
                            if (mParent_jnt_status != 8) {
                                mParent_jnt_status = 8;
                                mRno1 = 0;
                            }
                        }
                        if (pChr->mGroup != 8) {
                            if (pChr->mGroup != 2 || pChr->mId != 15) {
                                se_call_setid_com(0x1c000600, this, mGroup, mId, mPos, 0, 0, 0);
                            }
                        } else {
                            if (pChr->mId == 53 || pChr->mId == 26) {
                                switch (mId) {
                                case 25:
                                case 200:
                                    se_call_setid_com(0x34000600, this, mGroup, mId, mPos, 0, 0, 0);
                                    break;
                                case 28:
                                case 205:
                                case 217:
                                    se_call_setid_com(0x2f000600, this, mGroup, mId, mPos, 0, 0, 0);
                                    break;
                                }
                            }
                        }
                        if (!mWep_hit_throw_flag && pChr->mGroup && !mpParent_throw->mGroup) {
                            gain_career((classSAVEDATA *)DAT_00551c00, 9, 1);
                            mWep_hit_throw_flag = 1;
                        }
                        break;
                    }
                    mWep_hit_cancel_flag = -1;
                } else {
                    se_call_setid_com(0x1c000600, this, mGroup, mId, mPos, 0, 0, 0);
                    mWep_hit_cancel_flag = 1;
                    if (!mWep_hit_throw_flag && pChr->mGroup && !mpParent_throw->mGroup) {
                        gain_career((classSAVEDATA *)DAT_00551c00, 9, 1);
                        mWep_hit_throw_flag = 1;
                    }
                }
                if (!(mWep_throw_flag & 0x20000)) {
                    destory = DAT_00451fc2[mId].mLife;
                    if (destory < 0) {
                        life_set(this, 1, 0);
                    } else {
                        life_set(this, 0, -destory / 4);
                    }
                }
            }
        }
        jnt_param_set(this, 3);
        Pos_set(this, 0.0f, mSpd_y, mSpd_z);
        mSpd_y -= mRate_y;
        mSpd_z -= mRate_z;
        if (mSpd_z < 0.0f) mSpd_z = 0.0f;
        if (mParent_jnt_status == 6) {
            if (fall_pos_set(1)) {
                if (mSpd_y > -10.0f || ((mWep_equip_flag | mWep_throw_flag) & 0x40000)) {
                    jnt_param_set(this, 1);
                    mJump_flag = 0;
                    mSpd_y = 0.0f;
                    mSpd_z = 0.0f;
                    mRno1++;
                } else {
                    if (mSpd_y < 0.0f) mSpd_y = -mSpd_y / 4.0f;
                    mSpd_z = mSpd_z / 2.0f;
                }
                if (mWater_check == 1) {
                    if (DAT_00434570[mId] & 0x20000000) {
                        sceVu0ApplyMatrix(wep_pos, mpWmat, JNT_POS(48));
                    } else if (mId == 200 || mId == 32) {
                        sceVu0CopyVector(wep_pos, mPos);
                    } else {
                        sceVu0ApplyMatrix(wep_pos, mpWmat, JNT_POS(720));
                    }
                    if (wep_pos[1] > mPos[1]) sceVu0CopyVector(wep_pos, mPos);
                    Get_sndatr_id(sndatr, wep_pos, 5.0f);
                    if (sndatr[0] == 5 || sndatr[0] == 6) {
                        switch (mWep_equip_flag & 0xc00) {
                        case 0:
                            req_no = 22;
                            break;
                        case 0x400:
                            if (mWep_equip_flag & 0x200000000000000UL) {
                                req_no = 22;
                            } else {
                                req_no = 21;
                            }
                            break;
                        case 0x800:
                            if (mWep_equip_flag & 0x40000000) {
                                req_no = 23;
                            } else {
                                req_no = 20;
                            }
                            break;
                        }
                        se_call((req_no << 24) | (sndatr[0] << 16) | 0x800, this, wep_pos, 0, 0, 0);
                        if (sndatr[0] == 5) {
                            mWater_check = -3;
                        } else {
                            mWater_check = -2;
                        }
                        if (DAT_004be2e8 != 180) {
                            Effect_get_water_height(wep_pos, &water_height);
                            wep_pos[1] = water_height;
                        }
                        if ((DAT_00434570[mId] & 3) == 3) {
                            if (mId == 35) {
                                Set_maul_efc(wep_pos);
                                set_common_vib(&DAT_004b1ba4, DAT_004e6e60->m6c2, 5, 7);
                            } else if (mWep_equip_flag & 0x4000000000000UL) {
                                Set_tbl_efc_pos(1, 5, 0x8000, wep_pos);
                            } else {
                                Set_tbl_efc_pos(6, 2, 0x8000, wep_pos);
                                Set_tbl_efc_pos(6, 3, 0x8000, wep_pos);
                            }
                        } else if (mWep_equip_flag & 0x2000000000000UL) {
                            Set_tbl_efc_pos(12, 2, 0x8000, wep_pos);
                            Set_tbl_efc_pos(12, 3, 0x8000, wep_pos);
                        } else {
                            Set_tbl_efc_pos(1, 5, 0x8000, wep_pos);
                        }
                    } else if (mJump_flag) {
                        scr_hit_efc_set(0);
                    }
                } else if (mJump_flag) {
                    scr_hit_efc_set(0);
                }
            } else {
                sceVu0ApplyMatrix(wep_pos, mpWmat, JNT_POS(720));
                if (wep_pos[1] > mPos[1]) sceVu0CopyVector(wep_pos, mPos);
                if ((water_check_local = Effect_get_water_height(wep_pos, &water_height)) == 1) {
                    if (wep_pos[1] > water_height) {
                        if (--mTimer0 < 0) {
                            mTimer0 = 18;
                            se_call_setid_com(0xe000600, this, mGroup, mId, mPos, 0, 0, 0);
                        }
                    }
                } else {
                    if (--mTimer0 < 0) {
                        mTimer0 = 18;
                        se_call_setid_com(0xe000600, this, mGroup, mId, mPos, 0, 0, 0);
                    }
                }
                mWep_hit_set_flag = 1;
            }
        }
        if (mWater_check < 0) break;
        if (DAT_00434570[mId] & 0x20000000) {
            sceVu0ApplyMatrix(wep_pos, mpWmat, JNT_POS(48));
        } else if (mId == 200 || mId == 32) {
            sceVu0CopyVector(wep_pos, mPos);
        } else {
            sceVu0ApplyMatrix(wep_pos, mpWmat, JNT_POS(720));
        }
        if (wep_pos[1] > mPos[1]) sceVu0CopyVector(wep_pos, mPos);
        mWater_check = Effect_get_water_height(wep_pos, &water_height);
        if (!mWater_check) break;
        if (!(wep_pos[1] < water_height)) break;
        switch (mWep_equip_flag & 0xc00) {
        case 0:
            req_no = 22;
            break;
        case 0x400:
            if (mWep_equip_flag & 0x200000000000000UL) {
                req_no = 22;
            } else {
                req_no = 21;
            }
            break;
        case 0x800:
            if (mWep_equip_flag & 0x40000000) {
                req_no = 23;
            } else {
                req_no = 20;
            }
            break;
        }
        Get_sndatr_id(sndatr, wep_pos, 5.0f);
        se_call((req_no << 24) | (sndatr[0] << 16) | 0x800, this, wep_pos, 0, 0, 0);
        if (sndatr[0] != 5 && sndatr[0] != 6) break;
        if (sndatr[0] == 5) {
            mWater_check = -3;
        } else {
            mWater_check = -2;
        }
        wep_pos[1] = water_height;
        if ((DAT_00434570[mId] & 3) == 3) {
            if (mId == 35) {
                Set_maul_efc(wep_pos);
                set_common_vib(&DAT_004b1ba4, DAT_004e6e60->m6c2, 5, 7);
            } else {
                Set_tbl_efc_pos(6, 2, 0x8000, wep_pos);
                Set_tbl_efc_pos(6, 3, 0x8000, wep_pos);
            }
        } else if (mId == 5 || mId == 216) {
            Set_tbl_efc_pos(12, 2, 0x8000, wep_pos);
            Set_tbl_efc_pos(12, 3, 0x8000, wep_pos);
        } else {
            Set_tbl_efc_pos(1, 5, 0x8000, wep_pos);
        }
        break;
    case 2:
        if (mWater_check != -2) {
            scr_hit_efc_set(mWater_check);
        }
        if (mParent_jnt_status) {
            mParent_jnt_status = 0;
            mRno1 = 0;
        }
        break;
    }
    mCondition |= 2;
}

#endif
