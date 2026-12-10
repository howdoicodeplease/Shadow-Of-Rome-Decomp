// Recovered from c_player.cpp: core_move at 0x14b090, 5288 bytes.

// classPLAYER::core_move (0x14b090)

#ifndef RECOVERED_CORE_MOVE_CPP
#define RECOVERED_CORE_MOVE_CPP

#include "include/vu0.h"

class ACT_ATR_PARAM;
class ADJ_OBJ_WORK;
class ADJ_SCR_FORM_WORK;
class ADJ_SCR_PRIM;
class HIT_WORK;
class ITEM_CARRY_INFO;
class LOCKON_WORK;
class MD_PARTS_WORK;
class MOD_HEAD;
class PAD_CUSTOM;
class PAD_DATA;
class PL_MOVE_INPUT;
class QWORD;
class SCREFC_FOCUS;
class SCREFC_HDR;
class SCREFC_MODULE;
class SCREFC_WORK;
class WEP_ATTACK_PARAM_INIT_TBL;
class WEP_MOTION_ID_TBL;
class _JNT_WK;
class classADJ_OBJ;
class classADJ_SCR;
class classADJ_SCR_CYLINDER;
class classADJ_SCR_MAN;
class classCHAIN;
class classCHARACTER;
class classHIT;
class classLOCKON;
class classMIMESEQ;
class classMODEL;
class classMODEL_BASE;
class classMOTION_BASE;
class classMOTION_DIFF;
class classMOTION_EVENT;
class classMOTION_QUATERNION;
class classMOTION_SPLINE;
class classOBJ_MODEL;
class classPHYSICS;
class classTEX_HANDLE;
class classWEAPON;
class classWORK_CORE;

// class classWORK_CORE, DWARF record 0x78f18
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
// class QWORD, DWARF record 0x7477a
class QWORD {
public:
    unsigned long I64[2];
};
// class classMODEL_BASE, DWARF record 0x93fbd
class classMODEL_BASE {
public:
    unsigned int mAttribute;
    unsigned int mAttribute_old;
    unsigned char _pad3_8[8];
    float mDir_mat[3][4];
    float mPos[4];
    float mOld[4];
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
// class classMODEL, DWARF record 0x843a7
class classMODEL : public classMODEL_BASE {
public:

};
// class classADJ_OBJ, DWARF record 0x8289e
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
// class classOBJ_MODEL, DWARF record 0x76b78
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
// class classADJ_SCR, DWARF record 0x74aca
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
// class classADJ_SCR_CYLINDER, DWARF record 0x74f48
class classADJ_SCR_CYLINDER : public classADJ_SCR {
public:
    unsigned char _pad16_8[8];
    float mModel_pos0[4];
    float mModel_pos1[4];
    float mModel_pos_old0[4];
    float mModel_pos_old1[4];
    float mLen;
    ADJ_SCR_PRIM *mpCurrent_prim;
    unsigned char _pad17_8[8];
};
// class classHIT, DWARF record 0x91fa5
class classHIT {
public:
    int mWork_num;
    HIT_WORK *mpWork_adr;
    classOBJ_MODEL *mpParent;
};
// class classLOCKON, DWARF record 0x9383e
class classLOCKON {
public:
    signed char mWork_num;
    unsigned char _pad18_3[3];
    LOCKON_WORK *mpWork_adr;
    classOBJ_MODEL *mpParent;
};
// class ITEM_CARRY_INFO, DWARF record 0x93706
class ITEM_CARRY_INFO {
public:
    signed char be_flag;
    signed char info_id;
    unsigned short item_id;
    signed char base_probability;
    signed char add_probability;
    signed char reserved[2];
};
// class classCHARACTER, DWARF record 0x8fbcf
class classCHARACTER : public classOBJ_MODEL {
public:
    short mLife_max;
    short mLife;
    short mVital_max;
    short mVital_dec;
    short mVital;
    unsigned char _pad14_2[2];
    classOBJ_MODEL *mpParent;
    float mInit_pos[4];
    short mInit_dir[3];
    short mSecall_check;
    unsigned char _pad15_8[8];
    classADJ_SCR_CYLINDER mAdj_scr;
    classHIT mHit;
    classLOCKON mLockon;
    unsigned long mAttribute;
    unsigned char mChar_group;
    unsigned char mHit_enable_char_group;
    unsigned char mTarget_char_group;
    unsigned char mWep_guard_enable_flag;
    unsigned char _pad19_4[4];
    unsigned long mDamage_attr;
    unsigned long mDamage_ex_attr;
    unsigned short mDamage_dir;
    unsigned short mOil_result;
    unsigned short mHoney_result;
    unsigned char mCut_result;
    unsigned char mHit_stop_result;
    short mStun_result;
    unsigned char _pad20_2[2];
    void *mpDamage_work;
    void *mpDamage_parent;
    classOBJ_MODEL *mpPl_damage_work;
    classOBJ_MODEL *mpPl_throw_damage_work;
    classOBJ_MODEL *mpHold;
    short mHold_count;
    short mHold_count_max;
    signed char mHold_damage_flag;
    signed char mHold_damage_type;
    signed char mHold_disable_flag;
    unsigned char _pad21_1[1];
    int mHold_scr_adj_flag;
    unsigned char _pad22_12[12];
    float mHold_offset[4];
    float mHold_pos_old[4];
    int mObj_adj_flag;
    int mScr_adj_flag;
    signed char mJump_flag;
    signed char mGuard_flag;
    signed char mCarry_flag;
    signed char mTorch_flag;
    signed char mArrow_flag;
    signed char mMuteki_flag;
    unsigned char mCloth_flag;
    unsigned char mHelmet_flag;
    signed char mAppeal_flag;
    signed char mCall_flag;
    signed char mCloth_se_flag;
    signed char mMap_color;
    classOBJ_MODEL *mpCall_target;
    short mBurn_flag;
    short mOil_flag;
    short mHoney_flag;
    short mFollow_flag;
    unsigned char mWep_motion_id_use;
    unsigned char mWep_motion_id_use_old;
    unsigned char mWep_motion_id_base;
    unsigned char mWep_motion_id_wep_rh;
    unsigned char mWep_motion_id_wep_lh;
    unsigned char mWep_motion_id_wep_rb;
    unsigned char mWep_motion_id_wep_lb;
    unsigned char _pad23_1[1];
    WEP_MOTION_ID_TBL *mpWep_motion_id;
    float mWaist_pos_y;
    float mWaist_pos_y_old;
    signed char mHead_dir_ctrl_flag;
    signed char mWaist_dir_ctrl_flag;
    short mHead_dir_x;
    short mHead_dir_y;
    short mWaist_dir_x;
    short mGuard_dir_x;
    short mGuard_dir_y;
    float mGuard_spd;
    float mSpd_y_throw;
    float mSpd_z_throw;
    short mDir_x_throw;
    short mDir_y_old;
    float mBlend_rate;
    classOBJ_MODEL *mpTarget;
    classOBJ_MODEL *mpThrow;
    classWEAPON *(mpWeapon[13]);
    classWEAPON *mpWeapon_exchange;
    classWEAPON *mpWeapon_exchange2;
    unsigned int mAux_control_type;
    signed char mAux_control_mode;
    unsigned char mAux_control_rno1_backup;
    unsigned char mAux_control_rno2_backup;
    unsigned char mAux_control_rno3_backup;
    unsigned int mAux_control_frame_add;
    unsigned char _pad24_4[4];
    unsigned long mAux_control_condition_backup;
    unsigned long mAux_control_condition_old_backup;
    float mAux_control_spd_y_backup;
    float mAux_control_spd_z_backup;
    unsigned int (*mAux_control_func)(classCHARACTER *);
    classOBJ_MODEL *mpAux_control;
    ACT_ATR_PARAM *mAct_atr_param;
    unsigned char _pad25_4[4];
    float mFloor_normal[4];
    unsigned char mCheck_model_no;
    unsigned char mCheck_kind_no;
    unsigned short mCheck_item_id;
    classCHARACTER *mpCheck_char;
    unsigned short mCheck_need_item[4];
    ITEM_CARRY_INFO mItem_info[4];
    signed char mItem_info_num;
    signed char mCurrent_item_info;
    signed char mItem_check_cnt;
    signed char mItem_get_probability;
    signed char mItem_checked_flag;
    signed char mArrow_type;
    signed char mArrow_num;
    unsigned char mCamera_fps_flag;
    unsigned char mCamera_fps_mode;
    signed char mHit_stop_disable_flag;
    short mHit_stop_frame_add;
    short mHit_stop_timer;
    short mHit_stop_cnt;
    short mHit_slow_timer;
    short mHit_slow_cnt;
    short mStun_point_max;
    short mStun_point;
    short mStun_point_dec;
    short mQuick_shot_timer;
    unsigned char mQuick_shot_cnt;
    unsigned char mQuick_shot_flag;
    unsigned char _pad26_2[2];
    void *mpBody_effect_tbl;
    short mRolling_dir;
    signed char mAux_trans_flag;
    unsigned char mUpdate_matrix_flag;
    unsigned char _pad27_8[8];
    float mAux_trans_vector[4];
    float mCom_vector[4];
    signed char mCom_attack_id;
    signed char mCom_attack_type;
    short mCom_attack_timer;
    signed char mCom_attack_rno0;
    signed char mCom_attack_rno1;
    signed char mCom_attack_rno2;
    signed char mCom_attack_rno3;
    int *mpCom_attack_prog_adr;
    unsigned int mCom_attack_ctrl_on_c;
    unsigned int mCom_attack_ctrl_trg_c;
    WEP_ATTACK_PARAM_INIT_TBL *mpCom_attack_param;
    classHIT *mpCom_attack_hit;
    signed char mCom_attack_mode;
    unsigned char mCom_attack_work_no;
    unsigned short mCom_attack_destroy;
    unsigned char mCom_attack_stop_timer;
    unsigned char mCom_attack_slow_timer;
    unsigned short mCom_attack_vib_level;
    unsigned int mCom_attack_se_pl;
    unsigned int mCom_attack_se_em;
    signed char mCom_attack_combo_count;
    signed char mCom_attack_combo_count_old;
    signed char mCom_attack_combo_timer;
    signed char mCom_attack_em_ctrl_no;
    signed char mCom_attack_id_old;
    signed char mCom_attack_tame_flag;
    signed char mCom_attack_tame_disable;
    unsigned char _pad28_1[1];
    short mCom_attack_tame_timer;
    short mCom_attack_tame_count0;
    short mCom_attack_tame_count1;
    short mCom_attack_tame_count2;
    float mCom_attack_tame_adj_y;
    unsigned char mButtobi_atck_hit_flag;
    unsigned char mButtobi_hit_set_flag;
    short mDamage_point_ratio;
    signed char mCom_damage_id;
    signed char mCom_damage_type;
    short mCom_damage_timer;
    signed char mCom_damage_rno0;
    signed char mCom_damage_rno1;
    signed char mCom_damage_rno2;
    signed char mCom_damage_rno3;
    signed char mCom_damage_signal;
    signed char mCom_damage_stun;
    signed char mCom_damage_em_ctrl_no;
    signed char mCom_damage_combo_count;
    signed char mCom_damage_kind;
    signed char mCom_damage_buttobi_timer;
    signed char mCom_damage_sitatuki_flag;
    signed char mCom_damage_last_hold_type;
    float mCom_damage_spd_y;
    int *mpCom_damage_prog_adr;
    signed char mNo_fall_damage_flag;
    signed char mAdj_scr_old_set_req;
    signed char char_resreved1[2];
    float mAdj_scr_old_set_pos[4];
};
// class PL_MOVE_INPUT, DWARF record 0x8e7e5
class PL_MOVE_INPUT {
public:
    float Pos[4];
    float Spd;
    float Spd_old;
    float Rad;
    short Dir_y;
    short Dir_y_old;
};
// class PAD_DATA, DWARF record 0x7f930
class PAD_DATA {
public:
    unsigned int On;
    unsigned int Old;
    unsigned int Trg;
    unsigned int Chg;
    unsigned int Rep;
    unsigned char Rx;
    unsigned char Ry;
    unsigned char Lx;
    unsigned char Ly;
    unsigned char Lr;
    unsigned char Ll;
    unsigned char Lu;
    unsigned char Ld;
    unsigned char Ru;
    unsigned char Rr;
    unsigned char Rd;
    unsigned char Rl;
    unsigned char L1;
    unsigned char R1;
    unsigned char L2;
    unsigned char R2;
};
// class PAD_CUSTOM, DWARF record 0x8dd4f
class PAD_CUSTOM {
public:
    unsigned int On;
    unsigned int Old;
    unsigned int Trg;
    unsigned int Rep;
    unsigned int Chg;
};
// class SCREFC_HDR, DWARF record 0x9b13d
class SCREFC_HDR {
public:
    unsigned char id;
    unsigned char displv;
    unsigned char pri;
    unsigned char active;
    unsigned short attr;
    unsigned short data_size;
    unsigned int hashcode;
    SCREFC_MODULE *pModule;
};
// class SCREFC_WORK, DWARF record 0x93be8
class SCREFC_WORK : public SCREFC_HDR {
public:
    unsigned char work[496];
};
// class classPLAYER, DWARF record 0x7afc1
class classPLAYER : public classCHARACTER {
public:
    unsigned char mRno0_rsv;
    unsigned char mRno1_rsv;
    unsigned char mRno2_rsv;
    unsigned char mRno3_rsv;
    unsigned char _pad29_12[12];
    PL_MOVE_INPUT mInput_move;
    short mInput_move_dir;
    unsigned char mPad_no;
    unsigned char mWeapon_use_flag;
    unsigned char mAttack_rno0;
    unsigned char mAttack_rno1;
    unsigned char mAttack_reserve_flag;
    unsigned char mAttack_reserve_timer;
    unsigned char mAttack_change_timer;
    unsigned char mAttack_combo_count;
    unsigned char _pad30_2[2];
    unsigned int mAttack_ctrl_flag;
    short mCrouch_scr_check_flag;
    short mItem_id;
    classOBJ_MODEL *mpCritical;
    classOBJ_MODEL *mpLockon;
    classOBJ_MODEL *mpLockon_auto;
    classOBJ_MODEL *mpLockon_manual;
    unsigned char _pad31_12[12];
    float mLockon_pos[4];
    float mLockon_pos_auto[4];
    float mLockon_pos_manual[4];
    signed char mLockon_work_no;
    signed char mLockon_work_no_auto;
    signed char mLockon_work_no_manual;
    unsigned char mLockon_flag;
    unsigned short mLockon_timer;
    short mLockon_ang;
    float mLockon_dist;
    classOBJ_MODEL *mpThrow_old;
    short mThrow_status;
    short mThrow_count;
    unsigned char _pad32_12[12];
    float mThrow_pos[4];
    float mThrow_pos_now[4];
    float mThrow_pos_old[4];
    short mThrow_camera_dir_x;
    short mThrow_camera_dir_y;
    int mThrow_cursor_count;
    classOBJ_MODEL *mpStep_target;
    float mStep_dist;
    float mHide_pos[4];
    float mHide_pos_rsv[4];
    float mHide_norm[4];
    int mHide_dir_y;
    short mStep_trg_flag;
    short mStep_trg_dir;
    classWEAPON *mpWeapon_reserve;
    void *mpQuit_prog_adr;
    unsigned char *mpModel_buf;
    unsigned char *mpMotion_buf;
    PAD_DATA mPad_data;
    PAD_CUSTOM mPad_custom;
    SCREFC_FOCUS *mpFocus_wk;
    SCREFC_WORK mScrefc_wk[4];
    SCREFC_WORK *(mScrefc_wk_ptr[4]);
    unsigned int mScrefc_wk_num;
    unsigned char _pad33_8[8];
    void core_move(void);
};


class classPAD;
class classLOCKON_MAN;
class classWORK_MAN;
class BODY_BURN_TBL;

class classWEAPON {
public:
    unsigned char _pad_0[1256];
    unsigned long mWep_equip_flag;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual void v1(int no);
    virtual void v2();
    virtual void v3();
    virtual void v4(float *pos);
    virtual void v5();
    unsigned char _pad_4[48];
    unsigned int m34;               // +0x34
    unsigned char _pad_38[440];
    float m1f0;                     // +0x1f0
};

class PL_RES_INFO {
public:
    unsigned char _pad_0[11];
    unsigned char mWaist_jnt;
};

extern PL_RES_INFO **DAT_00432c40[];
extern classPAD DAT_004bc400;
extern classWORK_MAN DAT_004e69e0;
extern classLOCKON_MAN DAT_004e7080;
extern unsigned int DAT_004ea168;
extern volatile unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern short DAT_004c8b60;
extern unsigned char DAT_004be318;
extern unsigned int DAT_004e483c;
extern unsigned int DAT_005233a4;
extern unsigned char DAT_00551411;
extern float *DAT_00507e20;

extern "C" void prepare(classHIT *);
extern "C" void FUN_00158510(classADJ_SCR_CYLINDER *);
extern "C" void FUN_00171ce0(classADJ_OBJ *);
extern "C" void muteki_ctrl(classPLAYER *);
extern "C" void stun_ctrl(classPLAYER *);
extern "C" void appeal_ctrl(classPLAYER *);
extern "C" void pad_data_copy(classPAD *, PAD_DATA *, PAD_CUSTOM *, int);
extern "C" void pad_data_clear(classPAD *, PAD_DATA *, PAD_CUSTOM *);
extern "C" void Pl_analog_data_get(classPLAYER *, int, float, float *);
extern "C" void com_attack_combo_check(classPLAYER *);
extern "C" void Pl_attack_result_check(classPLAYER *);
extern "C" void Pl_damage_result_check(classPLAYER *);
extern "C" void follow_ctrl(classPLAYER *);
extern "C" unsigned int Set_body_oil(classPLAYER *, BODY_BURN_TBL *);
extern "C" classOBJ_MODEL *malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" float Fpu_distance(float *, float *);
extern "C" void Se_kill(unsigned int, classPLAYER *);
extern "C" void se_call(unsigned int, classPLAYER *, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int Set_body_blood(classPLAYER *, BODY_BURN_TBL *);
extern "C" short Pl_crouch_ck_common(classPLAYER *);
extern "C" void Pl00_main(classPLAYER *);
extern "C" void Pl03_main(classPLAYER *);
extern "C" void Pl10_main(classPLAYER *);
extern "C" void hit_stop_move(classPLAYER *);
extern "C" classOBJ_MODEL *lockon_check_manual(classLOCKON_MAN *, classPLAYER *, classOBJ_MODEL *);
extern "C" void fps_ctrl(classPLAYER *);
extern "C" classOBJ_MODEL *lockon_check_auto(classLOCKON_MAN *, classPLAYER *);
extern "C" void com_lockon_param_set(classPLAYER *, classOBJ_MODEL *, float *);
extern "C" void Lock_on_cursor_disp(classOBJ_MODEL *);
extern "C" void throw_cursor_disp_move(classPLAYER *);
extern "C" void aux_trans_check(classPLAYER *);
extern "C" void vertical_size_set(classADJ_SCR_CYLINDER *, float, float, int);
extern "C" void rad_set(classADJ_SCR_CYLINDER *, float, int);
extern "C" void be_flag_set(classADJ_SCR_CYLINDER *, int, int);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);
extern "C" void offset_set(classADJ_SCR_CYLINDER *, float, float, float, int);
extern "C" void ctrl_flag_set(classADJ_SCR_CYLINDER *, int, int);
extern "C" void sceVu0ScaleVector(float *, float *, float);
extern "C" void old_offset_add(classADJ_SCR_CYLINDER *, float *, int);
extern "C" void size_ratio_set(classADJ_OBJ *, float, float, float, int);
extern "C" void com_adj_offset_set(classPLAYER *);
extern "C" int Obj_adjust(classADJ_OBJ *, unsigned int);
extern "C" void adj_scr_sub(classPLAYER *);
extern "C" void slope_adjust(classMOTION_SPLINE *, unsigned int, float, float *, float *);
extern "C" void blend(classMOTION_SPLINE *);
extern "C" void ik_world_calc(classMOTION_SPLINE *);
extern "C" void ik_blend(classMOTION_SPLINE *);
extern "C" void ik_local_calc(classMOTION_SPLINE *, float *);
extern "C" void fall_down(classMOTION_SPLINE *, float *);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_wep_blur_ctrl(classPLAYER *);
extern "C" void snd_seq_call(classPLAYER *);
extern "C" float sqrtf(float);

struct VEC16 {
    unsigned __int128 q;
};

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define BODY_TBL(p) (*(BODY_BURN_TBL **)(p)->mpBody_effect_tbl)

void classPLAYER::core_move(void)
{
    classCHARACTER *pHold_char;
    classWEAPON *pWep_rh;
    classWEAPON *pWep_lh;
    sceVu0FVECTOR ofs;
    float dist;
    unsigned int slope_calc_flag;
    sceVu0FVECTOR pos;

    pHold_char = (classCHARACTER *)mpHold;
    pWep_rh = mpWeapon[0];
    pWep_lh = mpWeapon[1];
    if (DAT_004ea170 & 0x80000000) {
        return;
    }
    DAT_004ea16c &= ~0x40000;
    DAT_004ea16c &= ~0x40;
    DAT_004ea16c &= ~2;
    mCondition_old = mCondition;
    mCondition = 0;
    mCondition2_old = mCondition2;
    mCondition2 = 0;
    sceVu0CopyVector(mModel.mOld, mModel.mPos);
    mWaist_pos_y_old = mWaist_pos_y;
    {
        int j = DAT_00432c40[mRes_group][mRes_id]->mWaist_jnt;
        mWaist_pos_y = mModel.mpWmat[j][3][1];
    }
    mDir_y_old = mModel.mDir_y;
    prepare(&mHit);
    FUN_00158510(&mAdj_scr);
    FUN_00171ce0(&mAdj_obj);
    mAdj_obj.mAttr &= ~0x20;
    mpMotion_spline->v0();
    muteki_ctrl(this);
    stun_ctrl(this);
    appeal_ctrl(this);
    if (!(DAT_004ea168 & 0x400)) {
        pad_data_copy(&DAT_004bc400, &mPad_data, &mPad_custom, mPad_no);
    } else {
        pad_data_clear(&DAT_004bc400, &mPad_data, &mPad_custom);
    }
    mInput_move.Spd_old = mInput_move.Spd;
    mInput_move.Dir_y_old = mInput_move.Dir_y;
    Pl_analog_data_get(this, 0, 10.0f, mModel.mPos);
    if (mAttack_ctrl_flag & 0xc) {
        if (--mAttack_reserve_timer == 0) {
            mAttack_ctrl_flag &= ~0xc;
        }
    }
    com_attack_combo_check(this);
    if (pWep_rh && (pWep_rh->mWep_equip_flag & 0x40000000)) {
        mCarry_flag = 1;
    } else {
        mCarry_flag = 0;
    }
    if (pWep_lh && (pWep_lh->mWep_equip_flag & 0x800000000000)) {
        mTorch_flag = 1;
    } else {
        mTorch_flag = 0;
    }
    if (pWep_lh && (pWep_lh->mWep_equip_flag & 0x200000000000)) {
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
    if (!mWeapon_use_flag) {
        if ((pWep_rh && !(pWep_rh->mWep_equip_flag & 0x200000000000000)) ||
            (pWep_lh && !(pWep_lh->mWep_equip_flag & 0x80000000000000))) {
            mWeapon_use_flag = 1;
        }
    }
    Pl_attack_result_check(this);
    Pl_damage_result_check(this);
    follow_ctrl(this);
    if (mOil_flag > 0) {
        if (!(mCondition2_old & 0x1400000000)) {
            mOil_flag--;
        }
        mCondition |= 0x40000000000;
        if (BODY_TBL(this) && !(mCondition_old & 0x40000000000)) {
            Set_body_oil(this, BODY_TBL(this));
        }
    }
    if (mBurn_flag > 0) {
        if (!(mCondition2_old & 0x1400000000)) {
            mBurn_flag--;
        }
        mCondition |= 0x20000000000;
        if (BODY_TBL(this) && !(mCondition_old & 0x20000000000)) {
            classOBJ_MODEL *pEfc = malloc(&DAT_004e69e0, 12, 8, 2, 0);
            if (pEfc) {
                *(classPLAYER **)((char *)pEfc + 896) = this;
            }
        }
        sceVu0CopyVector(pos, DAT_00507e20);
        pos[3] = 1.0f;
        dist = Fpu_distance(mModel.mPos, pos);
        if (dist > 1500.0f) {
            Se_kill(0x4c00600, this);
            mSecall_check &= ~0xff;
        } else {
            if (*(unsigned char *)&mSecall_check) {
                se_call(0x4c00600, this, pos, 4, 0, 0);
            } else {
                se_call(0x4c00600, this, pos, 0, 0, 0);
                mSecall_check |= 0x50;
            }
            mSecall_check--;
        }
    }
    if (mHoney_flag > 0) {
        if (!(mCondition2_old & 0x1400000000)) {
            mHoney_flag--;
        }
        mCondition |= 0x80000000000;
        if (BODY_TBL(this) && !(mCondition_old & 0x80000000000)) {
            Set_body_oil(this, BODY_TBL(this));
        }
    }
    if (mLife >= 0 && mLife < mLife_max * 3 / 10) {
        mCondition |= 0x100000000000;
        if (!(mCondition_old & 0x100000000000)) {
            Set_body_blood(this, BODY_TBL(this));
        }
    }
    mCrouch_scr_check_flag = Pl_crouch_ck_common(this);
    mCom_attack_ctrl_on_c = mPad_custom.On;
    mCom_attack_ctrl_trg_c = mPad_custom.Trg;
    switch (mId) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        Pl00_main(this);
        break;
    case 3:
    case 10:
        Pl03_main(this);
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        Pl10_main(this);
        break;
    case 32:
        Pl00_main(this);
        break;
    }
    hit_stop_move(this);
    mpMotion_spline->v1(0);
    if (!(mpMotion_spline->m34 & 0x40000000)) {
        mpMotion_spline->v4(mModel.mPos);
    }
    if (mPad_custom.Trg & 0x10000) {
        mpLockon = 0;
    }
    mpLockon_manual = lockon_check_manual(&DAT_004e7080, this, mpLockon);
    mCamera_fps_flag = 0;
    if (mCamera_fps_flag) {
        if (mCondition & 0x4300) {
            mCamera_fps_mode = 0;
        } else if (mPad_custom.Trg & 0x100000) {
            mCamera_fps_mode ^= 1;
        }
        if (mCamera_fps_mode) {
            fps_ctrl(this);
        } else {
            mThrow_camera_dir_x = DAT_004c8b60;
        }
    }
    if (DAT_00551411 & 2) {
        mpLockon_auto = lockon_check_auto(&DAT_004e7080, this);
        if (mCondition & 0x200000000) {
            mpLockon = mpTarget;
        } else if ((mCondition & 0x1000000000) && (!(mCondition & 0x4000000) || mpLockon != mpLockon_manual)) {
            mpLockon = 0;
        } else if (mCondition & 0x80000000) {
            if (!(mCondition & 0x8000000)) {
                if (mCondition & 0x4000000) {
                    mpLockon = mpLockon_manual;
                } else {
                    mpLockon = mpLockon_auto;
                }
            }
        } else if (mCondition & 0x40000000) {
            if (!mpLockon && (mCondition & 0x4000000)) {
                mpLockon = mpLockon_manual;
            }
        } else if (mCondition & 0x4000000) {
            mpLockon = mpLockon_manual;
        } else if ((mCondition & 0x20000000) && (mCondition2 & 1)) {
            mpLockon = mpLockon_manual;
        } else if ((mCondition & 0x8000000) && !DAT_005233a4) {
            mpLockon = mpLockon_manual;
        } else {
            mpLockon = 0;
        }
    } else {
        mpLockon_auto = 0;
        if (mCondition & 0x4000000) {
            mpLockon = mpLockon_manual;
        } else if ((mCondition & 0x40000000) && !(mCondition & 0x8000000)) {
            if (!(mCondition & 0x4000000) || mpLockon != mpLockon_manual) {
                mpLockon = 0;
            }
        } else if ((mCondition & 0x20000000) && (mCondition2 & 1)) {
            mpLockon = mpLockon_manual;
        } else {
            mpLockon = 0;
        }
    }
    if (mCondition & 0x400000000) {
        mpMotion_spline->m1f0 = mCom_attack_tame_adj_y;
        mWaist_dir_ctrl_flag = 0;
    } else {
        mpMotion_spline->m1f0 = 0.0f;
        mWaist_dir_ctrl_flag = 1;
    }
    if (((mCondition & 0x4000000) && !(mCondition & 0x4000000) && !mpLockon) || !(mCondition & 0x200004c000000)) {
        mDir_x_throw = 0;
    }
    if (mpLockon == mpLockon_manual) {
        sceVu0CopyVector(mLockon_pos, mLockon_pos_manual);
        mLockon_work_no = mLockon_work_no_manual;
    } else if (mpLockon == mpLockon_auto) {
        sceVu0CopyVector(mLockon_pos, mLockon_pos_auto);
        mLockon_work_no = mLockon_work_no_auto;
    }
    com_lockon_param_set(this, mpLockon, mLockon_pos);
    if (DAT_004be318 != 5 && (mCondition & 0x4000000) && !(mCondition & 0x20000000000000)) {
        Lock_on_cursor_disp(mpLockon);
    }
    if (!(mCondition & 0x8000000)) {
        mpThrow = 0;
        mThrow_cursor_count = 0;
    } else {
        if (mpThrow && (mpThrow->mBe_flag & 8)) {
            mpThrow = 0;
        }
        throw_cursor_disp_move(this);
    }
    if (!(mCondition & 0x800000000000000)) {
        DAT_005233a4 |= 0x800;
    }
    aux_trans_check(this);
    if (mCondition & 0x80) {
        vertical_size_set(&mAdj_scr, mHeight / 2.0f, 0.0f, 0);
        vertical_size_set(&mAdj_scr, mHeight / 2.0f, 0.0f, 2);
        vertical_size_set(&mAdj_scr, mHeight / 2.0f, 0.0f, 3);
    } else {
        vertical_size_set(&mAdj_scr, mHeight, 0.0f, 0);
        vertical_size_set(&mAdj_scr, mHeight, 0.0f, 2);
        vertical_size_set(&mAdj_scr, mHeight, 0.0f, 3);
    }
    if (mCondition & 0x20000) {
        rad_set(&mAdj_scr, 30.0f, 0);
        be_flag_set(&mAdj_scr, 1, 0);
        be_flag_set(&mAdj_scr, 2, 0);
        be_flag_set(&mAdj_scr, 3, 0);
    } else if (mCondition & 0x800) {
        rad_set(&mAdj_scr, 15.0f, 0);
        be_flag_set(&mAdj_scr, 1, 0);
        be_flag_set(&mAdj_scr, 2, 0);
        be_flag_set(&mAdj_scr, 3, 0);
    } else if (mCondition & 0xc300) {
        rad_set(&mAdj_scr, 15.0f, 0);
        be_flag_set(&mAdj_scr, 1, 0);
        be_flag_set(&mAdj_scr, 2, 1);
        be_flag_set(&mAdj_scr, 3, 1);
    } else if (mCondition & 0x180000) {
        rad_set(&mAdj_scr, 45.0f, 0);
        rad_set(&mAdj_scr, 40.0f, 1);
        dist = sqrtf((mModel.mPos[0] - pHold_char->mModel.mPos[0]) * (mModel.mPos[0] - pHold_char->mModel.mPos[0]) +
                     (mModel.mPos[2] - pHold_char->mModel.mPos[2]) * (mModel.mPos[2] - pHold_char->mModel.mPos[2])) *
               Vu0IntToFloat(mHold_count) / Vu0IntToFloat(mHold_count_max);
        if (ABS(Dir_diff_get(mModel.mDir_y, Dir_get(mModel.mPos[0], mModel.mPos[2], pHold_char->mModel.mPos[0], pHold_char->mModel.mPos[2]))) > 1024) {
            dist = -dist;
        }
        offset_set(&mAdj_scr, 0.0f, 0.0f, dist, 1);
        ctrl_flag_set(&mAdj_scr, 1, 1);
        be_flag_set(&mAdj_scr, 1, 1);
        be_flag_set(&mAdj_scr, 2, 0);
        be_flag_set(&mAdj_scr, 3, 0);
        sceVu0SubVector(ofs, mModel.mPos, pHold_char->mModel.mPos);
        sceVu0ScaleVector(ofs, ofs, Vu0IntToFloat(mHold_count) / Vu0IntToFloat(mHold_count_max));
        old_offset_add(&mAdj_scr, ofs, 1);
    } else if (mCondition & 0x1000200000) {
        rad_set(&mAdj_scr, 45.0f, 0);
        switch (pHold_char->mAttribute & 7) {
        case 0:
        case 1:
        case 3:
            rad_set(&mAdj_scr, 50.0f, 1);
            break;
        case 2:
            rad_set(&mAdj_scr, 80.0f, 1);
            break;
        }
        dist = sqrtf((mModel.mPos[0] - pHold_char->mModel.mPos[0]) * (mModel.mPos[0] - pHold_char->mModel.mPos[0]) +
                     (mModel.mPos[2] - pHold_char->mModel.mPos[2]) * (mModel.mPos[2] - pHold_char->mModel.mPos[2])) *
               Vu0IntToFloat(pHold_char->mHold_count) / Vu0IntToFloat(pHold_char->mHold_count_max);
        if (ABS(Dir_diff_get(mModel.mDir_y, Dir_get(mModel.mPos[0], mModel.mPos[2], pHold_char->mModel.mPos[0], pHold_char->mModel.mPos[2]))) > 1024) {
            dist = -dist;
        }
        offset_set(&mAdj_scr, 0.0f, 0.0f, dist, 1);
        ctrl_flag_set(&mAdj_scr, 1, 1);
        be_flag_set(&mAdj_scr, 1, 1);
        be_flag_set(&mAdj_scr, 2, 0);
        be_flag_set(&mAdj_scr, 3, 0);
        sceVu0SubVector(ofs, mModel.mPos, pHold_char->mModel.mPos);
        sceVu0ScaleVector(ofs, ofs, Vu0IntToFloat(pHold_char->mHold_count) / Vu0IntToFloat(pHold_char->mHold_count_max));
        old_offset_add(&mAdj_scr, ofs, 1);
    } else {
        rad_set(&mAdj_scr, 45.0f, 0);
        be_flag_set(&mAdj_scr, 1, 0);
        be_flag_set(&mAdj_scr, 2, 0);
        be_flag_set(&mAdj_scr, 3, 0);
    }
    if (mCondition2 & 8) {
        size_ratio_set(&mAdj_obj, 1.0f, 0.2f, 1.0f, 0);
    } else {
        size_ratio_set(&mAdj_obj, 1.0f, 1.0f, 1.0f, 0);
    }
    if (mJump_flag < 2) {
        mAdj_obj.mAttr &= ~1;
    } else {
        mAdj_obj.mAttr |= 1;
    }
    if (mCondition & 0x400000) {
        mAdj_obj.mAttr |= 0x20;
    }
    if (mCondition & 0x400) {
        mAdj_obj.mAttr |= 0x20;
    }
    sceVu0CopyVector(mBefore_adj_pos, mModel.mPos);
    com_adj_offset_set(this);
    if (mJump_flag < 3) {
        Obj_adjust(&mAdj_obj, 0);
    }
    adj_scr_sub(this);
    slope_adjust(mpMotion_spline, 1, mModel.mPos[1], mModel.mPos, mModel.mOld);
    blend(mpMotion_spline);
    ik_world_calc(mpMotion_spline);
    ik_blend(mpMotion_spline);
    ik_local_calc(mpMotion_spline, mModel.mPos);
    mpMotion_spline->v5();
    fall_down(mpMotion_spline, mModel.mPos);
    if (DAT_004e483c & 1) {
        if (seq_get(mpMotion_spline, 0) & 0x1000) {
            mEfc_flag |= 1;
        } else {
            mEfc_flag &= ~1;
        }
        if (mCondition & 0x40) {
            mEfc_flag |= 2;
        } else {
            mEfc_flag &= ~2;
        }
    }
    if (!(mCondition & 1)) {
        mEfc_flag |= 4;
    } else {
        mEfc_flag &= ~4;
    }
    com_wep_blur_ctrl(this);
    if (!(DAT_004ea16c & 0x8000000)) {
        snd_seq_call(this);
    }
}

#endif
