// Recovered from c_weapon.cpp: weapon_move at 0x1a5f20, 2368 bytes.
// classWEAPON::weapon_move; PTMF table (--data 0x42c220); dead y stores for empty status test

// classWEAPON::weapon_move at 0x1a5f20, 2368 bytes.

#ifndef RECOVERED_WEAPON_MOVE_CPP
#define RECOVERED_WEAPON_MOVE_CPP

#include "include/vu0.h"

class ADJ_OBJ_WORK;
class ADJ_SCR_FORM_WORK;
class HIT_WORK;
class MD_PARTS_WORK;
class MOD_HEAD;
class WEP_OFFSET_TBL;
class _JNT_WK;
class classADJ_SCR_MAN;
class classCHAIN;
class classMIMESEQ;
class classMOTION_BASE;
class classMOTION_DIFF;
class classMOTION_EVENT;
class classMOTION_QUATERNION;
class classPHYSICS;
class classTEX_HANDLE;

class classMOTION_SPLINE {
public:
    virtual void move();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int blend);
    virtual void v20();
    virtual void pos_set(float *pos);
    virtual void after();
};

// class classWORK_CORE, DWARF record 0x46092
class classWORK_CORE {
public:
    unsigned char mBe_flag;
    unsigned char mGroup;
    unsigned char mId;
    unsigned char mType;
    unsigned char mKind;
    unsigned char mSet_no;
    unsigned short mWork_status;
    unsigned char mRes_group;
    unsigned char mRes_id;
    unsigned char mRes_type;
    unsigned char mRes_kind;
    int mWork_unq_id;
    unsigned char mCtrl_type;
    unsigned char mSub_type;
    signed char mSet_file_type;
    unsigned char work_core_reserved[1];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mFree0;
    unsigned char mFree1;
    unsigned char mFree2;
    unsigned char mFree3;
    unsigned char _pad1_4[4];
    unsigned long mCondition;
    unsigned long mCondition_old;
    unsigned long mCondition2;
    unsigned long mCondition2_old;
};
// class QWORD, DWARF record 0x4d9d5
class QWORD {
public:
    unsigned long I64[2];
};
// class classMODEL_BASE, DWARF record 0x62673
class classMODEL_BASE {
public:
    unsigned int mAttribute;
    unsigned int mAttribute_old;
    unsigned char _pad3_8[8];
    float mDir_mat[3][4];
    float mPos_x;
    float mPos_y;
    float mPos_z;
    float mPos_w;
    float mOld_x;
    float mOld_y;
    float mOld_z;
    float mOld_w;
    short mDir_x;
    short mDir_y;
    short mDir_z;
    short mDir_w;
    unsigned short mParts_num;
    unsigned short mJnt_num;
    unsigned char *mpJnt_parent;
    unsigned char *mpJnt_info;
    float (*mpJnt_offset)[4];
    MOD_HEAD *mpMod;
    MD_PARTS_WORK *mpParts;
    _JNT_WK *mpJnt;
    float mCenter_r;
    float (*mpCenter)[4];
    classTEX_HANDLE *mpTex_handle;
    float ((*mpWmat)[4])[4];
    unsigned char _pad4_12[12];
    float mModelMask[4][4];
    QWORD mParts_disp_on;
    QWORD mParts_disp_off;
    float mScale[4];
    float mScale_inv[4];
    classMODEL_BASE *mpOya_model;
    float (*mpScale)[4];
    unsigned int mParts_disp_attr;
    unsigned int mParts_disp_old;
    unsigned char mFade_alpha;
    unsigned char mDisp_status;
    unsigned char mDisp_kind;
    unsigned char mDisp_kind_num;
    unsigned char _pad5_12[12];
    unsigned char mUnique_id;
    unsigned char mRarm_jnt_no;
    unsigned char mLarm_jnt_no;
    unsigned char mDisp_timer;
    float mCover_rate;
    QWORD *mpTag_start;
    QWORD *mpTag_end;
    QWORD *mpTag_end_ex;
    void *mpFt;
    void *mpFenv;
    float ((*mpLc)[4])[4];
    float ((*mpLv)[4])[4];
    float ((*mpWnmat)[4])[4];
    QWORD *(mpTag_start_wb[2]);
    QWORD *(mpTag_end_wb[2]);
    void *(mpFt_wb[2]);
    void *(mpFenv_wb[2]);
    float ((*(mpLc_wb[2]))[4])[4];
    float ((*(mpLv_wb[2]))[4])[4];
    float ((*(mpWnmat_wb[2]))[4])[4];
    QWORD *mVu_code_tbl;
    unsigned char mMod_type;
    unsigned char mUnit_disp_flag;
    unsigned char mdummy[10];
    unsigned char _pad6_16[16];
};
// class classMODEL, DWARF record 0x44d7f
class classMODEL : public classMODEL_BASE {
public:

};
// class classADJ_OBJ, DWARF record 0x5356a
class classADJ_OBJ {
public:
    signed char mWork_num;
    signed char mEntry_num;
    unsigned char _pad9_2[2];
    ADJ_OBJ_WORK *mpWork_adr;
    classWORK_CORE *mpParent;
    unsigned int mAttr;
    unsigned int mAttr_old;
    unsigned short mAdj_flag;
    unsigned short mAdj_flag_old;
    signed char mPushed_flag;
    signed char reserved[3];
    void *mpPlayer_adr;
    void *mpNpc_adr;
    void *mpEnemy_adr;
    void *mpOm_adr;
    void *mpWep_adr;
    void *mpCtrl_adr;
    unsigned char _pad10_12[12];
    float mSlip_mat[4][4];
};
// class classOBJ_MODEL, DWARF record 0x47750
class classOBJ_MODEL : public classWORK_CORE {
public:
    MOD_HEAD *mpLoad_model;
    unsigned char _pad2_12[12];
    classMODEL mModel;
    classMOTION_BASE *mpMotion_base;
    classMOTION_BASE *mpMotion_game;
    classMOTION_EVENT *mpMotion_event;
    classMOTION_SPLINE *mpMotion_spline;
    classMOTION_QUATERNION *mpMotion_quaternion;
    classMOTION_DIFF *mpMotion_diff;
    unsigned int mShadow_type;
    classCHAIN *mpChain;
    classMIMESEQ *mpMIMeSeq;
    classPHYSICS *mpPhysics;
    unsigned char _pad7_8[8];
    float mSpd_x;
    float mSpd_y;
    float mSpd_z;
    float mSpd_w;
    float mRate_x;
    float mRate_y;
    float mRate_z;
    float mRate_w;
    float mScale_x;
    float mScale_y;
    float mScale_z;
    float mScale_w;
    short mTimer0;
    short mTimer1;
    unsigned char _pad8_12[12];
    classADJ_OBJ mAdj_obj;
    float mHeight;
    short mWeight;
    short mMomentum;
    unsigned char _pad11_8[8];
    float mBefore_adj_pos[4];
    unsigned int mEfc_flag;
    unsigned char *mpEfc_data_buff;
    int mCheck_result;
    unsigned char _pad12_4[4];
    float mGnd_pos[4];
    float mGnd_pos_old[4];
    float mGnd_norm[4];
    classADJ_SCR_MAN *mpGnd_manager;
    float (*mpCheck_pos)[4];
    float *mpCheck_ofs_y;
    unsigned int mGnd_manage_status;
    short mGnd_manage_time;
    short mGnd_manage_timer;
    unsigned char _pad13_12[12];
};
// class classADJ_SCR, DWARF record 0x4d45a
class classADJ_SCR {
public:
    classADJ_SCR_MAN *mpManager;
    void *mpParent;
    float (*mpPoint0)[4];
    float (*mpPoint1)[4];
    short mDir_y_old;
    signed char reserved[2];
    int mForm_work_num;
    int mForm_entry_num;
    ADJ_SCR_FORM_WORK *mpForm_work;
    float mFloor_check_ratio;
    classWORK_CORE *mpBreak_parent;
};
// class classADJ_SCR_LINE, DWARF record 0x648f8
class classADJ_SCR_LINE : public classADJ_SCR {
public:
    unsigned char _pad19_8[8];
    float mPoint0[4];
    float mPoint1[4];
    float mOffset[4];
    signed char mPoint_type;
    unsigned char _pad20_15[15];
    float mLine_pos0[4];
    float mLine_pos1[4];
    float mLine_dist;
    unsigned char _pad21_12[12];
};
// class classHIT, DWARF record 0x5fc70
class classHIT {
public:
    int mWork_num;
    HIT_WORK *mpWork_adr;
    classOBJ_MODEL *mpParent;
};
// class classWEAPON, DWARF record 0x48b45
class classWEAPON : public classOBJ_MODEL {
public:
    short mLife_max;
    short mLife;
    classOBJ_MODEL *mpParent;
    classOBJ_MODEL *mpParent_throw;
    classOBJ_MODEL *mpParent_rob_attack;
    classOBJ_MODEL *mpParent_rob_damage;
    signed char mParent_jnt_no;
    signed char mParent_wep_no;
    signed char mParent_wep_no_old;
    signed char mParent_jnt_status;
    signed char mParent_jnt_status_old;
    signed char mParent_jnt_status_ex;
    signed char mParent_jnt_status_ex_old;
    unsigned char _pad14_1[1];
    float mJnt_offset_x;
    float mJnt_offset_y;
    float mJnt_offset_z;
    short mJnt_rot_x;
    short mJnt_rot_y;
    short mJnt_rot_z;
    unsigned char _pad15_2[2];
    unsigned char *mpModel_buf;
    unsigned char *mpMotion_buf;
    unsigned char _pad16_8[8];
    float mInit_pos[4];
    short mInit_dir[3];
    unsigned char _pad17_2[2];
    float mCenter_pos_y;
    float mCenter_pos_y_old;
    signed char mWep_hit_cancel_flag;
    signed char mWep_hit_set_flag;
    signed char mWep_hit_throw_flag;
    unsigned char mSecall_timer;
    unsigned char _pad18_12[12];
    classADJ_SCR_LINE mAdj_line;
    float mAdj_pos0[4];
    float mAdj_pos1[4];
    classHIT mHit;
    int mScr_adj_flag;
    float mScr_adj_wall_norm[4];
    float mScr_adj_floor_norm[4];
    signed char mDamage_flag;
    signed char mJump_flag;
    short mBurn_flag;
    short mOil_flag;
    unsigned char _pad22_2[2];
    unsigned long mWep_equip_flag;
    unsigned long mWep_throw_flag;
    unsigned char mWep_throw_group;
    unsigned char mWep_blur_status;
    unsigned char mWep_blur_flag;
    unsigned char mWep_blur_attr;
    float (*mpWep_blur_ofs_tbl)[4];
    void *mpInit_prog_adr;
    void *mpProg_adr;
    void *mpAfter_prog_adr;
    void *mpQuit_prog_adr;
    WEP_OFFSET_TBL *mpOfs_tbl;
    float *pExplode_tbl;
    signed char mThrow_out_flag;
    signed char mMotion_use_flag;
    signed char mReflect_flag;
    signed char wep_researved[1];
    unsigned char _pad23_4[4];
    float mFloor_normal[4];
    void *mpFree;
    unsigned char _pad24_12[12];
    unsigned char mWep_free[16];
    signed char mWater_check;
    signed char mSalvo_check_flag;
    short mSalvo_check_timer;
    unsigned char _pad25_12[12];
    void weapon_move(void);
    void weapon_move_wait(void);
    void weapon_move_equip(void);
    void weapon_move_equip_reserved(void);
    void weapon_move_put(void);
    void weapon_move_fall(void);
    void weapon_move_rob(void);
    void weapon_move_hold(void);
    void weapon_move_break(void);
    void weapon_move_other(void);
    void weapon_move_vanish(void);
    void weapon_move_kill(void);
};


struct WEP_SHADOW_ENTRY {
    int type;
    classWEAPON *pWork;
};

extern int DAT_004ea170;
extern int DAT_004ea16c;
extern unsigned int DAT_00434d70[];
extern unsigned short DAT_0053e440;
extern unsigned short DAT_0053e326;
extern WEP_SHADOW_ENTRY DAT_00568960[];
extern int DAT_00568d64;

extern "C" float FUN_0011f6b0(float);
extern "C" void prepare(classHIT *);
extern "C" void swap_wb(classMODEL_BASE *);
extern "C" int Wep_break_able_check(unsigned long);
extern "C" void ik_world_calc(classMOTION_SPLINE *);
extern "C" void ik_local_calc(classMOTION_SPLINE *, float *);
extern "C" void set_parts_disp(classMODEL *, classWORK_CORE *);
extern "C" void update_matrix(classMODEL_BASE *, unsigned int);
extern "C" void set_state(classCHAIN *, int, int);
extern "C" void move(classCHAIN *, classMODEL_BASE *, unsigned char, classMODEL_BASE *);
extern "C" void FUN_0032c710(classPHYSICS *, int);
extern "C" void draw(classPHYSICS *);
extern "C" void draw_entry(classMODEL *, QWORD *);
extern "C" void hit_entry_set(classWEAPON *);

void classWEAPON::weapon_move(void)
{
    void (classWEAPON::*weapon_move_tbl[14])(void) = {
        &classWEAPON::weapon_move_wait,
        &classWEAPON::weapon_move_wait,
        &classWEAPON::weapon_move_equip,
        &classWEAPON::weapon_move_equip_reserved,
        &classWEAPON::weapon_move_put,
        &classWEAPON::weapon_move_put,
        &classWEAPON::weapon_move_fall,
        &classWEAPON::weapon_move_rob,
        &classWEAPON::weapon_move_hold,
        &classWEAPON::weapon_move_break,
        &classWEAPON::weapon_move_fall,
        &classWEAPON::weapon_move_other,
        &classWEAPON::weapon_move_vanish,
        &classWEAPON::weapon_move_kill,
    };
    float *pOfs;
    float y;

    mCondition_old = mCondition;
    mCondition = 0;
    mCondition2_old = mCondition2;
    mCondition2 = 0;
    sceVu0CopyVector(&mModel.mOld_x, &mModel.mPos_x);
    mParent_jnt_status_old = mParent_jnt_status;
    mParent_jnt_status_ex_old = mParent_jnt_status_ex;
    prepare(&mHit);
    mWep_hit_set_flag = 0;
    if (&mModel) {
        swap_wb(&mModel);
    }
    if (!(DAT_004ea170 & 0x400000) && (mBe_flag & 1)) {
        if (mLife <= 0 && !(mWep_equip_flag & 0x400000) && Wep_break_able_check(mWep_equip_flag)) {
            if (mParent_jnt_status != 6 && mParent_jnt_status != 2) {
                y = 0.0f;
            } else {
                y = 1.0f;
            }
            if (mParent_jnt_status != 9) {
                mParent_jnt_status = 9;
                mRno1 = 0;
            }
        }
        pOfs = (float *)((char *)mpOfs_tbl + 264);
        if (mBe_flag & 4) {
            mCenter_pos_y_old = mCenter_pos_y;
            y = pOfs[0] * FUN_0011f6b0(3.1415927f * (float)*(short *)((char *)mModel.mpJnt + 192) / 2048.0f) + pOfs[3];
            if (y < 0.0f) {
                mCenter_pos_y = 0.0f;
            } else {
                mCenter_pos_y = y;
            }
        } else {
            mCenter_pos_y_old = pOfs[0];
            mCenter_pos_y = pOfs[0];
        }
        (this->*weapon_move_tbl[mParent_jnt_status])();
        if (mpProg_adr) {
            ((void (*)(classWEAPON *))mpProg_adr)(this);
        }
        if (mParent_jnt_status != 2 && mParent_jnt_status != 13 && mModel.mPos_y < -3000.0f) {
            if (mParent_jnt_status != 13) {
                mParent_jnt_status = 13;
                mRno1 = 0;
            }
        }
        if (mMotion_use_flag && mpMotion_spline) {
            mpMotion_spline->move();
            mpMotion_spline->end_check(0);
            mpMotion_spline->pos_set(&mModel.mPos_x);
            ik_world_calc(mpMotion_spline);
            ik_local_calc(mpMotion_spline, &mModel.mPos_x);
            mpMotion_spline->after();
        }
    }
    if (mWork_status & 2) {
        if (!(mWep_equip_flag & 0x40000000) && ((unsigned long)DAT_00434d70[mId] & 0x3000)
            && (mParent_jnt_status == 0 || mParent_jnt_status == 1 || mParent_jnt_status == 8 || mParent_jnt_status == 3)) {
            mModel.mAttribute |= 0x80000;
        } else {
            mModel.mAttribute &= ~0x80000;
            if (mParent_jnt_status == 2 && !(mpParent->mWork_status & 2)) {
                return;
            }
        }
        if (mKind != 255 && mKind != mModel.mDisp_kind && (mId & 0xf0) != 0x80) {
            set_parts_disp(&mModel, this);
        }
        update_matrix(&mModel, 0);
        if (mpAfter_prog_adr) {
            ((void (*)(classWEAPON *))mpAfter_prog_adr)(this);
        }
        if (mpChain && mModel.mpWnmat) {
            if (DAT_004ea16c & 0x40000000) {
                set_state(mpChain, 4, DAT_0053e440);
                if (DAT_0053e326 == 1) {
                    set_state(mpChain, 1, 60);
                    set_state(mpChain, 0, 1);
                } else {
                    set_state(mpChain, 1, 0);
                }
            }
            if (!(mModel.mAttribute & 0x40)) {
                if (mpParent && mpParent->mModel.mpWnmat) {
                    if (mWep_equip_flag & 0x400000) {
                        move(mpChain, &mpParent->mModel, (DAT_004ea170 & 0x480000) != 0, 0);
                    } else {
                        move(mpChain, &mModel, (DAT_004ea170 & 0x480000) != 0, &mpParent->mModel);
                    }
                } else {
                    move(mpChain, &mModel, (DAT_004ea170 & 0x480000) != 0, 0);
                }
            }
        }
        if (mpPhysics) {
            FUN_0032c710(mpPhysics, 0);
            draw(mpPhysics);
        }
        if (mWep_equip_flag & 0x400000) {
            draw_entry(&mModel, mpParent->mModel.mpTag_end);
        } else {
            draw_entry(&mModel, 0);
        }
        if (DAT_00568d64 < 128 && mModel.mpWmat && (!mpParent || mpParent->mModel.mpWmat)) {
            DAT_00568960[DAT_00568d64].pWork = this;
            DAT_00568960[DAT_00568d64].type = 2;
            DAT_00568d64++;
        }
    }
    if (!(DAT_004ea170 & 0x400000)) {
        hit_entry_set(this);
    }
    if (mSalvo_check_flag) {
        switch (mSalvo_check_flag) {
        case 3:
            if (--mSalvo_check_timer < 0) {
                mSalvo_check_flag = 0;
            }
            if (mParent_jnt_status == 2 && mpParent && mpParent->mGroup) {
                mSalvo_check_flag = 0;
            }
            break;
        case 4:
            if (mParent_jnt_status == 0) {
                if (--mSalvo_check_timer < 0) {
                    mSalvo_check_flag = 0;
                }
            }
            if (mParent_jnt_status == 2 && mpParent && mpParent->mGroup) {
                mSalvo_check_flag = 0;
            }
            break;
        }
    }
}

#endif
