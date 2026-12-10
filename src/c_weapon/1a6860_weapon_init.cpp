// Recovered from c_weapon.cpp: weapon_init at 0x1a6860, 1804 bytes.
// classWEAPON::weapon_init; placement new classMODEL (vtables 0x4b0940/0x4b0950), file_size += 20 keeps a1, hit_work_set int params

// classWEAPON::weapon_init at 0x1a6860, 1804 bytes (c_weapon.cpp).

#ifndef RECOVERED_WEAPON_INIT_CPP
#define RECOVERED_WEAPON_INIT_CPP

#include "include/vu0.h"

class classMDR_MAN;
class classVRAM;
class classHEAP;
class classWORK_MAN;
class classTEX_HANDLE;
class classADJ_SCR_LINE;
class classADJ_SCR_MAN;
class classHIT;
class MOD_HEAD;

void * operator new(unsigned int, void *);

class classMODEL_BASE {
public:
    float _data[432 / 4] __attribute__((aligned(16)));
    virtual void vf0(void);
};

class classMODEL : public classMODEL_BASE {
public:
    virtual void vf0(void);
};

class classPHYSICS {
public:
    unsigned char _data[20];
};

class classMOTION_BASE {
public:
    virtual void vf0(void);                 // vtable +0x08
    virtual void vf1(void);                 // vtable +0x0c
    virtual void vf2(int, int);             // vtable +0x10
};

struct MDR_MAN_INFO {
    unsigned char _pad_0[24];
    unsigned char mTex0;                    // +0x18
    unsigned char mTex1;                    // +0x19
    unsigned char mTex2;                    // +0x1a
};

struct WEP_HIT_INIT_TBL {
    signed char mJnt;                       // +0x00
    signed char mType;                      // +0x01
    signed char mSize;                      // +0x02
    unsigned char _pad_3[5];
    float mRad;                             // +0x08
    float mLen;                             // +0x0c
    sceVu0FVECTOR mOfs0;                    // +0x10
    sceVu0FVECTOR mOfs1;                    // +0x20
};

struct WEP_HIT_INIT_INDEX {
    int mNum;
    WEP_HIT_INIT_TBL * mpTbl;
};

struct WEP_BLUR_INIT_TBL {
    unsigned char mA;
    unsigned char mB;
    unsigned char mC;
    unsigned char _pad_3;
    float (*mpOfs_tbl)[4];
};

struct WEP_OFFSET_TBL { float f[4]; };
struct WEP_DATA_TBL { short mLife_max; unsigned char _pad[38]; };

class classWEAPON {
public:
    unsigned char mBe_flag;
    unsigned char mGroup;                   // +0x001
    unsigned char mId;                      // +0x002
    unsigned char mType;                    // +0x003
    unsigned char mKind;                    // +0x004
    unsigned char _pad_5[0x14 - 5];
    unsigned char mRno0;                    // +0x014
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mFree0;                   // +0x018
    unsigned char mFree1;                   // +0x019
    unsigned char _pad_1a[0x40 - 0x1a];
    MOD_HEAD * mpLoad_model;                // +0x040
    unsigned char _pad_44[0x50 - 0x44];
    unsigned char mModel[0x40];             // +0x050
    float mPos[4];                          // +0x090 (mModel +0x40)
    float mOld[4];                          // +0x0a0
    short mDir_x;                           // +0x0b0
    short mDir_y;                           // +0x0b2
    short mDir_z;                           // +0x0b4
    unsigned char _pad_b6[0xe0 - 0xb6];
    float (*mpWmat)[4];                     // +0x0e0
    unsigned char _pad_e4[0x174 - 0xe4];
    float (*mpScale)[4];                    // +0x174
    unsigned char _pad_178[0x21c - 0x178];
    classMOTION_BASE * mpMotion_base;       // +0x21c
    unsigned char _pad_220[0x234 - 0x220];
    classPHYSICS * mpPhysics;               // +0x234
    unsigned char _pad_238[0x260 - 0x238];
    float mScale_x;                         // +0x260
    unsigned char _pad_264[0x380 - 0x264];
    short mLife_max;                        // +0x380
    short mLife;                            // +0x382
    classWEAPON * mpParent;                 // +0x384
    unsigned char _pad_388[0x395 - 0x388];
    signed char mParent_wep_no;             // +0x395
    signed char mParent_wep_no_old;         // +0x396
    signed char mParent_jnt_status;         // +0x397
    signed char mParent_jnt_status_old;     // +0x398
    signed char mParent_jnt_status_ex;      // +0x399
    unsigned char _pad_39a[0x3b0 - 0x39a];
    unsigned char * mpModel_buf;            // +0x3b0
    unsigned char * mpMotion_buf;           // +0x3b4
    unsigned char _pad_3b8[8];
    float mInit_pos[4];                     // +0x3c0
    short mInit_dir[3];                     // +0x3d0
    unsigned char _pad_3d6[0x3f0 - 0x3d6];
    unsigned char mAdj_line[0xa0];          // +0x3f0
    unsigned char _pad_490[0x4b0 - 0x490];
    unsigned char mHit[0xc];                // +0x4b0
    unsigned char _pad_4bc[0x4e1 - 0x4bc];
    signed char mJump_flag;                 // +0x4e1
    unsigned char _pad_4e2[0x4e8 - 0x4e2];
    unsigned long mWep_equip_flag;          // +0x4e8
    unsigned long mWep_throw_flag;          // +0x4f0
    unsigned char _pad_4f8[4];
    float (*mpWep_blur_ofs_tbl)[4];         // +0x4fc
    void * mpInit_prog_adr;                 // +0x500
    void * mpProg_adr;                      // +0x504
    void * mpAfter_prog_adr;                // +0x508
    void * mpQuit_prog_adr;                 // +0x50c
    WEP_OFFSET_TBL * mpOfs_tbl;             // +0x510
    float * pExplode_tbl;
    signed char mThrow_out_flag;            // +0x518
    signed char mMotion_use_flag;           // +0x519
    unsigned char _pad_51a[0x550 - 0x51a];
    signed char mWater_check;               // +0x550
    void weapon_init(void);
    void weapon_move(void);
};

extern unsigned int DAT_004ea170;
extern unsigned long DAT_00434570[];
extern classMDR_MAN DAT_004b1bf8 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1ac0[] __attribute__((section(".sdata")));
extern unsigned char DAT_004be304;
extern classWORK_MAN DAT_004e69e0;
extern classVRAM DAT_004ecd50;
extern classHEAP DAT_004bd6c0;
extern WEP_DATA_TBL DAT_00451fc0[];
extern WEP_OFFSET_TBL * DAT_004321f0[];
extern classADJ_SCR_MAN DAT_004c8ad0;
extern WEP_HIT_INIT_INDEX DAT_0042cdb0[];
extern WEP_BLUR_INIT_TBL DAT_00433410[];
extern void * DAT_00435170[];
extern void * DAT_00435570[];
extern void * DAT_00435970[];
extern void * DAT_00435d70[];

extern "C" int info_get(classMDR_MAN *, classWEAPON *);
extern "C" void free(classWORK_MAN *, classWEAPON *);
extern "C" MDR_MAN_INFO * search(classMDR_MAN *, unsigned char, unsigned char, short);
extern "C" classTEX_HANDLE * get_tex_handle(classVRAM *, unsigned char, unsigned int);
extern "C" unsigned int Model_need_work_size(MOD_HEAD *, unsigned int);
extern "C" void * malloc(classHEAP *, unsigned int, unsigned int);
extern "C" void init(void *, MOD_HEAD *, classTEX_HANDLE *, unsigned char *, unsigned int);
extern "C" void init_parts_disp_control(void *, unsigned char, unsigned char, unsigned char);
extern "C" int PHYSICS_get_need_work_size(void *, int, int);
extern "C" void FUN_0032ce30(classPHYSICS *, unsigned char *, void *, int, int);
extern "C" void jnt_param_set(classWEAPON *, int);
extern "C" void init_indirect(void *, classADJ_SCR_MAN *, void *, void *, int);
extern "C" void FUN_00173550(void *, classWEAPON *, int);
extern "C" void hit_work_set(void *, int, int, int, float (*)[4], float *, float *, float, int, float, float);
extern "C" void Set_weapon_blur(classWEAPON *, unsigned char, unsigned char, unsigned char);
extern "C" unsigned int Motion_need_work_size(unsigned char, unsigned char, unsigned int, unsigned int);
extern "C" void Motion_class_set(unsigned char *, classWEAPON *, unsigned char, unsigned char, unsigned int, unsigned int, unsigned char);
extern "C" void setup(classMOTION_BASE *, void *, int);
extern "C" void work_init(classMOTION_BASE *, int, int, int, int);
extern "C" signed char Effect_get_water_height(float *, float *);

void classWEAPON::weapon_init(void)
{
    classTEX_HANDLE * pTex_handle;
    WEP_HIT_INIT_INDEX * pHit_index;
    WEP_HIT_INIT_TBL * pHit_tbl;
    WEP_BLUR_INIT_TBL * pBlur_tbl;
    int file_size;
    int count;
    int life_max;
    unsigned int set_attr;
    float water_height;
    MDR_MAN_INFO * pInfo;
    unsigned int need_size;
    unsigned int mot_size;
    unsigned char motion_id;

    if (DAT_004ea170 & 0x400000) return;
    mBe_flag = 7;
    if (!mWep_equip_flag) mWep_equip_flag = DAT_00434570[mId];
    if (!mWep_throw_flag) mWep_throw_flag = mWep_equip_flag & 0x7000;
    if (!info_get(&DAT_004b1bf8, this)) {
        free(&DAT_004e69e0, this);
        return;
    }
    pInfo = search(&DAT_004b1bf8, mGroup, mId, mType);
    if (pInfo) {
        pTex_handle = get_tex_handle(&DAT_004ecd50, 3, pInfo->mTex0 + ((pInfo->mTex2 << 16) + (pInfo->mTex1 << 8)));
        if (!pTex_handle) {
            pTex_handle = get_tex_handle(&DAT_004ecd50, 2, pInfo->mTex0 + ((pInfo->mTex2 << 16) + (pInfo->mTex1 << 8)));
        }
    }
    set_attr = 0;
    if (mWep_equip_flag & 0x400000) set_attr = 0x2000;
    need_size = Model_need_work_size(mpLoad_model, set_attr);
    mpModel_buf = (unsigned char *)malloc(&DAT_004bd6c0, need_size, 16);
    if (!mpModel_buf) {
        free(&DAT_004e69e0, this);
        return;
    }
    new (mModel) classMODEL;
    init(mModel, mpLoad_model, pTex_handle, mpModel_buf, set_attr);
    mpScale = (float (*)[4])&mScale_x;
    init_parts_disp_control(mModel, mGroup, mId, mKind);
    file_size = PHYSICS_get_need_work_size(mModel, mGroup, mId);
    if (file_size) {
        file_size += 20;
        mpPhysics = (classPHYSICS *)malloc(&DAT_004bd6c0, file_size, 16);
        if (mpPhysics) {
            new (mpPhysics) classPHYSICS;
            FUN_0032ce30(mpPhysics, (unsigned char *)mpPhysics + 20, mModel, mGroup, mId);
        }
    }
    mParent_jnt_status = mFree0;
    if (mParent_jnt_status == 2) {
        if (!mpParent || (mpParent->mBe_flag & 8)) {
            *(int *)&mRno0 = 2;
            return;
        }
        mParent_wep_no = mFree1;
    } else {
        mParent_wep_no = -1;
        if (mParent_jnt_status == 11) {
            mParent_jnt_status_ex = mFree1;
        }
    }
    mJump_flag = 0;
    mParent_wep_no_old = -1;
    if (mWep_equip_flag & 3) {
        life_max = DAT_004b1ac0[DAT_004be304] * DAT_00451fc0[mId].mLife_max / 100;
    } else {
        life_max = DAT_00451fc0[mId].mLife_max;
    }
    if (life_max <= 0) life_max = 1;
    mLife_max = life_max;
    if (mLife < 0 || mLife > mLife_max) mLife = mLife_max;
    mpOfs_tbl = DAT_004321f0[mId];
    mInit_pos[1] += mpOfs_tbl->f[0];
    mInit_pos[3] = 1.0f;
    sceVu0CopyVector(mPos, mInit_pos);
    sceVu0CopyVector(mOld, mInit_pos);
    sceVu0CopyVector(mpWmat[3], mInit_pos);
    mDir_x = mInit_dir[0];
    mDir_y = mInit_dir[1];
    mDir_z = mInit_dir[2];
    jnt_param_set(this, 0);
    init_indirect(mAdj_line, &DAT_004c8ad0, mPos, mOld, 0);
    if ((pHit_index = &DAT_0042cdb0[mId])) {
        FUN_00173550(mHit, this, pHit_index->mNum);
        count = 0;
        if ((pHit_tbl = pHit_index->mpTbl)) {
            for (; count < pHit_index->mNum; count++) {
                hit_work_set(mHit, count, pHit_tbl->mJnt, 0, mpWmat, pHit_tbl->mOfs0, pHit_tbl->mOfs1,
                             pHit_tbl->mRad, pHit_tbl->mType, pHit_tbl->mLen, pHit_tbl->mSize);
                pHit_tbl++;
            }
        }
    } else {
        FUN_00173550(mHit, this, 0);
    }
    pBlur_tbl = &DAT_00433410[mId];
    if ((mpWep_blur_ofs_tbl = pBlur_tbl->mpOfs_tbl)) {
        Set_weapon_blur(this, pBlur_tbl->mA, pBlur_tbl->mB, pBlur_tbl->mC);
    }
    mMotion_use_flag = 0;
    if (mId == 205 || mId == 217) mMotion_use_flag = 1;
    if (mMotion_use_flag) {
        mot_size = Motion_need_work_size(1, 1, 0, 0);
        if (!(mpMotion_buf = (unsigned char *)malloc(&DAT_004bd6c0, mot_size, 16))) {
            mMotion_use_flag = 0;
        } else {
            if (mId == 205) {
                motion_id = 222;
            } else {
                motion_id = 223;
            }
            Motion_class_set(mpMotion_buf, this, 1, 1, 0, 0, motion_id);
            setup(mpMotion_base, mModel, 0);
            work_init(mpMotion_base, 0, -1, -1, -1);
            mpMotion_base->vf0();
            mpMotion_base->vf2(0, 0);
        }
    }
    mpInit_prog_adr = DAT_00435170[mId];
    mpProg_adr = DAT_00435570[mId];
    mpAfter_prog_adr = DAT_00435970[mId];
    mpQuit_prog_adr = DAT_00435d70[mId];
    if (mpInit_prog_adr) ((void (*)(classWEAPON *))mpInit_prog_adr)(this);
    *(int *)&mRno0 = 1;
    if (mParent_jnt_status != 2 || !(mWep_equip_flag & 0x10000000000UL)) {
        weapon_move();
    }
    mWater_check = Effect_get_water_height(mPos, &water_height);
}

#endif
