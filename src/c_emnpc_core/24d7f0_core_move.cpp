// Recovered from c_emnpc_core.cpp: core_move at 0x24d7f0, 4904 bytes.
// classEMNPC_CORE::core_move; damage_check inline, slope_calc_flag=1 hoist, jnt_no local

// classEMNPC_CORE::core_move at 0x24d7f0, 4904 bytes (c_emnpc_core.cpp).

#ifndef RECOVERED_CORE_MOVE_CPP
#define RECOVERED_CORE_MOVE_CPP

#include "include/vu0.h"

class classADJ_SCR { public: unsigned char _pad[0x10]; };
class classADJ_OBJ { public: unsigned char _pad[0xc]; };
class classHIT { public: int mEntry; unsigned char _pad[8]; };
class classLOCKON { public: unsigned char _pad[0x10]; };
class classAVOID_OBJ { public: unsigned char _pad[0x10]; };
class classMODEL_BASE { public: unsigned int mAttr; unsigned char _pad[0x3c]; };
class classMODEL : public classMODEL_BASE { };
class classCHAIN;
class classWORK_MAN;
class classENEMY_MAN;
class classLOCKON_MAN;
class classAVOID_OBJ_MAN;
class classHIT_MAN;
struct BODY_BURN_TBL;
struct QWORD;
struct AVOID_OBJ_QUE;

class classMOTION_BASE {
public:
    virtual void ctrl(void);                 // +0x08
    virtual int frame_ctrl(int);             // +0x0c
    virtual void v2(void);                   // +0x10
    virtual void v3(void);                   // +0x14
    virtual void trans(float *);             // +0x18
    virtual void calc(void);                 // +0x1c
    unsigned char _pad_4[0x34 - 4];
    unsigned int mCommon_attr;               // +0x34
};

class classMOTION_SPLINE : public classMOTION_BASE {
};

struct EM_RES_INFO {
    unsigned char _pad_0[0xb];
    unsigned char chest_jnt;        // +0xb
    unsigned char _pad_c[2];
    unsigned char neck_jnt;         // +0xe
};

struct HIT_WORK {
    unsigned char mFlag;            // +0x00
    unsigned char _pad_1[0xc - 1];
    float * mpPos;                  // +0x0c
    unsigned char _pad_10[0x70 - 0x10];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[0xb0 - 0x78];
    unsigned long mMaterial;        // +0xb0
};

class classCHARACTER {
public:
    unsigned char mBe_flag;         // +0x000
    unsigned char mGroup;           // +0x001
    unsigned char mId;              // +0x002
    unsigned char _pad_3[0x90 - 3];
    sceVu0FVECTOR mPos;             // +0x090
    unsigned char _pad_a0[0x6d8 - 0xa0];
    classCHARACTER * mpLockon;      // +0x6d8
};

class classWEAPON {
public:
    unsigned char mBe_flag;         // +0x000
    unsigned char _pad_1;
    unsigned char mId;              // +0x002
    unsigned char _pad_3[0x50 - 3];
    classMODEL mModel;              // +0x050
    unsigned char _pad_90[0x4e8 - 0x90];
    unsigned long mAttr;            // +0x4e8
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x380];
    void * mpParent;                // +0x380
};

struct HIT_WORK;
class classHIT;
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
class classEMNPC_CORE;
typedef void (*EMNPC_FUNC)(classEMNPC_CORE *);
typedef int (*EMNPC_IFUNC)(classEMNPC_CORE *);

class classEMNPC_CORE {
public:
    unsigned char mBe_flag; // +0x0
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[0x3];
    unsigned short mWork_status; // +0x6
    unsigned char mRes_group; // +0x8
    unsigned char mRes_id; // +0x9
    unsigned char _pad_a[0xa];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char _pad_18[0x8];
    unsigned long mCondition; // +0x20
    unsigned long mCondition_old; // +0x28
    unsigned long mCondition2; // +0x30
    unsigned long mCondition2_old; // +0x38
    unsigned char _pad_40[0x10];
    classMODEL mModel; // +0x50
    sceVu0FVECTOR mPos; // +0x90
    sceVu0FVECTOR mOld; // +0xa0
    unsigned char _pad_b0[0x2];
    short mDir_y; // +0xb2
    unsigned char _pad_b4[0x2c];
    sceVu0FMATRIX * mpMtx; // +0xe0
    unsigned char _pad_e4[0xd0];
    void * mp1b4; // +0x1b4
    unsigned char _pad_1b8[0x5c];
    classMOTION_BASE * mpMotion_base; // +0x214
    unsigned char _pad_218[0x4];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    classMOTION_BASE * mpMotion_sub; // +0x220
    unsigned char _pad_224[0x8];
    classCHAIN * mpChain; // +0x22c
    unsigned char _pad_230[0x50];
    classADJ_OBJ mAdj_obj; // +0x280
    unsigned int mAdj_attr; // +0x28c
    unsigned char _pad_290[0x80];
    sceVu0FVECTOR mPos_adj; // +0x310
    unsigned char _pad_320[0x60];
    short mLife_max; // +0x380
    short mLife; // +0x382
    unsigned char _pad_384[0x22];
    short mSecall_check; // +0x3a6
    unsigned char _pad_3a8[0x8];
    classADJ_SCR mAdj_scr; // +0x3b0
    unsigned char _pad_3c0[0x70];
    classHIT mHit; // +0x430
    classLOCKON mLockon; // +0x43c
    unsigned char _pad_44c[0x28];
    classCHARACTER * mpDamage_work; // +0x474
    classCHARACTER * mpDamage_parent; // +0x478
    unsigned char _pad_47c[0x10];
    signed char mHold_damage_flag; // +0x48c
    unsigned char _pad_48d[0x3b];
    signed char mJump_flag; // +0x4c8
    unsigned char _pad_4c9[0x1];
    signed char mCarry_flag; // +0x4ca
    unsigned char _pad_4cb[0x1];
    signed char mArrow_flag; // +0x4cc
    signed char mMuteki_flag; // +0x4cd
    unsigned char mCloth_flag; // +0x4ce
    unsigned char mHelmet_flag; // +0x4cf
    unsigned char _pad_4d0[0x3];
    signed char mMap_color; // +0x4d3
    unsigned char _pad_4d4[0x4];
    short mBurn_flag; // +0x4d8
    short mOil_flag; // +0x4da
    short mHoney_flag; // +0x4dc
    unsigned char _pad_4de[0xe];
    float mJnt_height; // +0x4ec
    float mJnt_height_old; // +0x4f0
    signed char mHead_dir_ctrl_flag; // +0x4f4
    signed char mWaist_dir_ctrl_flag; // +0x4f5
    unsigned char _pad_4f6[0x1e];
    classCHARACTER * mpTarget; // +0x514
    unsigned char _pad_518[0x4];
    classWEAPON * mpWeapon[13]; // +0x51c
    unsigned char _pad_550[0x86];
    signed char mArrow_num; // +0x5d6
    unsigned char _pad_5d7[0x19];
    BODY_BURN_TBL ** mpBody_effect_tbl; // +0x5f0
    unsigned char _pad_5f4[0x3];
    unsigned char mUpdate_matrix_flag; // +0x5f7
    unsigned char _pad_5f8[0x68];
    unsigned char mButtobi_atck_hit_flag; // +0x660
    unsigned char _pad_661[0x33];
    EMNPC_FUNC mpMove_func[5]; // +0x694
    EMNPC_FUNC mpTalk_func_adr; // +0x6a8
    unsigned char _pad_6ac[0xc];
    EMNPC_FUNC mpAfter_prog_adr; // +0x6b8
    EMNPC_IFUNC mpAttack_check_func_adr; // +0x6bc
    unsigned char _pad_6c0[0x4];
    EMNPC_IFUNC mpDamage_check_func_adr; // +0x6c4
    unsigned char _pad_6c8[0x8];
    EMNPC_FUNC mpModel_ctrl_func_adr; // +0x6d0
    unsigned char _pad_6d4[0x14];
    unsigned int mParts_group_rest_flag; // +0x6e8
    unsigned char _pad_6ec[0xe];
    signed char mScr_sp_flag; // +0x6fa
    signed char mHand_chg_cancel_flag; // +0x6fb
    unsigned char _pad_6fc[0x14];
    unsigned int mCtrl_attr; // +0x710
    unsigned char _pad_714[0x8];
    unsigned char mDamage_flag; // +0x71c
    unsigned char _pad_71d[0x2];
    unsigned char mLockon_cancel_flag; // +0x71f
    unsigned char _pad_720[0x6];
    short mTotal_damage; // +0x726
    short mTotal_damage_timer; // +0x728
    unsigned char _pad_72a[0x6];
    signed char mAdj_off_flag; // +0x730
    unsigned char _pad_731[0xb];
    float mMove_dist; // +0x73c
    short mDir_y_old; // +0x740
    short mFrame_move_ang; // +0x742
    float mPl_dist; // +0x744
    float mTarget_dist; // +0x748
    unsigned char _pad_74c[0x2];
    signed char mView_camera_flag; // +0x74e
    unsigned char _pad_74f[0x1];
    short mNeck_adj_flag; // +0x750
    unsigned char _pad_752[0x2];
    signed char mTalk_enable_flag; // +0x754
    signed char mTalk_start_flag; // +0x755
    signed char mTalk_mask_flag; // +0x756
    signed char mMsg_exist_flag; // +0x757
    unsigned char _pad_758[0x18];
    signed char mCloth_init_flag; // +0x770
    signed char mHelmet_init_flag; // +0x771
    unsigned char _pad_772[0x2];
    signed char mHead_move_flag; // +0x774
    signed char mHead_move_mask_flag; // +0x775
    unsigned char _pad_776[0x1];
    signed char mSelf_fall_req_flag; // +0x777
    unsigned char _pad_778[0x2];
    signed char mBattle_entry_flag; // +0x77a
    signed char mBattle_permit_flag; // +0x77b
    signed char mDie_check_flag; // +0x77c
    signed char mDie_recover_flag; // +0x77d
    unsigned char _pad_77e[0x3];
    signed char mBurned_die_flag; // +0x781
    signed char mBurned_color; // +0x782
    unsigned char _pad_783[0x2d];
    sceVu0FVECTOR mDamage_pos; // +0x7b0
    short mWep_chg_disable_timer; // +0x7c0
    unsigned char _pad_7c2[0x5];
    signed char mNo_damage_flag; // +0x7c7
    unsigned char _pad_7c8[0x8];
    signed char mAlert_check_flag; // +0x7d0
    signed char mAlert_off_ok_flag; // +0x7d1
    unsigned char _pad_7d2[0x2];
    signed char mAlert_check_flag_old; // +0x7d4
    unsigned char _pad_7d5[0x7];
    float mSize_ratio_y; // +0x7dc
    unsigned char _pad_7e0[0x10];
    classAVOID_OBJ mAvoid_obj; // +0x7f0

    int damage_check(void) {
        int ret = 0;
        if (mpDamage_check_func_adr) {
            ret = mpDamage_check_func_adr(this);
            if (!get_hit_work_adr(&mHit, 0)) return 0;
        }
        return ret;
    }
    void core_move(void);
};

struct EM_REQ {
    int mFlag;
    classEMNPC_CORE * mpWork;
};

extern EM_RES_INFO ** DAT_00432c40[];
extern unsigned int DAT_004ea170;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004be564;
extern unsigned char DAT_00551403;
extern classCHARACTER * DAT_004e6e60;
extern float * DAT_00507e20;
extern classWORK_MAN DAT_004e69e0;
extern unsigned char DAT_00436170[];
extern classENEMY_MAN DAT_004e7ce0;
extern classLOCKON_MAN DAT_004e7080;
extern classAVOID_OBJ_MAN DAT_00556c50;
extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));
extern int DAT_00568d64;
extern classEMNPC_CORE * DAT_00568964[];
extern int DAT_00568960[];

extern "C" float Vu0_distance(float *, float *);
extern "C" void prepare(classADJ_SCR *);
extern "C" void FUN_00171ce0(classADJ_OBJ *);
extern "C" void FUN_001732c0(classHIT *);
extern "C" void muteki_ctrl(classEMNPC_CORE *);
extern "C" void stun_ctrl(classEMNPC_CORE *);
extern "C" void com_attack_combo_check(classEMNPC_CORE *);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void follow_ctrl(classEMNPC_CORE *);
extern "C" unsigned int Set_body_oil(classEMNPC_CORE *, BODY_BURN_TBL *);
extern "C" classOBJ_MODEL * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" float Fpu_distance(float *, float *);
extern "C" void Se_kill(unsigned int, classEMNPC_CORE *);
extern "C" void se_call(unsigned int, classEMNPC_CORE *, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int Set_body_blood(classEMNPC_CORE *, BODY_BURN_TBL *);
extern "C" void parts_disp_left_hand(classMODEL *, int);
extern "C" void parts_disp_right_hand(classMODEL *, int);
extern "C" void set_base_color(classMODEL_BASE *, unsigned int, unsigned int, unsigned int);
extern "C" void hit_stop_move(classEMNPC_CORE *);
extern "C" int aux_trans_check(classEMNPC_CORE *);
extern "C" void com_adj_offset_set(classEMNPC_CORE *);
extern "C" void size_ratio_set(classADJ_OBJ *, float, float, float, int);
extern "C" int Obj_adjust(classADJ_OBJ *, unsigned int);
extern "C" void adj_scr_sub(classEMNPC_CORE *);
extern "C" void die_cnt_set(classENEMY_MAN *, classEMNPC_CORE *);
extern "C" void kill_set(classENEMY_MAN *, classEMNPC_CORE *);
extern "C" void vanish_set(classENEMY_MAN *, classEMNPC_CORE *);
extern "C" void weapon_quit(classWEAPON *);
extern "C" void slope_adjust(classMOTION_BASE *, unsigned int, float, float *, float *);
extern "C" void blend(classMOTION_SPLINE *);
extern "C" void ik_world_calc(classMOTION_SPLINE *);
extern "C" void ik_blend(classMOTION_SPLINE *);
extern "C" void ik_local_calc(classMOTION_SPLINE *, float *);
extern "C" void fall_down(classMOTION_BASE *, float *);
extern "C" void snd_seq_call(classEMNPC_CORE *);
extern "C" void com_wep_blur_ctrl(classEMNPC_CORE *);
extern "C" void all_param_clear(classHIT *);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned long guard_attr_get(classEMNPC_CORE *);
extern "C" unsigned long guard_material_get(classEMNPC_CORE *, int);
extern "C" void com_damage_buttobi_hit_param_set(classEMNPC_CORE *);
extern "C" int lockon_entry(classLOCKON_MAN *, classLOCKON *, unsigned char);
extern "C" AVOID_OBJ_QUE * entry(classAVOID_OBJ_MAN *, classAVOID_OBJ *);
extern "C" void com_lockon_param_set(classEMNPC_CORE *, classCHARACTER *, void *);
extern "C" void draw_life_gauge(classEMNPC_CORE *, float *);
extern "C" void view_camera_set(classENEMY_MAN *, classEMNPC_CORE *, int);
extern "C" void view_camera_clear(classENEMY_MAN *, classEMNPC_CORE *);
extern "C" int scene_talk_disable_check(classENEMY_MAN *, classEMNPC_CORE *);
extern "C" void swap_wb(classMODEL_BASE *);
extern "C" void com_update_matrix(classEMNPC_CORE *);
extern "C" int hit_entry(classHIT_MAN *, classHIT *);
extern "C" void move(classCHAIN *, classMODEL_BASE *, unsigned char, classMODEL_BASE *);
extern "C" void draw_entry(classMODEL *, QWORD *);

#define JNT(no) (DAT_00432c40[mRes_group][mRes_id]->no)

void classEMNPC_CORE::core_move(void)
{
    int hit_flag = 0;
    int i;
    int dmg;
    int jnt_no;
    long hit_attr;
    unsigned int slope_calc_flag;
    classOBJ_MODEL * pObj;
    classCHARACTER * pLockon_target;
    classCHARACTER * pChr;
    classMODEL_BASE * pModel;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR gpos;

    if (!(DAT_004ea170 & 0x40000000)) {
        mCondition_old = mCondition;
        mCondition = 0;
        mCondition2_old = mCondition2;
        mCondition2 = 0;
        sceVu0CopyVector(mOld, mPos);
        mJnt_height_old = mJnt_height;
        jnt_no = JNT(chest_jnt);
        mJnt_height = mpMtx[jnt_no][3][1];
        mDir_y_old = mDir_y;
        if (DAT_004e6e60) {
            mPl_dist = Vu0_distance(mPos, DAT_004e6e60->mPos);
        } else {
            mPl_dist = 0.0f;
        }
        if (mpTarget) {
            mTarget_dist = Vu0_distance(mPos, mpTarget->mPos);
        } else {
            mTarget_dist = 0.0f;
        }
        prepare(&mAdj_scr);
        FUN_00171ce0(&mAdj_obj);
        FUN_001732c0(&mHit);
        if (!(mCtrl_attr & 0x20)) {
            mScr_sp_flag = 0;
        } else {
            mScr_sp_flag = 1;
        }
        mBattle_entry_flag = 0;
        mDie_recover_flag = 0;
        mHead_move_mask_flag = 0;
        mLockon_cancel_flag = 0;
        mSelf_fall_req_flag = 0;
        mHand_chg_cancel_flag = 0;
        mButtobi_atck_hit_flag = 0;
        mAlert_check_flag_old = mAlert_check_flag;
        mAlert_check_flag = 0;
        if (!(mCtrl_attr & 1)) {
            if (mpMotion_base == mpMotion_spline) {
                if (mpMotion_spline) mpMotion_spline->ctrl();
            } else if (mpMotion_base) {
                mpMotion_base->ctrl();
            }
        }
        muteki_ctrl(this);
        stun_ctrl(this);
        com_attack_combo_check(this);
        mAdj_off_flag = 0;
        mWaist_dir_ctrl_flag = 0;
        mHead_dir_ctrl_flag = 0;
        if (mBe_flag & 1) {
            if (mTotal_damage_timer > 0) {
                mTotal_damage_timer--;
                if (mTotal_damage_timer <= 0) mTotal_damage = 0;
            }
            if ((mpAttack_check_func_adr ? mpAttack_check_func_adr(this) : 0) >= 0) {
                dmg = damage_check();
                if (!dmg && mpTalk_func_adr && mRno1 != 5 && mTalk_start_flag) {
                    mRno1 = 5;
                    mRno2 = 0;
                    mRno3 = 0;
                }
            }
            mNo_damage_flag = 0;
            follow_ctrl(this);
            if (mpWeapon[0] && (mpWeapon[0]->mAttr & 0x40000000)) {
                mCarry_flag = 1;
            } else {
                mCarry_flag = 0;
            }
            if (mpWeapon[1] && (mpWeapon[1]->mAttr & 0x200000000000UL)) {
                if (!mArrow_flag) {
                    if (mArrow_num > 0) {
                        mArrow_flag = 1;
                    } else {
                        mArrow_flag = -1;
                    }
                }
            } else {
                mArrow_flag = 0;
            }
            if (mOil_flag > 0) {
                mOil_flag--;
                mCondition |= 0x40000000000UL;
                if (*mpBody_effect_tbl && !(mCondition_old & 0x40000000000UL)) {
                    Set_body_oil(this, *mpBody_effect_tbl);
                }
            }
            if (mBurn_flag > 0) {
                mBurn_flag--;
                mCondition |= 0x20000000000UL;
                if (*mpBody_effect_tbl && !(mCondition_old & 0x20000000000UL)) {
                    pObj = malloc(&DAT_004e69e0, 12, 8, 2, 0);
                    if (pObj) pObj->mpParent = this;
                }
                sceVu0CopyVector(pos, DAT_00507e20);
                pos[3] = 1.0f;
                if (Fpu_distance(mPos, pos) > 1500.0f) {
                    Se_kill(0x4c00600, this);
                    mSecall_check &= 0xff00;
                } else {
                    if (mSecall_check & 0xff) {
                        se_call(0x4c00600, this, pos, 4, 0, 0);
                    } else {
                        se_call(0x4c00600, this, pos, 0, 0, 0);
                        mSecall_check |= 0x50;
                    }
                    mSecall_check--;
                }
            }
            if (mHoney_flag > 0) {
                mHoney_flag--;
                mCondition |= 0x80000000000UL;
                if (*mpBody_effect_tbl && !(mCondition_old & 0x80000000000UL)) {
                    Set_body_oil(this, *mpBody_effect_tbl);
                }
            }
            if (mLife * 100 / mLife_max < 30 && mLife >= 0) {
                mCondition |= 0x100000000000UL;
                if (!(mCondition_old & 0x100000000000UL)) {
                    Set_body_blood(this, *mpBody_effect_tbl);
                }
            }
            if ((mCtrl_attr & 0x2000000) && !mCloth_init_flag && mpWeapon[11]) {
                unsigned char cloth = DAT_00436170[mpWeapon[11]->mId];
                if (cloth != 255) {
                    mCloth_flag = cloth;
                    mCloth_init_flag = 1;
                }
            }
            if ((mCtrl_attr & 0x4000000) && !mHelmet_init_flag && mpWeapon[10]) {
                mHelmet_flag = DAT_00436170[mpWeapon[10]->mId];
                mHelmet_init_flag = 1;
            }
            if (mWep_chg_disable_timer > 0) mWep_chg_disable_timer--;
            if (mDamage_flag) {
                if ((pChr = mpDamage_parent) && (pChr->mBe_flag & 8)) {
                    mpDamage_parent = 0;
                    sceVu0CopyVector(mDamage_pos, pChr->mPos);
                }
                if (mpDamage_work && (mpDamage_work->mBe_flag & 8)) mpDamage_work = 0;
            }
            if (mpTarget && (mpTarget->mBe_flag & 8)) mpTarget = 0;
            if (mpMove_func[mRno1]) mpMove_func[mRno1](this);
            if ((mCtrl_attr & 0x1000000) && !mHand_chg_cancel_flag) {
                i = 1;
                if (!mpWeapon[0] && !mpWeapon[1]) i = 0;
                parts_disp_left_hand(&mModel, i);
                parts_disp_right_hand(&mModel, i);
            }
            if (mBurned_die_flag) {
                if (--mBurned_color < 24) mBurned_color = 24;
                set_base_color(&mModel, mBurned_color, mBurned_color, mBurned_color);
                for (i = 0; i < 13; i++) {
                    if (mpWeapon[i]) set_base_color(&mpWeapon[i]->mModel, mBurned_color, mBurned_color, mBurned_color);
                }
            }
            if ((mCondition2 & 0x4fe) && !(mCondition2 & 0x100080000UL)) {
                mAlert_check_flag = mAlert_check_flag_old;
                mAlert_off_ok_flag = 0;
            }
            if (mpModel_ctrl_func_adr) mpModel_ctrl_func_adr(this);
            if (!(mCtrl_attr & 1)) hit_stop_move(this);
            if (!(mCtrl_attr & 1)) {
                if (mpMotion_base == mpMotion_spline) {
                    mpMotion_spline->frame_ctrl(0);
                    if (!(mpMotion_spline->mCommon_attr & 0x40000000)) mpMotion_spline->trans(mPos);
                } else {
                    mpMotion_base->frame_ctrl(0);
                    mpMotion_base->trans(mPos);
                }
            }
            aux_trans_check(this);
        }
        sceVu0CopyVector(mPos_adj, mPos);
        if (!(mCtrl_attr & 2)) com_adj_offset_set(this);
        if (mCondition2 & 8) {
            size_ratio_set(&mAdj_obj, 1.0f, mSize_ratio_y, 1.0f, 0);
        } else {
            size_ratio_set(&mAdj_obj, 1.0f, 1.0f, 1.0f, 0);
        }
        if (mJump_flag < 2 && (!(mCondition2 & 0x1800000000UL) || DAT_004e6e60->mpLockon == (classCHARACTER *)this)
            && !(mAdj_off_flag & 1) && !mHold_damage_flag) {
            mAdj_attr &= ~1;
        } else {
            mAdj_attr |= 1;
        }
        if (mUpdate_matrix_flag) Obj_adjust(&mAdj_obj, 0);
        adj_scr_sub(this);
        if (mJump_flag && mPos[1] < -3000.0f) {
            die_cnt_set(&DAT_004e7ce0, this);
            kill_set(&DAT_004e7ce0, this);
            vanish_set(&DAT_004e7ce0, this);
            *(unsigned int *)&mRno0 = 2;
            for (i = 0; i < 13; i++) {
                if (mpWeapon[i]) weapon_quit(mpWeapon[i]);
            }
            return;
        }
        if (!(mCtrl_attr & 1)) {
            slope_calc_flag = 1;
            if (mpMotion_base == mpMotion_spline) {
                if (!(mpMotion_spline->mCommon_attr & 0x40000000)) {
                    slope_adjust(mpMotion_spline, slope_calc_flag, mPos[1], mPos, mOld);
                    blend(mpMotion_spline);
                    ik_world_calc(mpMotion_spline);
                    ik_blend(mpMotion_spline);
                    ik_local_calc(mpMotion_spline, mPos);
                    mpMotion_spline->calc();
                    fall_down(mpMotion_spline, mPos);
                }
            } else if (mpMotion_base == mpMotion_sub) {
                mpMotion_sub->calc();
            }
            snd_seq_call(this);
            com_wep_blur_ctrl(this);
        }
        if (get_hit_work_adr(&mHit, 0)) {
            all_param_clear(&mHit);
            get_hit_work_adr(&mHit, 0)->mAttr = 0;
            if (mCondition2 & 0x1000000000UL) {
                HIT_WORK * pHit_wk = get_hit_work_adr(&mHit, 0);
                if (pHit_wk) pHit_wk->mpPos = mpMtx[2][3];
            }
            if (!mMuteki_flag) {
                get_hit_work_adr(&mHit, 0)->mFlag = 1;
            } else {
                get_hit_work_adr(&mHit, 0)->mFlag = 0;
            }
            if (mHit.mEntry && !(mCtrl_attr & 0x20000) && !(mCondition2 & 0x800000000UL)) {
                if (((mCtrl_attr & 1) ? 0UL : (seq_get(mpMotion_spline, 0) & 0x80000UL)) && !(mCondition2 & 0x1000000000UL)) {
                    hit_attr = 0x0d00000000000000UL;
                } else {
                    hit_attr = 0x0c00000000000000UL;
                }
                if (mCondition2 & 0x1000000000UL) hit_attr |= 0x0400000000000000UL;
                if (mCtrl_attr & 0x8000) hit_attr &= ~0x0400000000000000UL;
                hit_attr |= guard_attr_get(this);
                get_hit_work_adr(&mHit, 0)->mAttr = hit_attr;
                hit_attr = guard_material_get(this, -1);
                get_hit_work_adr(&mHit, 0)->mMaterial = hit_attr;
                hit_flag = 1;
            }
            com_damage_buttobi_hit_param_set(this);
        }
        if (DAT_004e6e60 && mLife < 0 && DAT_004e6e60->mpLockon != (classCHARACTER *)this) mLockon_cancel_flag = 1;
        if ((DAT_00551403 & 0x10) && mDie_check_flag) mLockon_cancel_flag = 1;
        if (!(mCondition2 & 0x800000000UL) && !(mCtrl_attr & 8)) lockon_entry(&DAT_004e7080, &mLockon, mLockon_cancel_flag);
        if (mLife >= 0) entry(&DAT_00556c50, &mAvoid_obj);
        if (mCtrl_attr & 0x10) mWaist_dir_ctrl_flag &= ~1;
        if (mHead_move_flag && !mHead_move_mask_flag && !(mCondition2 & 0x14000004feUL) && !mNeck_adj_flag) {
            mHead_dir_ctrl_flag |= 1;
        }
        pLockon_target = mpTarget;
        if (pLockon_target) {
            switch (pLockon_target->mGroup) {
            case 0:
            case 1:
            case 2:
                break;
            default:
                pLockon_target = 0;
                break;
            }
        }
        if (!(mCtrl_attr & 0x10000000)) com_lockon_param_set(this, pLockon_target, 0);
        if ((DAT_004be564 & 0x40) && !(DAT_004ea16c & 0x8000000) && mLife >= 0 && !(mCtrl_attr & 0x80)
            && DAT_004e6e60 && DAT_004e6e60->mpLockon == (classCHARACTER *)this) {
            sceVu0CopyVector(gpos, mpMtx[JNT(neck_jnt)][3]);
            gpos[1] += 50.0f;
            draw_life_gauge(this, gpos);
        }
        if (mView_camera_flag) {
            if (mView_camera_flag == 1) view_camera_set(&DAT_004e7ce0, this, 0);
            if (mView_camera_flag == -1) {
                view_camera_clear(&DAT_004e7ce0, this);
                mView_camera_flag = 0;
            }
        }
        if (mpTalk_func_adr && mMsg_exist_flag && !mTalk_mask_flag && !mJump_flag && !(mCtrl_attr & 0x20000000)
            && scene_talk_disable_check(&DAT_004e7ce0, this)) {
            mTalk_enable_flag = 1;
        } else {
            mTalk_enable_flag = 0;
        }
        mBattle_permit_flag = 1;
        mMove_dist = Vu0_distance(mPos, mOld);
        mFrame_move_ang = mDir_y - mDir_y_old;
        if (mpAfter_prog_adr) mpAfter_prog_adr(this);
    }
    pModel = &mModel;
    if (pModel) swap_wb(pModel);
    if (!(mWork_status & 2)) return;
    com_update_matrix(this);
    if (hit_flag && mUpdate_matrix_flag) hit_entry(&DAT_004b1c08, &mHit);
    if ((mCondition2 & 0x80) || (mCondition2 & 0x400000000UL)) {
        mModel.mAttr |= 0x10000;
    } else {
        mModel.mAttr &= ~0x10000;
    }
    if (mpChain && mp1b4 && !(mModel.mAttr & 0x40)) {
        if (!(DAT_004ea170 & 0x40000000)) {
            move(mpChain, &mModel, !(mBe_flag & 1), 0);
        } else {
            move(mpChain, &mModel, 1, 0);
        }
    }
    if (DAT_004be564 & 0x200) {
        if (mId != 240) {
            if (mMap_color == 2 || mMap_color == 8 || mMap_color == 9) mModel.mAttr |= 0x200;
        } else if (mParts_group_rest_flag & 8) {
            mModel.mAttr |= 0x200;
        }
    }
    draw_entry(&mModel, 0);
    if (DAT_00568d64 < 128 && mpMtx) {
        DAT_00568964[DAT_00568d64 * 2] = this;
        DAT_00568960[DAT_00568d64 * 2] = 1;
        DAT_00568d64++;
    }
}

#endif
