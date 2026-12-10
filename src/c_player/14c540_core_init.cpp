// Recovered from c_player.cpp: core_init at 0x14c540, 2336 bytes.

// Recovered from c_player.cpp: core_init at 0x14c540, 2336 bytes.

// classPLAYER::core_init (0x14c540)

#ifndef RECOVERED_CORE_INIT_CPP
#define RECOVERED_CORE_INIT_CPP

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
    void core_init(void);
};

class classHEAP;
class classMOTION_BASE;
class BODY_BURN_TBL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual void v1(int no);
    virtual void v2(int a, int b);
    virtual void v3();
    virtual void v4(float *pos);
    virtual void v5();
    unsigned char _pad_4[0x1f3];
    unsigned char m1f7;             // +0x1f7
};

struct BODY_EFFECT_TBL {
    void *p0;
    BODY_BURN_TBL *pBurn;
};

extern unsigned int DAT_004e481c;
extern float DAT_00428ee0[4];
extern float DAT_00428ef0[4];
extern classADJ_SCR_MAN DAT_004c8a60;
extern classHEAP DAT_004bd6c0;
extern BODY_EFFECT_TBL *DAT_0046c480[];
extern unsigned char DAT_004be2fc;
extern unsigned short DAT_004be338;
extern short DAT_004be55a;
extern short DAT_004be348[];
extern short DAT_004be34a[];
extern short DAT_004be34c[];
extern short DAT_004be34e[];
extern signed char DAT_004be350[];
extern signed char DAT_004be351[];
extern signed char DAT_004be352[];
extern signed char DAT_004be353[];
extern short DAT_004be3b4[];
extern short DAT_004be3b6[];
extern unsigned short DAT_004be3ba[];

extern "C" void Pl00_init(classPLAYER *);
extern "C" void Pl03_init(classPLAYER *);
extern "C" void Pl10_init(classPLAYER *);
extern "C" ADJ_OBJ_WORK *init__12classADJ_OBJFP14classWORK_COREiUi(classADJ_OBJ *, classWORK_CORE *, int, unsigned int);
extern "C" ADJ_OBJ_WORK *work_set__12classADJ_OBJFPA4_fPA4_A4_fPA4_f(classADJ_OBJ *, float *, void *, void *);
extern "C" void init__21classADJ_SCR_CYLINDERFP16classADJ_SCR_MANPA4_fPA4_fiPv(classADJ_SCR_CYLINDER *, classADJ_SCR_MAN *, float *, float *, int, void *);
extern "C" void floor_check_ratio_set(classADJ_SCR_CYLINDER *, float);
extern "C" ADJ_SCR_FORM_WORK *work_entry(classADJ_SCR_CYLINDER *, float, float, float, float, float, float, int);
extern "C" void prepare__12classADJ_SCRFv(classADJ_SCR_CYLINDER *);
extern "C" void offset_set(classADJ_SCR_CYLINDER *, float, float, float, int);
extern "C" void ctrl_flag_set(classADJ_SCR_CYLINDER *, int, int);
extern "C" void init__8classHITFP14classOBJ_MODELi(classHIT *, classOBJ_MODEL *, int);
extern "C" HIT_WORK *hit_work_set__8classHITFiiiPA4_fPA4_fffif(classHIT *, int, int, classOBJ_MODEL *, float *, float *, float, float, int, float);
extern "C" HIT_WORK *hit_work_set__8classHITFiiiPA4_A4_fPA4_fPA4_fffif(classHIT *, int, int, classOBJ_MODEL *, float (*)[4], float *, float *, float, float, int, float);
extern "C" unsigned char *get_hit_work_adr(classHIT *, int);
extern "C" void init__11classLOCKONFP14classOBJ_MODELi(classLOCKON *, classOBJ_MODEL *, int);
extern "C" LOCKON_WORK *lockon_work_set(classLOCKON *, int, unsigned char, unsigned char, float (*)[4], float *, float);
extern "C" unsigned int Motion_need_work_size(unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" unsigned char *malloc__9classHEAPFUii(classHEAP *, unsigned int, int);
extern "C" void player_weapon_init(classPLAYER *);
extern "C" void Hp_bar_init(unsigned char);
extern "C" void com_wep_motion_adrs_set(classPLAYER *);
extern "C" unsigned int Motion_class_set(unsigned char *, void *, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" void setup(classMOTION_SPLINE *, classMODEL *, unsigned int);
extern "C" void work_init(classMOTION_SPLINE *, signed char, signed char, signed char, signed char);
extern "C" void lower_upper_init(classMOTION_SPLINE *, unsigned long, unsigned long);
extern "C" void com_wep_motion_set(classPLAYER *);
extern "C" int com_wep_ex_motion_calc(classPLAYER *, int);
extern "C" void com_wep_ex_motion_set(classPLAYER *, int, int);
extern "C" void blend(classMOTION_SPLINE *);
extern "C" void ik_world_calc(classMOTION_SPLINE *);
extern "C" void ik_blend(classMOTION_SPLINE *);
extern "C" void ik_local_calc(classMOTION_SPLINE *, float *);
extern "C" unsigned int Set_water_splash(classOBJ_MODEL *, BODY_BURN_TBL *, unsigned char, unsigned int);

static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

void classPLAYER::core_init(void)
{
    int count0;
    unsigned int mot_size;

    DAT_004e481c ^= 3;
    mBe_flag |= 7;
    switch (mId) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        Pl00_init(this);
        break;
    case 3:
    case 10:
        Pl03_init(this);
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        Pl10_init(this);
        break;
    case 32:
        Pl00_init(this);
        break;
    }
    DAT_00428ee0[1] = mHeight - 30.0f;
    init__12classADJ_OBJFP14classWORK_COREiUi(&mAdj_obj, this, 1, 0x1040);
    work_set__12classADJ_OBJFPA4_fPA4_A4_fPA4_f(&mAdj_obj, DAT_00428ee0, 0, 0);
    if (mObj_adj_flag < 0) {
        mObj_adj_flag = 0;
        mAdj_obj.mAttr |= 1;
    }
    init__21classADJ_SCR_CYLINDERFP16classADJ_SCR_MANPA4_fPA4_fiPv(&mAdj_scr, &DAT_004c8a60, mModel.mPos, mModel.mOld, 4, this);
    floor_check_ratio_set(&mAdj_scr, 1.0f);
    work_entry(&mAdj_scr, 45.0f, mHeight, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    work_entry(&mAdj_scr, 50.0f, mHeight, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    work_entry(&mAdj_scr, 15.0f, mHeight, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    work_entry(&mAdj_scr, 15.0f, mHeight, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    prepare__12classADJ_SCRFv(&mAdj_scr);
    offset_set(&mAdj_scr, 0.0f, 0.0f, 0.0f, 1);
    offset_set(&mAdj_scr, 29.0f, 0.0f, 0.0f, 2);
    offset_set(&mAdj_scr, -29.0f, 0.0f, 0.0f, 3);
    ctrl_flag_set(&mAdj_scr, 1, 1);
    ctrl_flag_set(&mAdj_scr, 2, 1);
    ctrl_flag_set(&mAdj_scr, 3, 1);
    init__8classHITFP14classOBJ_MODELi(&mHit, this, 7);
    hit_work_set__8classHITFiiiPA4_fPA4_fffif(&mHit, 0, 0, this, mModel.mPos, mModel.mpWmat[9][3], 30.0f, 30.0f, 4, 1.0f);
    hit_work_set__8classHITFiiiPA4_A4_fPA4_fPA4_fffif(&mHit, 1, 7, this, mModel.mpWmat[19], 0, 0, 20.0f, 20.0f, 1, 1.0f);
    hit_work_set__8classHITFiiiPA4_A4_fPA4_fPA4_fffif(&mHit, 2, 7, this, mModel.mpWmat[20], 0, 0, 20.0f, 20.0f, 1, 1.0f);
    hit_work_set__8classHITFiiiPA4_A4_fPA4_fPA4_fffif(&mHit, 3, 7, this, mModel.mpWmat[3], 0, 0, 30.0f, 30.0f, 1, 1.0f);
    hit_work_set__8classHITFiiiPA4_A4_fPA4_fPA4_fffif(&mHit, 4, 7, this, mModel.mpWmat[6], 0, 0, 30.0f, 30.0f, 1, 1.0f);
    hit_work_set__8classHITFiiiPA4_A4_fPA4_fPA4_fffif(&mHit, 5, 7, this, mModel.mDir_mat, DAT_00428ef0, DAT_00428ef0, 50.0f, 50.0f, 1, 1.0f);
    hit_work_set__8classHITFiiiPA4_fPA4_fffif(&mHit, 6, 2, this, mModel.mpWmat[8][3], mModel.mpWmat[8][3], 50.0f, 50.0f, 1, 1.0f);
    for (count0 = 1; count0 < mHit.mWork_num; count0++) {
        *get_hit_work_adr(&mHit, count0) = 0;
    }
    init__11classLOCKONFP14classOBJ_MODELi(&mLockon, this, 1);
    lockon_work_set(&mLockon, 0, 3, 0, 0, mModel.mPos, 0.0f);
    mot_size = Motion_need_work_size(1, 4, 2, 7);
    mpMotion_buf = malloc__9classHEAPFUii(&DAT_004bd6c0, mot_size, 16);
    player_weapon_init(this);
    mJump_flag = 0;
    mGuard_flag = 0;
    mCarry_flag = 0;
    mTorch_flag = 0;
    mMuteki_flag = 0;
    mArrow_flag = 0;
    mHead_dir_ctrl_flag = 1;
    mWaist_dir_ctrl_flag = 1;
    mpCritical = 0;
    mpThrow = 0;
    mpLockon = 0;
    mpLockon_manual = 0;
    mpLockon_auto = 0;
    mLockon_flag = 0;
    mAux_control_func = 0;
    mpAux_control = 0;
    mAttack_reserve_flag = 0;
    mAttack_reserve_timer = 0;
    mAttack_ctrl_flag = 0;
    if (!(DAT_004be2fc & 1)) {
        mLife_max = DAT_004be34a[mPad_no * 68];
        mLife = DAT_004be348[mPad_no * 68];
        mVital_max = DAT_004be34e[mPad_no * 68];
        mVital = DAT_004be34c[mPad_no * 68];
        mCarry_flag = DAT_004be350[mPad_no * 136];
        mTorch_flag = DAT_004be351[mPad_no * 136];
        mMuteki_flag = DAT_004be352[mPad_no * 136];
        mArrow_flag = DAT_004be353[mPad_no * 136];
        if (pl_item_lv() == 1) {
            DAT_004be3b4[mPad_no * 68] = DAT_004be55a;
            DAT_004be3b6[mPad_no * 68] = 0;
            DAT_004be3ba[mPad_no * 68] = 0xffff;
        }
    }
    DAT_004be2fc &= ~1;
    Hp_bar_init(0);
    com_wep_motion_adrs_set(this);
    Motion_class_set(mpMotion_buf, this, 1, 4, 2, 7, mWep_motion_id_base);
    setup(mpMotion_spline, &mModel, 0);
    work_init(mpMotion_spline, 0, 1, 2, 3);
    lower_upper_init(mpMotion_spline, 0xff, 0x7fff01);
    mpMotion_spline->m1f7 = 8;
    com_wep_motion_set(this);
    com_wep_ex_motion_set(this, com_wep_ex_motion_calc(this, 0), 0);
    mpMotion_spline->v0();
    mpMotion_spline->v2(0, 0x40);
    mpMotion_spline->v1(0);
    mpMotion_spline->v4(mModel.mPos);
    blend(mpMotion_spline);
    ik_world_calc(mpMotion_spline);
    ik_blend(mpMotion_spline);
    ik_local_calc(mpMotion_spline, mModel.mPos);
    mpMotion_spline->v5();
    mpBody_effect_tbl = &DAT_0046c480[mGroup][mId];
    Set_water_splash(this, ((BODY_EFFECT_TBL *)mpBody_effect_tbl)->pBurn, 2, DAT_004e481c);
    *(unsigned int *)&mRno0 = 0x1000001;
}

#endif
