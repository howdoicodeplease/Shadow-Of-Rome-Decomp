// Recovered from em22.cpp: em22_damage_guard at 0x354770, 2044 bytes.

#ifndef RECOVERED_EM22_DAMAGE_GUARD_CPP
#define RECOVERED_EM22_DAMAGE_GUARD_CPP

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


class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

struct EM22_WEP_W {
    unsigned char _pad_0[2];
    unsigned char mId;                     // +0x02
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                         // +0x90
};

struct EM22_TGT_W {
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x20
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                           // +0x0c
    unsigned char _pad_10[0x1a - 0x10];
    unsigned char m1a;                     // +0x1a
    unsigned char _pad_1b[0x20 - 0x1b];
    unsigned char m20;                     // +0x20
    unsigned char m21;                     // +0x21
    unsigned char _pad_22;
    unsigned char m23;                     // +0x23
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char m2c;                     // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;                     // +0x35
    unsigned char m36;                     // +0x36
    unsigned char m37;                     // +0x37
    unsigned char m38;                     // +0x38
    unsigned char m39;                     // +0x39
    unsigned char m3a;                     // +0x3a
};

extern "C" unsigned long guard_material_get(classEMNPC_EX *, int);
extern "C" void Com_damage_guard_efc_set(classEMNPC_EX *, classWEAPON *, float *, unsigned long, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void FUN_001bbda0(classEMNPC_EX *, int);
extern "C" unsigned char em22_cestvs_ck(classEMNPC_EX *, short);
extern "C" int Dir_base_get(float (*)[4], int);
extern "C" void com_damage_init(classEMNPC_EX *, int, int, int, int, signed char);
extern "C" int life_set(classWEAPON *, int, int);
extern "C" int com_damage_move(classEMNPC_EX *);
extern "C" void Pos_set2(float *, int, float, float, float);
extern "C" int Dir_move(short *, short, short);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned char em22_event_ck(classEMNPC_EX *);
extern "C" void damage_quit(classEMNPC_EX *, int);

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

static inline void em22_battle_mode_set(classEMNPC_EX * pEm, int no)
{
    EM22_FREE * pFree = (EM22_FREE *)pEm->mEmnpc_free;

    pEm->mRno2 = no;
    pEm->mRno3 = 0;
    pEm->mEmnpc_rno1 = 0;
    pEm->mGuard_flag = 0;
    pFree->m2c = 0;
    pFree->m35 = 0;
    if (pEm->mMuteki_flag < 0) {
        pEm->mMuteki_flag = 1;
    }
    if (pFree->m38) {
        pFree->m38--;
    }
    if (pFree->m39) {
        pFree->m39--;
    }
}


struct SGT_WEP_PARAM {
    unsigned char _pad_0[0x18];
    unsigned long mAttr;           // +0x18
};

struct SGT_CHR {
    unsigned char _pad_0[0x20];
    unsigned long mStatus;         // +0x20
    unsigned char _pad_28[0x634 - 0x28];
    SGT_WEP_PARAM * mpWep_param;   // +0x634
};

struct SGT_FREE {
    unsigned char _pad_0[0x20];
    unsigned char mGuard_type;     // +0x20
    unsigned char _pad_21[0x36 - 0x21];
    unsigned char m36;             // +0x36
};

struct SGT_EM {
    unsigned char _pad_0[1225];
    unsigned char mGuard_flag;     // +0x4c9
    unsigned char _pad_4ca[0x514 - 0x4ca];
    SGT_CHR * mpChr;               // +0x514
    unsigned char _pad_518[4];
    void * mpWeapon;               // +0x51c
    unsigned char _pad_520[0x9a0 - 0x520];
    SGT_FREE mFree;                // +0x9a0
};

// Same-file callee (matched at 0x354410): CodeWarrior sees that it leaves v0
// alone, which keeps v0 reserved on the paths that reach it.
static void em22_set_guard_type(classEMNPC_EX * pEm0)
{
    SGT_EM * pEm = (SGT_EM *)pEm0;
    SGT_FREE * pFree;
    SGT_CHR * pChr;
    SGT_WEP_PARAM * pWep_param;

    pChr = pEm->mpChr;
    pFree = &pEm->mFree;
    pWep_param = 0;
    if (pChr != 0) {
        pWep_param = pChr->mpWep_param;
    }
    switch (pFree->mGuard_type) {
    case 1:
        if (pWep_param != 0 && (pWep_param->mAttr & 0x4000000) && pEm->mpWeapon != 0) {
            pFree->mGuard_type = 49;
        }
        break;
    case 49:
        if (pWep_param != 0 && !(pWep_param->mAttr & 0x4000000)) {
            pFree->mGuard_type = 1;
        }
        break;
    case 2:
        if (pWep_param != 0 && (pWep_param->mAttr & 0x4004000000UL)) {
            pFree->mGuard_type = 50;
        }
        if (pEm->mpChr->mStatus & 0x800000000UL) {
            pFree->mGuard_type = 50;
        }
        break;
    case 50:
        if (!(pChr->mStatus & 0x800000000UL) && pFree->m36 == 0 && pWep_param != 0 &&
            !(pWep_param->mAttr & 0x4004000000UL)) {
            pFree->mGuard_type = 2;
        }
        break;
    }
    pEm->mGuard_flag = pFree->mGuard_type;
}

void em22_damage_guard(classEMNPC_EX *pEm)
{
    classWEAPON *pWep_rh;
    classWEAPON *pWep_lh;
    EM22_FREE *pFree;
    unsigned int guard_slide_flag;
    unsigned int guard_dir_flag;
    unsigned int motion;
    unsigned int attr;

    pWep_rh = pEm->mpWeapon[0];
    pWep_lh = pEm->mpWeapon[1];
    pFree = (EM22_FREE *)pEm->mEmnpc_free;
    pEm->mCondition |= 0x20000001;
    guard_slide_flag = pEm->mCom_damage_type >> 4;
    guard_dir_flag = pEm->mCom_damage_type & 0xf;
    switch (pEm->mCom_damage_rno0) {
    case 0:
        pEm->mCondition2 |= 1;
        attr = 0x40;
        switch (guard_slide_flag) {
        case 0:
            pFree->m20 = 1;
            if (guard_dir_flag) {
                motion = 226;
            } else {
                motion = 223;
                if (pEm->mCom_damage_signal == 1) {
                    attr = 0;
                }
            }
            break;
        case 1:
            if (pFree->m21 > (RAND_STEP() & 1)) {
                pFree->m36 = 1;
            }
            if (pFree->m36) {
                pFree->m20 = 50;
            } else {
                pFree->m20 = 2;
            }
            if (guard_dir_flag) {
                motion = 226;
            } else {
                motion = 223;
                if (pEm->mCom_damage_signal == 1) {
                    attr = 0;
                }
            }
            Com_damage_guard_efc_set(pEm, pWep_lh, ((EM22_WEP_W *)pWep_lh)->mPos, guard_material_get(pEm, 2), 0);
            break;
        case 2:
            pFree->m20 = 1;
            com_wep_ex_motion_set(pEm, 0, 0);
            if (guard_dir_flag) {
                motion = 226;
            } else {
                motion = 221;
                if (pEm->mCom_damage_signal == 1) {
                    attr = 0;
                }
            }
            FUN_001bbda0(pEm, 1);
            break;
        }
        pEm->mpMotion_spline->set(motion | 0x100, attr);
        if (guard_dir_flag) {
            pEm->mGuard_spd = -10.0f;
        } else if (pEm->mCom_damage_signal == 1) {
            pEm->mGuard_spd = 0.0f;
        } else {
            pEm->mGuard_spd = -10.0f;
        }
        pEm->mCom_damage_rno0++;
        switch (guard_slide_flag) {
        case 1:
            if (em22_cestvs_ck(pEm, -50)) {
                com_damage_init(pEm, 15, Dir_base_get(*pEm->mModel.mpWmat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
                pFree->m1a = 0;
                pEm->mGuard_flag = 0;
                pFree->m23 = 0;
                return;
            }
            break;
        case 2:
            if (life_set(pWep_rh, 0, -100) <= 0) {
                pEm->mCondition2 |= 0x80000000000;
                com_damage_init(pEm, 15, Dir_base_get(*pEm->mModel.mpWmat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
                pFree->m1a = 0;
                pEm->mGuard_flag = 0;
                pFree->m23 = 0;
                com_damage_move(pEm);
                return;
            }
            break;
        }
    case 1:
        pEm->mCom_damage_rno0++;
    case 2:
        if (pEm->mGuard_spd != 0.0f) {
            Pos_set2(&pEm->mModel.mPos_x, pEm->mGuard_dir_y, 0.0f, 0.0f, pEm->mGuard_spd);
            pEm->mGuard_spd += 0.75f;
            if (pEm->mGuard_spd > 0.0f) {
                pEm->mGuard_spd = 0.0f;
            }
        }
        Dir_move(&pEm->mModel.mDir_y, pEm->mGuard_dir_y, 256);
        if (pEm->mpMotion_spline->end_check(0)) {
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            pEm->mMuteki_flag = 1;
            pEm->mGuard_flag = 0;
            em22_event_ck(pEm);
            damage_quit(pEm, 0);
            if (((EM22_TGT_W *)pEm->mpTarget)->mCondition & 0x100000000) {
                pEm->mCom_damage_signal = 1;
            }
            if (pFree->m3a > 50) {
                pEm->mCom_damage_signal = 1;
            }
            if (pEm->mCom_damage_signal == 1) {
                damage_quit(pEm, 0);
                pFree->m20 = 0;
                pFree->m36 = 0;
                pEm->mGuard_flag = pFree->m20;
                if (pEm->mpWeapon[0] && ((EM22_WEP_W *)pEm->mpWeapon[0])->mId != 188) {
                    if (pFree->mDist < 250.0f) {
                    if (RAND_STEP() & 1) {
                        em22_battle_mode_set(pEm, 19);
                    } else {
                        em22_battle_mode_set(pEm, 32);
                    }
                    } else {
                    if (RAND_STEP() & 1) {
                        em22_battle_mode_set(pEm, 19);
                    } else {
                        em22_battle_mode_set(pEm, 31);
                    }
                    }
                } else {
                    if (pFree->mDist < 300.0f) {
                    if (RAND_STEP() & 1) {
                        em22_battle_mode_set(pEm, 24);
                    } else {
                        em22_battle_mode_set(pEm, 30);
                    }
                    } else {
                        em22_battle_mode_set(pEm, 20);
                    }
                }
                return;
            }
        }
        break;
    }
    em22_set_guard_type(pEm);
}

#endif
