// Recovered from em00.cpp: em00_damage_set at 0x19af70, 3676 bytes.

// Recovered from em00.cpp: em00_damage_set at 0x19af70, 3676 bytes.
//
// The em00 soldier taking hit dmg_id. Unless the hit is 128 it first handles
// a pending chop (head or arm: chop_body_set plus neck and section blood),
// and a lever-hold reaction while motion 186 plays. Chop types 6 and 7 set a
// fracture. On stage 113 the counter-guard trigger count is re-rolled. Each
// hit id then picks a Human_com_damage_set reaction (hit 13 handles the hold
// types 1 to 7, hit 22 the hip-fire count), and the common tail prepares the
// damage and resets the adjust offset.

#ifndef RECOVERED_EM00_DAMAGE_SET_CPP
#define RECOVERED_EM00_DAMAGE_SET_CPP

#include "include/vu0.h"

class ACT_ATR_PARAM;
class ADJ_OBJ_WORK;
class ADJ_SCR_FORM_WORK;
class ADJ_SCR_PRIM;
class EM_FOOT_EFC_WORK;
class EM_WEP_DURABILITY_TBL;
class HIT_WORK;
class ITEM_CARRY_INFO;
class LOCKON_WORK;
class MD_PARTS_WORK;
class MOD_HEAD;
class QWORD;
class WEP_ATTACK_PARAM_INIT_TBL;
class WEP_MOTION_ID_TBL;
class _JNT_WK;
class classADJ_OBJ;
class classADJ_SCR;
class classADJ_SCR_CYLINDER;
class classADJ_SCR_MAN;
class classAVOID_OBJ;
class classCHAIN;
class classCHARACTER;
class classEMNPC_CORE;
class classEM_CONTROLLER;
class classEM_SHARING;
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

// class classWORK_CORE, DWARF record 0x2b4f6d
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
// class QWORD, DWARF record 0x2b4a03
class QWORD {
public:
    unsigned long I64[2];
};
// class classMODEL_BASE, DWARF record 0x2b5c14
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
// class classMODEL, DWARF record 0x2bc978
class classMODEL : public classMODEL_BASE {
public:

};
// class classADJ_OBJ, DWARF record 0x2ca610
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
// class classOBJ_MODEL, DWARF record 0x2aedf3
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
// class classADJ_SCR, DWARF record 0x2c823a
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
// class classADJ_SCR_CYLINDER, DWARF record 0x2c845e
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
// class classHIT, DWARF record 0x2ba051
class classHIT {
public:
    int mWork_num;
    HIT_WORK *mpWork_adr;
    classOBJ_MODEL *mpParent;
};
// class classLOCKON, DWARF record 0x2cb7a6
class classLOCKON {
public:
    signed char mWork_num;
    unsigned char _pad18_3[3];
    LOCKON_WORK *mpWork_adr;
    classOBJ_MODEL *mpParent;
};
// class ITEM_CARRY_INFO, DWARF record 0x2c3e6a
class ITEM_CARRY_INFO {
public:
    signed char be_flag;
    signed char info_id;
    unsigned short item_id;
    signed char base_probability;
    signed char add_probability;
    signed char reserved[2];
};
// class classCHARACTER, DWARF record 0x2b7677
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
// class classAVOID_OBJ, DWARF record 0x2c035a
class classAVOID_OBJ {
public:
    classOBJ_MODEL *mpParent;
    signed char mEnable_flag;
    signed char mForm_type;
    signed char mAvoid_group;
    signed char reserved0[9];
    float mMat[4][4];
    float mSize[4];
    int mAvoid_propose;
    short mPropose_time;
    signed char reserved1[10];
    float mAvoid_vec[4];
};
// class classEM_SHARING, DWARF record 0x2c29c1
class classEM_SHARING {
public:
    signed char mRoute_task_flag;
    signed char mRoute_task_flag_old;
    signed char mRoute_task_result;
    signed char mRoute_search_result;
    signed char mRoute_task_turn_flag;
    signed char reserved00[11];
    float mPos_now[4];
    float mPos_dst[4];
    float mPos_next[4];
    int mArea_now;
    int mArea_dst;
    short mRoute_id_dst;
    signed char mRoute_list_rest;
    signed char mRoute_search_type;
    signed char reserved01[4];
    short mRoute_list[16];
    signed char mSight_search_task_flag;
    signed char mSight_search_parts_id;
    signed char mSight_search_check_bit;
    signed char mSight_search_cnt;
    classOBJ_MODEL *mpSight_search_target;
    signed char mSight_search_task_result;
    signed char reserved10[3];
    short mSight_search_ang_x;
    short mSight_search_ang_y;
    float mSight_search_null_pos[4];
    float mSight_search_rad;
    short mSight_search_dir;
    signed char reserved11[2];
    void *mpList_adr;
    classOBJ_MODEL *mpParent;
};
// class EM_FOOT_EFC_WORK, DWARF record 0x2c063a
class EM_FOOT_EFC_WORK {
public:
    signed char be_flag;
    signed char jnt_no;
    signed char effect_id;
    signed char effect_type;
    int se_no;
    unsigned char _pad33_8[8];
    float offset[4];
};
// class classEMNPC_CORE, DWARF record 0x2b14ea
class classEMNPC_CORE : public classCHARACTER {
public:
    void *mpProg_adr;
    void *mpInit_func_adr;
    void *mpMove_func_adr;
    void *mpDamage_func_adr;
    void *mpDie_func_adr;
    void *mpDead_func_adr;
    void *mpTalk_func_adr;
    void *mpFall_func_adr;
    void *mpDemo_func_adr;
    void *mpQuit_func_adr;
    void *mpAfter_prog_adr;
    void *mpAttack_check_func_adr;
    void *mpAttack_hit_func_adr;
    void *mpDamage_check_func_adr;
    void *mpDamage_set_func_adr;
    void *mpCounterattack_check_func_adr;
    void *mpModel_ctrl_func_adr;
    void *mpCloth_chg_func_adr;
    void *mpPushed_check_func_adr;
    void *mpDead_reaction_set_func_adr;
    unsigned char *mpModel_buf;
    unsigned char *mpMotion_buf;
    unsigned int mParts_group_rest_flag;
    unsigned int mParts_group_rest_flag_old;
    unsigned int mInit_chop_parts_group_flag;
    unsigned int mChop_mask_parts_group_flag;
    signed char mAuto_init_cancel_flag;
    signed char mUnit_link_flag;
    signed char mScr_sp_flag;
    signed char mHand_chg_cancel_flag;
    unsigned char _pad29_4[4];
    unsigned long mContinue_condition;
    unsigned long mContinue_condition2;
    unsigned int mCtrl_attr;
    unsigned int mCtrl_attr2;
    short mInit_motion_id;
    unsigned short mInit_motion_no;
    unsigned char mDamage_flag;
    unsigned char mAttack_hit_flag;
    unsigned char mDie_flag;
    unsigned char mLockon_cancel_flag;
    unsigned int mDamage_mask_flag;
    short mNow_damage;
    short mTotal_damage;
    short mTotal_damage_timer;
    short mTotal_damage_init_time;
    signed char mCounter_check_count;
    signed char mCounter_guard_trg_count;
    signed char mCounter_guard_flag;
    signed char mWeapon_equip_req;
    signed char mAdj_off_flag;
    signed char mDamage_weapon_flag;
    signed char mChop_prio_flag;
    signed char mDamage_blood_type;
    unsigned int mManage_flag;
    unsigned char mEmnpc_rno0;
    unsigned char mEmnpc_rno1;
    unsigned char mEmnpc_rno2;
    unsigned char mEmnpc_rno3;
    float mFrame_move_dist;
    short mDir_y_old;
    short mFrame_move_ang;
    float mPl_dist;
    float mTarget_dist;
    signed char mPl_near_rank;
    signed char mPl_target_near_rank;
    signed char mView_camera_flag;
    signed char mLive_status;
    short mNeck_adj_flag;
    unsigned char mDamage_target_group;
    signed char mDamage_id;
    signed char mTalk_enable_flag;
    signed char mTalk_start_flag;
    signed char mTalk_mask_flag;
    signed char mMsg_exist_flag;
    short mMsg_no;
    short mDown_timer;
    signed char mChop_chance_flag;
    signed char mChop_type;
    signed char mChop_type_keep;
    signed char mSuspicion_level;
    unsigned int mFracture_flag;
    unsigned int mInit_fracture_flag;
    signed char mFracture_chain_id[8];
    signed char mCloth_init_flag;
    signed char mHelmet_init_flag;
    signed char mCloth_stolen_flag;
    signed char mHelmet_stolen_flag;
    signed char mHead_move_flag;
    signed char mHead_move_mask_flag;
    signed char mTalk_check_flag;
    signed char mSelf_fall_req_flag;
    short mDead_erase_timer;
    signed char mBattle_entry_flag;
    signed char mBattle_permit_flag;
    signed char mDie_check_flag;
    signed char mDie_recover_flag;
    unsigned char mDie_cnt;
    unsigned char mDie_cnt_check_flag;
    signed char mGuard_result_flag;
    signed char mBurned_die_flag;
    signed char mBurned_color;
    signed char mWeapon_break_flag;
    short mStun_point_max_tbl[3];
    signed char mAwake_flag;
    signed char mDamage_cancel_flag;
    classOBJ_MODEL *mpLast_target;
    classWORK_CORE *mpBreak_scr_parent;
    unsigned char _pad30_12[12];
    float mScr_adj_vec[4];
    float mDamage_pos_keep[4];
    short mWep_chg_disable_timer;
    short mSuspicion_timer;
    signed char mSet_num_entry_flag;
    signed char mLive_num_entry_flag;
    signed char mKill_req_flag;
    signed char mNo_damage_flag;
    signed char mSpikehole_flag;
    signed char mChop_reduce_life_timer;
    signed char mPushed_damage_cancel_flag;
    signed char mFall_check_result;
    short mPushed_damage_timer;
    signed char mAttack_char_group;
    signed char mAway_req_flag;
    signed char mAlert_check_flag;
    signed char mAlert_off_ok_flag;
    signed char mLadder_end_flag;
    signed char mLadder_back_flag;
    signed char mAlert_check_flag_old;
    signed char mKill_char_group;
    signed char emnpc_reserved0[2];
    unsigned int mRoom_gimmick;
    float mDown_adj_obj_size_y;
    EM_WEP_DURABILITY_TBL *mpDurability_tbl;
    unsigned char _pad31_12[12];
    classAVOID_OBJ mAvoid_obj;
    classEM_SHARING mSharing;
    float mClose_notice_dist_near;
    float mClose_notice_dist_far;
    unsigned char _pad32_8[8];
    EM_FOOT_EFC_WORK mFoot_efc[4];
    signed char mEmnpc_free[96];
};
// class classEMNPC_EX, DWARF record 0x2aebc5
class classEMNPC_EX : public classEMNPC_CORE {
public:
    classEM_CONTROLLER *mpController_adr;
    void *mpEach_move_func_adr;
    void *mpAction_base_func_adr;
    void *mpAction_ex_func_adr;
    void *mpAttack_func_adr;
    void *mpTask_func_adr;
    void *mpMot_set_func_adr;
    void *mpMot_play_func_adr;
    int mPlay_mot_no;
    int mLadder_mot_id;
    unsigned char _pad34_8[8];
};


class classPLAYER;
class SPLINE_MOTION_WORK {
public:
    unsigned char _pad_0[744];
    unsigned char Track_no;
};
class classMOTION_SPLINE {
public:
    unsigned char _pad_0[464];
    SPLINE_MOTION_WORK *mpSpline_motion_work;
};

class EM_BASE4_COM_FREE {
public:
    classOBJ_MODEL *pSub_target;
    signed char lever_damage_cnt;
    signed char lever_release_req;
    signed char reserved[42];
};
class EM00_FREE {
public:
    EM_BASE4_COM_FREE com_free;
    signed char helmet_nobreak_flag;
    signed char hip_fire_cnt;
    signed char hip_fire_set_flag;
    signed char water_flag;
    short default_rot_spd_slow;
    short default_rot_spd_fast;
    short default_wait_rot_spd;
    signed char reserved[38];
};

extern unsigned int DAT_004ec270;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_00551410;

extern "C" void *chop_body_set(classEMNPC_EX *, int);
extern "C" unsigned int Set_blood_neck(classEMNPC_EX *, float *, unsigned int, unsigned int);
extern "C" unsigned int Set_blood_neck2(classEMNPC_EX *, float *, unsigned int, unsigned int);
extern "C" unsigned int Set_section_blood(classEMNPC_EX *, unsigned char, float *, unsigned short);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);
extern "C" void Human_damage_set_prepare(classEMNPC_EX *);
extern "C" int fracture_set(classEMNPC_EX *, int, int);
extern "C" int Human_stand_damage_setup(classEMNPC_EX *);
extern "C" int Dir_base_get(float (*)[4], int);
extern "C" int Dir_base_get2(float (*)[4], int, int);
extern "C" void total_damage_add(classEMNPC_EX *, int);
extern "C" int Human_fake_attack_check(classEMNPC_EX *);
extern "C" short down_time_calc(classEMNPC_EX *, short);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" int com_damage_stun_time_get(classEMNPC_EX *, int);
extern "C" void *Set_all_tbl_efc_obj(unsigned short, classEMNPC_EX *, float *, unsigned char, unsigned char, unsigned int);
extern "C" void se_call_setid_com(unsigned int, classEMNPC_EX *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" int counter_guard_reaction_check(classEMNPC_EX *);
extern "C" int aux_control_start(classPLAYER *, classEMNPC_EX *, void *, unsigned int, unsigned int);
extern "C" void hold_damage_parent_set(classEMNPC_EX *, classPLAYER *, int);
extern "C" void Pl_backhold_param_set(classPLAYER *);
extern "C" void damage_wep_blow(classEMNPC_EX *);
extern "C" void no_adj(classADJ_SCR_CYLINDER *);
extern "C" void old_offset_set(classADJ_SCR_CYLINDER *, float *, int);
extern "C" void Com_attack_aux_control(void);

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
#define RNO_SET(p, v) (*(unsigned int *)&(p)->mEmnpc_rno0 = (v))

static inline int em00_down_motion_check(classEMNPC_EX *pEm)
{
    switch (motion_no_get(pEm->mpMotion_spline, 0)) {
    case 128:
    case 142:
    case 131:
    case 135:
    case 117:
    case 115:
    case 119:
    case 121:
    case 120:
    case 137:
    case 118:
    case 211:
    case 224:
        return 1;
    }
    return 0;
}

static inline void em00_jd(classEMNPC_EX *pEm, int timer)
{
    int dir = Dir_base_get(*pEm->mModel.mpWmat, pEm->mDamage_dir) ^ 1;
    Human_com_damage_set(pEm, 36, dir, timer, 10, 0);
}
static inline void em00_chop_blood(classEMNPC_EX *pEm, float x, int big, int small, int w, float x2, int parts)
{
    sceVu0FVECTOR pos;
    int size;
    pos[0] = x;
    pos[2] = 0.0f;
    pos[1] = 0.0f;
    pos[3] = 1.0f;
    size = DAT_00551410 ? big : small;
    Set_blood_neck(pEm, pos, size, w);
    Set_blood_neck2(pEm, pos, size, w);
    pos[0] = x2;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    Set_section_blood(pEm, parts, pos, 10);
}

int em00_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    classPLAYER *pPl;
    EM00_FREE *pFree;
    int high_flag;

    pFree = (EM00_FREE *)pEm->mEmnpc_free;
    pFree->com_free.lever_release_req = 0;
    if (dmg_id != 128) {
        switch (pEm->mChop_type) {
        case 1:
            if (pEm->mParts_group_rest_flag & 1) {
                pEm->mCondition2 |= 0x4000000000;
                chop_body_set(pEm, 1);
                em00_chop_blood(pEm, -22.0f, 380, 150, 76, -10.0f, 12);
            }
            break;
        case 2:
            if (pEm->mParts_group_rest_flag & 2) {
                pEm->mCondition2 |= 0x4000000000;
                chop_body_set(pEm, 2);
                em00_chop_blood(pEm, 22.0f, 420, 180, 80, 10.0f, 16);
            }
            break;
        case 6:
        case 7:
            break;
        default:
            pEm->mChop_type_keep = -1;
            break;
        }
        if (pEm->mChop_type_keep == -1 && motion_no_get(pEm->mpMotion_spline, 0) == 186 &&
            pEm->mpMotion_spline->mpSpline_motion_work->Track_no > 0) {
            if (pFree->com_free.lever_damage_cnt < 2) {
                pFree->com_free.lever_damage_cnt++;
                Human_com_damage_set(pEm, 26, 0, 0, 10, 0);
                RNO_SET(pEm, 0);
                Human_damage_set_prepare(pEm);
                return 1;
            }
            pFree->com_free.lever_release_req = 1;
        }
    }
    switch (pEm->mChop_type) {
    case 6:
        pEm->mCondition2 |= 0x4000000000;
        fracture_set(pEm, 0, 0);
        break;
    case 7:
        pEm->mCondition2 |= 0x4000000000;
        fracture_set(pEm, 1, 0);
        break;
    }
    if (DAT_004be2e8 == 113 && pEm->mCounter_check_count < 2) {
        pEm->mCounter_guard_trg_count = RAND() % 3 + 2;
    }
    pFree->com_free.lever_damage_cnt = 0;
    switch (dmg_id) {
    case 0:
        Human_stand_damage_setup(pEm);
        Human_com_damage_set(pEm, 34, Dir_base_get(*pEm->mModel.mpWmat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        RNO_SET(pEm, 0);
        break;
    case 1:
        Human_stand_damage_setup(pEm);
        Human_com_damage_set(pEm, 34, Dir_base_get(*pEm->mModel.mpWmat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        RNO_SET(pEm, 0);
        break;
    case 2:
        high_flag = 0;
        switch (pEm->mChop_type) {
        case 1:
        case 2:
            high_flag = 1;
            break;
        }
        if (pEm->mDamage_ex_attr & 0xc00000000000) {
            high_flag = 1;
        }
        if (!pEm->mJump_flag && !high_flag) {
            Human_stand_damage_setup(pEm);
            Human_com_damage_set(pEm, 35, Dir_base_get2(*pEm->mModel.mpWmat, pEm->mDamage_dir, pEm->mCut_result) ^ 1, 0, 10, 0);
            RNO_SET(pEm, 0);
            total_damage_add(pEm, pEm->mNow_damage);
            pEm->mCounter_check_count++;
        } else {
            Human_fake_attack_check(pEm);
            pEm->mDown_timer = down_time_calc(pEm, pEm->mDown_timer);
            em00_jd(pEm, pEm->mDown_timer);
            RNO_SET(pEm, 0);
        }
        break;
    case 3:
        pEm->mDie_flag = 3;
        Human_fake_attack_check(pEm);
        pEm->mDown_timer = down_time_calc(pEm, pEm->mDown_timer);
        if (!pEm->mJump_flag) {
            Human_com_damage_set(pEm, 37, pEm->mCut_result % 3, pEm->mDown_timer, 10, 0);
            RNO_SET(pEm, 0);
        } else {
            em00_jd(pEm, pEm->mDown_timer);
            RNO_SET(pEm, 0);
        }
        break;
    case 4:
        pEm->mDie_flag = 3;
        Human_fake_attack_check(pEm);
        pEm->mDown_timer = down_time_calc(pEm, pEm->mDown_timer);
        if (!pEm->mJump_flag) {
            Human_com_damage_set(pEm, 38, 0, pEm->mDown_timer, 10, 0);
            RNO_SET(pEm, 0);
        } else {
            em00_jd(pEm, pEm->mDown_timer);
            RNO_SET(pEm, 0);
        }
        break;
    case 5:
        com_wep_motion_set(pEm);
        if (pEm->mCom_damage_id == 6) {
            pEm->mCom_damage_timer -= 30;
        }
        pEm->mCom_damage_id = 6;
        pEm->mDie_flag = 3;
        pEm->mJump_flag = 0;
        pEm->mMuteki_flag = 10;
        pEm->mCom_damage_type = em00_down_motion_check(pEm) ^ 1;
        RNO_SET(pEm, 4);
        break;
    case 15:
        Human_fake_attack_check(pEm);
        pEm->mDown_timer = down_time_calc(pEm, pEm->mDown_timer);
        Human_com_damage_set(pEm, 39, 0, pEm->mDown_timer, 10, 0);
        RNO_SET(pEm, 0);
        pEm->mDie_flag = 3;
        break;
    case 16:
        Human_com_damage_set(pEm, 11, 0, com_damage_stun_time_get(pEm, 0), 10, 0);
        RNO_SET(pEm, 0);
        break;
    case 17:
        return 0;
    case 18:
        Human_com_damage_set(pEm, 13, 0, 0, 10, 0);
        RNO_SET(pEm, 0);
        break;
    case 19:
        Human_com_damage_set(pEm, 14, 0, 240, 10, 0);
        RNO_SET(pEm, 0);
        break;
    case 20:
        Human_com_damage_set(pEm, 40, Dir_base_get(*pEm->mModel.mpWmat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        RNO_SET(pEm, 0);
        break;
    case 22:
        pEm->mBe_flag &= ~0x10;
        if (!pFree->hip_fire_set_flag) {
            pFree->hip_fire_cnt++;
        }
        if (pFree->hip_fire_cnt >= 3) {
            pFree->hip_fire_cnt = 3;
            if (!pFree->hip_fire_set_flag) {
                sceVu0FVECTOR ofs = {0.0f, -30.0f, -30.0f, 1.0f};
                Set_all_tbl_efc_obj(60, pEm, ofs, 7, 9, 0x400);
                se_call_setid_com(0xe00090d, pEm, pEm->mGroup, pEm->mId, &pEm->mModel.mPos_x, 0, 0, 0);
                pEm->mMuteki_flag = -1;
                pFree->hip_fire_set_flag = 1;
            }
            return 0;
        }
        Human_com_damage_set(pEm, 42, 0, 0, 10, 0);
        RNO_SET(pEm, 0);
        se_call_setid_com(0x900090d, pEm, pEm->mGroup, pEm->mId, &pEm->mModel.mPos_x, 0, 0, 0);
        return 1;
    case 8:
        counter_guard_reaction_check(pEm);
        pEm->mMuteki_flag = 10;
        pEm->mCom_damage_type = pEm->mGuard_result_flag;
        RNO_SET(pEm, 0x0a000003);
        break;
    case 9:
        if (pEm->mTotal_damage < 700 && pEm->mLife > 0) {
            pEm->mMuteki_flag = 6;
            return 0;
        }
        com_wep_motion_set(pEm);
        pEm->mTotal_damage = 0;
        Human_com_damage_set(pEm, 17, (Dir_base_get(*pEm->mModel.mpWmat, pEm->mDamage_dir) ^ 1) | 0x80, 0, 10, 0);
        RNO_SET(pEm, 0);
        break;
    case 6:
        com_wep_motion_set(pEm);
        RNO_SET(pEm, 0x01000002);
        break;
    case 7:
        com_wep_motion_set(pEm);
        RNO_SET(pEm, 2);
        break;
    case 10:
        Human_com_damage_set(pEm, 13, 1, 0, 10, 0);
        RNO_SET(pEm, 0);
        break;
    case 11:
    case 12:
        break;
    case 13:
        pPl = (classPLAYER *)pEm->mpHold;
        switch (pEm->mHold_damage_type) {
        case 1:
            if (aux_control_start(pPl, pEm, (void *)Com_attack_aux_control, 1, 0) < 0) {
                pEm->mHold_damage_flag = 0;
                return 0;
            }
            Human_com_damage_set(pEm, 19, pEm->mCom_damage_type, 0, 0, 0);
            RNO_SET(pEm, 0);
            break;
        case 2:
            if (aux_control_start(pPl, pEm, (void *)Com_attack_aux_control, 2, 0) < 0) {
                pEm->mHold_damage_flag = 0;
                return 0;
            }
            Human_com_damage_set(pEm, 20, pEm->mCom_damage_type, 0, 0, 0);
            RNO_SET(pEm, 0);
            break;
        case 3:
            if (aux_control_start(pPl, pEm, (void *)Com_attack_aux_control, 3, 0) < 0) {
                pEm->mHold_damage_flag = 0;
                return 0;
            }
            Human_com_damage_set(pEm, 21, pEm->mCom_damage_type, 0, 0, 0);
            RNO_SET(pEm, 0);
            hold_damage_parent_set(pEm, pPl, -1);
            break;
        case 4:
            Pl_backhold_param_set(pPl);
            Human_com_damage_set(pEm, 22, pEm->mCom_damage_type, 0, 0, 0);
            RNO_SET(pEm, 0);
            pEm->mDie_flag = 3;
            hold_damage_parent_set(pEm, pPl, -1);
            break;
        case 5:
            if (aux_control_start(pPl, pEm, (void *)Com_attack_aux_control, 5, -1) < 0) {
                pEm->mHold_damage_flag = 0;
                return 0;
            }
            Human_com_damage_set(pEm, 23, pEm->mCom_damage_type, 0, 0, 0);
            RNO_SET(pEm, 0);
            pEm->mDie_flag = 3;
            hold_damage_parent_set(pEm, pPl, 0);
            damage_wep_blow(pEm);
            break;
        case 6:
            if (aux_control_start(pPl, pEm, (void *)Com_attack_aux_control, 6, 0) < 0) {
                pEm->mHold_damage_flag = 0;
                return 0;
            }
            Human_com_damage_set(pEm, 24, pEm->mCom_damage_type, 0, 0, 0);
            RNO_SET(pEm, 0);
            pEm->mDie_flag = 3;
            hold_damage_parent_set(pEm, pPl, 1);
            break;
        case 7:
            if (aux_control_start(pPl, pEm, (void *)Com_attack_aux_control, 7, -1) < 0) {
                pEm->mHold_damage_flag = 0;
                return 0;
            }
            Human_com_damage_set(pEm, 25, pEm->mCom_damage_type, 0, 0, 0);
            RNO_SET(pEm, 0);
            pEm->mDie_flag = 3;
            hold_damage_parent_set(pEm, pPl, 0);
            break;
        default:
            pEm->mHold_damage_flag = 0;
            return 0;
        }
        break;
    case 32:
        RNO_SET(pEm, 1);
        break;
    case 33:
        RNO_SET(pEm, 1);
        pEm->mCounter_guard_flag = 0;
        break;
    case 26:
        RNO_SET(pEm, 7);
        Human_damage_set_prepare(pEm);
        return 1;
    case 128:
        break;
    }
    Human_damage_set_prepare(pEm);
    if (pEm->mCondition_old & 0x40000000000000) {
        sceVu0FVECTOR vec;
        no_adj(&pEm->mAdj_scr);
        sceVu0SubVector(vec, pEm->mCom_vector, &pEm->mModel.mPos_x);
        old_offset_set(&pEm->mAdj_scr, vec, 0);
    }
    return 1;
}

#endif
