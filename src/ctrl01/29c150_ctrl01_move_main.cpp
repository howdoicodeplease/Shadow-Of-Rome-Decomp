// Recovered from ctrl01.cpp: ctrl01_move_main at 0x29c150, 13064 bytes.
// slide_naiseki: #pragma always_inline on so sceVu0CopyMatrix inlines; (int d, wmat) param order; rot_y caches v1[0] in a local

// Recovered from ctrl01.cpp: ctrl01_move_main at 0x29c150, 13064 bytes.

#ifndef RECOVERED_CTRL01_MOVE_MAIN_CPP
#define RECOVERED_CTRL01_MOVE_MAIN_CPP

#include "include/vu0.h"

#define ABS(x) (((x) < 0) ? -(x) : (x))

class classAUDIENCE;
class classEMNPC_EX;
class classPAD;
class classPLAYER;
class classRACE_ROUTE;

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
class RACE_ROUTE_NODE;
class WEP_ATTACK_PARAM_INIT_TBL;
class WEP_MOTION_ID_TBL;
class WEP_OFFSET_TBL;
class WORK_MAN_LIST;
class _JNT_WK;
class classADJ_OBJ;
class classADJ_SCR;
class classADJ_SCR_CYLINDER;
class classADJ_SCR_LINE;
class classADJ_SCR_MAN;
class classAVOID_OBJ;
class classCHAIN;
class classCHARACTER;
class classCTRL;
class classEFFECT;
class classEMNPC_CORE;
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
class classOM;
class classPHYSICS;
class classTEX_HANDLE;
class classWEAPON;
class classWORK_CORE;

// class CTRL01_FREE, DWARF record 0x60a777
class CTRL01_FREE {
public:
    classCTRL *pRace_ctrl;
    classCHARACTER *pChar;
    classEMNPC_CORE *(pEm[2]);
    classOM *pOm;
    classCTRL *pTarget_ctrl;
    classOBJ_MODEL *pTarget_char;
    classWEAPON *pGet_wep;
    float spd_max_z;
    float spd_adj_x;
    float route_dist;
    signed char mode;
    signed char rank;
    signed char level;
    signed char chariot_kind;
    int life_max;
    int life_r;
    int life_l;
    int stamina_max;
    int stamina;
    short spd_timer;
    short lap_count;
    signed char node_count;
    signed char node_count_old;
    short life_body;
    float node_dist;
    unsigned char push_timer;
    unsigned char dummy[3];
    short slide_dir;
    signed char slide_timer;
    unsigned char hosei_rank;
    unsigned char push_group;
    unsigned char chariot_color;
    unsigned char attacked_timer;
    unsigned char straight_flg;
    float slide_spd_x;
    float slide_spd_xx;
    RACE_ROUTE_NODE *pNode;
    float total_dist;
    unsigned char wheel_sound_cnt;
    unsigned char foot_sound_cnt;
    unsigned char wheel_sound_tgl;
    unsigned char wheel_break_sound;
    unsigned char vib_body_cnt;
    unsigned char no_battle_flg;
    unsigned char o_vs_s_muteki_timer;
    unsigned char wheel_cure_timer;
    unsigned char no_last_timer;
    unsigned char slave_hit_bit;
    signed char round;
    unsigned char top_keep_time;
    unsigned char node_old_id;
    unsigned char _pad1_3[3];
};
// class CTRL02_FREE, DWARF record 0xa3de7c
class CTRL02_FREE {
public:
    classCTRL *(pChariot_ctrl[8]);
    classEMNPC_CORE *(pSlave[4]);
    classCTRL *pTop_chariot;
    unsigned int kakashi_timer;
    signed char ctrl_num;
    signed char lap_max;
    unsigned char pl_rank;
    unsigned char race_abort_flg;
    short wait_flg;
    short disp_timer;
    short timer;
    unsigned char demo_rno;
    unsigned char demo_type;
    classCTRL *pPlayer;
    signed char chariot_live_num;
    unsigned char battle_flg;
    unsigned char final_straight;
    unsigned char final_lap;
    unsigned char final_lap_timer;
    unsigned char completed_flg;
    unsigned short completed_timer;
    unsigned short total_time;
    unsigned short total_time_old;
    unsigned short lap_time;
    unsigned char mes_battle;
    unsigned char mes_wep;
    unsigned char mes_stamina;
    unsigned char lap_no;
    unsigned char top_run_count;
    unsigned char slave_hit_bit;
    unsigned char last_keep_time;
    unsigned char kakashi_break_num;
    unsigned char fastest_flg;
    signed char race_no;
};
// class HIT_WORK, DWARF record 0x4a37f
class HIT_WORK {
public:
    unsigned char be_flag;
    unsigned char type;
    unsigned char group;
    unsigned char entry_history;
    classOBJ_MODEL *pParent;
    float ((*pMat)[4])[4];
    float (*pPos0)[4];
    float (*pPos1)[4];
    float rad0;
    float rad1;
    signed char hit_num;
    signed char time_div_num;
    signed char reserved0[2];
    float pos0_world[4];
    float pos1_world[4];
    float pos0_old[4];
    float pos1_old[4];
    unsigned int hit_id;
    unsigned short attack_dir;
    unsigned short damage_dir;
    unsigned short damage_point;
    unsigned short damage_result;
    unsigned short momentum_point;
    unsigned short momentum_result;
    unsigned long attack_attr;
    unsigned long damage_attr;
    unsigned char cut_dir;
    unsigned char cut_result;
    short oil_point;
    short oil_result;
    unsigned char hit_stop_time;
    unsigned char hit_stop_result;
    classOBJ_MODEL *pDamage_work;
    short stun_point;
    short stun_result;
    float damage_pos[4];
    classOBJ_MODEL *pPl_damage_work;
    classOBJ_MODEL *pPl_throw_damage_work;
    short honey_point;
    short honey_result;
    signed char reserved[4];
    unsigned long attack_ex_attr;
    unsigned long damage_ex_attr;
};
// class OM0A_FREE, DWARF record 0x9856c2
class OM0A_FREE {
public:
    float spd[10][4];
    float spd_old[4];
    float pos_wheel[2][4];
    classCTRL *pParent;
    classEFFECT *(pEfc[2]);
    float centrifugal_spd;
    short rad_chariot[4];
    short rad_wheel_r[4];
    short rad_wheel_l[4];
    short dir_diff_old;
    unsigned char wheel_cnt;
    unsigned char _pad2_5[5];
};
// class RACE_ROUTE_NODE, DWARF record 0x607133
class RACE_ROUTE_NODE {
public:
    short order_id;
    signed char type;
    signed char reserved[1];
    void *pPrev;
    void *pNext;
    float dist;
    float pos[4];
    float dir_vec[4];
    float border0[4];
    float border1[4];
    float area_min_x;
    float area_min_z;
    float area_max_x;
    float area_max_z;
    float record_pos[4];
    unsigned int record_no;
    unsigned char _pad3_12[12];
};
// class WORK_MAN_LIST, DWARF record 0x76abd
class WORK_MAN_LIST {
public:
    WORK_MAN_LIST *pNext;
    classOBJ_MODEL *pObj;
    unsigned int unq_id;
    unsigned int reserved;
};
// class classWORK_CORE, DWARF record 0x61b90d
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
    unsigned char _pad4_4[4];
    unsigned long mCondition;
    unsigned long mCondition_old;
    unsigned long mCondition2;
    unsigned long mCondition2_old;
};
// class QWORD, DWARF record 0x60821d
class QWORD {
public:
    unsigned long I64[2];
};
// class classMODEL_BASE, DWARF record 0x604596
class classMODEL_BASE {
public:
    unsigned int mAttribute;
    unsigned int mAttribute_old;
    unsigned char _pad6_8[8];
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
    unsigned char _pad7_12[12];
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
    unsigned char _pad8_12[12];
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
    unsigned char _pad9_16[16];
};
// class classMODEL, DWARF record 0x61554d
class classMODEL : public classMODEL_BASE {
public:

};
// class classADJ_OBJ, DWARF record 0x624256
class classADJ_OBJ {
public:
    signed char mWork_num;
    signed char mEntry_num;
    unsigned char _pad12_2[2];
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
    unsigned char _pad13_12[12];
    float mSlip_mat[4][4];
};
// class classOBJ_MODEL, DWARF record 0x605278
class classOBJ_MODEL : public classWORK_CORE {
public:
    MOD_HEAD *mpLoad_model;
    unsigned char _pad5_12[12];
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
    unsigned char _pad10_8[8];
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
    unsigned char _pad11_12[12];
    classADJ_OBJ mAdj_obj;
    float mHeight;
    short mWeight;
    short mMomentum;
    unsigned char _pad14_8[8];
    float mBefore_adj_pos[4];
    unsigned int mEfc_flag;
    unsigned char *mpEfc_data_buff;
    int mCheck_result;
    unsigned char _pad15_4[4];
    float mGnd_pos[4];
    float mGnd_pos_old[4];
    float mGnd_norm[4];
    classADJ_SCR_MAN *mpGnd_manager;
    float (*mpCheck_pos)[4];
    float *mpCheck_ofs_y;
    unsigned int mGnd_manage_status;
    short mGnd_manage_time;
    short mGnd_manage_timer;
    unsigned char _pad16_12[12];
};
// class classHIT, DWARF record 0x6155fd
class classHIT {
public:
    int mWork_num;
    HIT_WORK *mpWork_adr;
    classOBJ_MODEL *mpParent;
};
// class classLOCKON, DWARF record 0x60d4ff
class classLOCKON {
public:
    signed char mWork_num;
    unsigned char _pad17_3[3];
    LOCKON_WORK *mpWork_adr;
    classOBJ_MODEL *mpParent;
};
// class classCTRL, DWARF record 0x607fa7
class classCTRL : public classOBJ_MODEL {
public:
    classOBJ_MODEL *mpParent;
    classHIT mHit;
    classLOCKON mLockon;
    void *mpProg_adr;
    void *mpQuit_prog_adr;
    void *mpFree;
    unsigned char _pad18_8[8];
    int mFree[32];
};
// class classADJ_SCR, DWARF record 0x6207ca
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
// class classADJ_SCR_CYLINDER, DWARF record 0x6209eb
class classADJ_SCR_CYLINDER : public classADJ_SCR {
public:
    unsigned char _pad21_8[8];
    float mModel_pos0[4];
    float mModel_pos1[4];
    float mModel_pos_old0[4];
    float mModel_pos_old1[4];
    float mLen;
    ADJ_SCR_PRIM *mpCurrent_prim;
    unsigned char _pad22_8[8];
};
// class ITEM_CARRY_INFO, DWARF record 0x6218f5
class ITEM_CARRY_INFO {
public:
    signed char be_flag;
    signed char info_id;
    unsigned short item_id;
    signed char base_probability;
    signed char add_probability;
    signed char reserved[2];
};
// class classCHARACTER, DWARF record 0x60d610
class classCHARACTER : public classOBJ_MODEL {
public:
    short mLife_max;
    short mLife;
    short mVital_max;
    short mVital_dec;
    short mVital;
    unsigned char _pad19_2[2];
    classOBJ_MODEL *mpParent;
    float mInit_pos[4];
    short mInit_dir[3];
    short mSecall_check;
    unsigned char _pad20_8[8];
    classADJ_SCR_CYLINDER mAdj_scr;
    classHIT mHit;
    classLOCKON mLockon;
    unsigned long mAttribute;
    unsigned char mChar_group;
    unsigned char mHit_enable_char_group;
    unsigned char mTarget_char_group;
    unsigned char mWep_guard_enable_flag;
    unsigned char _pad23_4[4];
    unsigned long mDamage_attr;
    unsigned long mDamage_ex_attr;
    unsigned short mDamage_dir;
    unsigned short mOil_result;
    unsigned short mHoney_result;
    unsigned char mCut_result;
    unsigned char mHit_stop_result;
    short mStun_result;
    unsigned char _pad24_2[2];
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
    unsigned char _pad25_1[1];
    int mHold_scr_adj_flag;
    unsigned char _pad26_12[12];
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
    unsigned char _pad27_1[1];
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
    unsigned char _pad28_4[4];
    unsigned long mAux_control_condition_backup;
    unsigned long mAux_control_condition_old_backup;
    float mAux_control_spd_y_backup;
    float mAux_control_spd_z_backup;
    unsigned int (*mAux_control_func)(classCHARACTER *);
    classOBJ_MODEL *mpAux_control;
    ACT_ATR_PARAM *mAct_atr_param;
    unsigned char _pad29_4[4];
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
    unsigned char _pad30_2[2];
    void *mpBody_effect_tbl;
    short mRolling_dir;
    signed char mAux_trans_flag;
    unsigned char mUpdate_matrix_flag;
    unsigned char _pad31_8[8];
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
    unsigned char _pad32_1[1];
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
// class classAVOID_OBJ, DWARF record 0x614044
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
// class classEM_SHARING, DWARF record 0x615fa2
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
// class EM_FOOT_EFC_WORK, DWARF record 0x60b6bb
class EM_FOOT_EFC_WORK {
public:
    signed char be_flag;
    signed char jnt_no;
    signed char effect_id;
    signed char effect_type;
    int se_no;
    unsigned char _pad37_8[8];
    float offset[4];
};
// class classEMNPC_CORE, DWARF record 0x60877e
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
    unsigned char _pad33_4[4];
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
    unsigned char _pad34_12[12];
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
    unsigned char _pad35_12[12];
    classAVOID_OBJ mAvoid_obj;
    classEM_SHARING mSharing;
    float mClose_notice_dist_near;
    float mClose_notice_dist_far;
    unsigned char _pad36_8[8];
    EM_FOOT_EFC_WORK mFoot_efc[4];
    signed char mEmnpc_free[96];
};
// class classADJ_SCR_LINE, DWARF record 0x6111c7
class classADJ_SCR_LINE : public classADJ_SCR {
public:
    unsigned char _pad40_8[8];
    float mPoint0[4];
    float mPoint1[4];
    float mOffset[4];
    signed char mPoint_type;
    unsigned char _pad41_15[15];
    float mLine_pos0[4];
    float mLine_pos1[4];
    float mLine_dist;
    unsigned char _pad42_12[12];
};
// class classOM, DWARF record 0x61464f
class classOM : public classCHARACTER {
public:
    classOBJ_MODEL *mpParent;
    signed char mParent_jnt_no;
    signed char mParent_wep_no;
    unsigned char mItem_id;
    unsigned char mItem_num;
    float mJnt_offset_x;
    float mJnt_offset_y;
    float mJnt_offset_z;
    short mJnt_rot_x;
    short mJnt_rot_y;
    short mJnt_rot_z;
    unsigned char mBreak;
    unsigned char pad;
    unsigned char *mpModel_buf;
    unsigned short mBreak_flag;
    unsigned char _pad38_2[2];
    unsigned int mModel_attribute;
    unsigned char _pad39_8[8];
    classADJ_SCR_LINE mAdj_line;
    void *mpProg_adr;
    void *mpAfter_prog_adr;
    void *mpQuit_prog_adr;
    void *mpFree;
    unsigned char _pad43_16[16];
    unsigned char mOm_free[32];
};
// class classWEAPON, DWARF record 0x60be41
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
    unsigned char _pad44_1[1];
    float mJnt_offset_x;
    float mJnt_offset_y;
    float mJnt_offset_z;
    short mJnt_rot_x;
    short mJnt_rot_y;
    short mJnt_rot_z;
    unsigned char _pad45_2[2];
    unsigned char *mpModel_buf;
    unsigned char *mpMotion_buf;
    unsigned char _pad46_8[8];
    float mInit_pos[4];
    short mInit_dir[3];
    unsigned char _pad47_2[2];
    float mCenter_pos_y;
    float mCenter_pos_y_old;
    signed char mWep_hit_cancel_flag;
    signed char mWep_hit_set_flag;
    signed char mWep_hit_throw_flag;
    unsigned char mSecall_timer;
    unsigned char _pad48_12[12];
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
    unsigned char _pad49_2[2];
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
    unsigned char _pad50_4[4];
    float mFloor_normal[4];
    void *mpFree;
    unsigned char _pad51_12[12];
    unsigned char mWep_free[16];
    signed char mWater_check;
    signed char mSalvo_check_flag;
    short mSalvo_check_timer;
    unsigned char _pad52_12[12];
};

extern int DAT_004b1d0c __attribute__((section(".sdata")));
extern int DAT_004b1d64 __attribute__((section(".sdata")));
extern short DAT_004b1d18 __attribute__((section(".sdata")));
extern float DAT_0045b110[];
extern int DAT_0045b100[];
extern classAUDIENCE DAT_004fe920;
extern classPAD DAT_004bc400;
extern int DAT_004be564;
extern volatile int DAT_00552548;
extern float *DAT_00507e20;
extern unsigned char DAT_004ea14a;
extern unsigned char DAT_004be304;
extern float DAT_0045b130[];
extern float DAT_0045b0c0[];
extern float DAT_0045af70[][8];
extern float DAT_0045b0d0[];
extern float DAT_0045af10[][8];
extern short DAT_0045b070[][8];
extern short DAT_004b0df0[] __attribute__((section(".sdata")));
extern float DAT_004232f0[];
extern float DAT_0045b170[4];
extern float DAT_0045aff0[][8];
extern WORK_MAN_LIST *DAT_004e69f0;
extern unsigned int DAT_004ec270;
extern classRACE_ROUTE DAT_00545210;

extern "C" float get_dist_between_top(classCTRL *);
extern "C" float FUN_0011f840(float, float);
extern "C" int Dir_value_get(int);
extern "C" float Fpu_distance(float *, float *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" int Em06_damage_set(classEMNPC_EX *, int);
extern "C" int cheer_cnt_add(classAUDIENCE *, int, int, int, unsigned char);
extern "C" void RotVectorY(float *, float *, short);
extern "C" void sceVu0SubVector(float *, float *, float *);
extern "C" void Set_hit_chariot_particle(float *, short);
extern "C" void vib_set_small(classPAD *, int, unsigned short);
extern "C" void vib_set_large(classPAD *, int, unsigned char, unsigned char, unsigned short);
extern "C" void parts_break(classCTRL *);
extern "C" void parts_disp_change(classMODEL *, int, int);
extern "C" void damage_start(classEMNPC_CORE *, int, int);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void sceVu0AddVector(float *, float *, float *);
extern "C" RACE_ROUTE_NODE * near_node_get_only(classRACE_ROUTE *, float *);
extern "C" float near_dist_calc(classRACE_ROUTE *, RACE_ROUTE_NODE *, float *);
extern "C" float near_node_dist_get(classRACE_ROUTE *, RACE_ROUTE_NODE *, float *);
extern "C" void ctrl01_mode_change_check(classCTRL *);
extern "C" float Vu0_distance(float *, float *);
extern "C" void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern "C" void sceVu0Normalize(float *, float *);
extern "C" void Set_sandsmoke(float *, unsigned int);
extern "C" void control_dir_set(classPLAYER *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_ck(short, short, short);
extern "C" void Disp_moji_info_to_chariot(unsigned char);
extern "C" void Ctrl01_run_record_line(classCTRL *);
extern "C" void Pos_set(classOBJ_MODEL *, float, float, float);
extern "C" void Vu0_make_matrix_Y(float (*)[4], short);

static inline bool se_area_check(float *pPos)
{
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;

    sceVu0CopyVector(pos0, pPos);
    sceVu0CopyVector(pos1, DAT_00507e20);
    pos0[3] = 1.0f;
    pos1[3] = 1.0f;
    if (Fpu_distance(pos0, pos1) < 3000.0f) return 1;
    return 0;
}

static inline void add_wheel_ofs(float *pPos, int dir)
{
    sceVu0FVECTOR ofs;

    ofs[0] = 0.0f;
    ofs[1] = 0.0f;
    ofs[2] = 80.0f;
    ofs[3] = 1.0f;
    RotVectorY(ofs, ofs, dir);
    sceVu0AddVector(pPos, pPos, ofs);
}

static inline unsigned int rand_get(void)
{
    return DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5;
}

#define SIN(d) DAT_004232f0[(short)(d) & 0xfff]
#define COS(d) DAT_004232f0[((short)(d) + 1024) & 0xfff]

static inline float SinF(short a) { return DAT_004232f0[a & 0xfff]; }
static inline float CosF(short a) { return DAT_004232f0[(a + 1024) & 0xfff]; }

static inline void rot_y(float *v0, float *v1, short dir)
{
    float s = SinF(dir);
    float c = CosF(dir);
    float x = v1[0];
    v0[0] = x * c + v1[2] * s;
    v0[1] = v1[1];
    v0[2] = v1[2] * c - x * s;
}

#pragma always_inline on
static inline float slide_naiseki(int d, float (*wmat)[4])
{
    sceVu0FVECTOR vec;
    sceVu0FVECTOR dir;
    sceVu0FMATRIX m;

    sceVu0CopyMatrix(m, wmat);
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    rot_y(vec, DAT_0045b170, d);
    sceVu0ApplyMatrix(dir, m, DAT_0045b170);
    sceVu0Normalize(dir, dir);
    return vec[0] * dir[2] - dir[0] * vec[2];
}

static inline int side_check(float *pMy_pos, short dir, float *pTgt_pos)
{
    sceVu0FVECTOR vec;
    sceVu0FVECTOR tmp;

    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 1.0f;
    vec[3] = 1.0f;
    RotVectorY(vec, vec, dir);
    sceVu0SubVector(tmp, pTgt_pos, pMy_pos);
    return (int)(vec[0] * tmp[2] - tmp[0] * vec[2]);
}

void ctrl01_move_main(classCTRL * pCtrl)
{
    CTRL01_FREE * pCf;
    CTRL02_FREE * pCf2;
    classCTRL * pTc2;
    classCHARACTER * pChar;
    classOM * pOm;
    classEMNPC_CORE * pEm;
    classWEAPON * pWep;
    HIT_WORK * pHit;
    WORK_MAN_LIST * pList;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    sceVu0FMATRIX mat;
    unsigned int wheel_break_flg;
    int attr;
    int d0;
    int dir_y0;
    int dir_y1;
    float dist;
    float spd_x;
    float spd_z;
    float spd_max;
    float spd_add;
    float spd_adj;
    float bet_dist;

    pCf = (CTRL01_FREE *)pCtrl->mpFree;
    attr = 0;
    pCf2 = (CTRL02_FREE *)pCf->pRace_ctrl->mpFree;
    pChar = pCf->pChar;
    pOm = pCf->pOm;
    DAT_004b1d0c = (pChar->mGroup == 0) ? 1 : 0;
    wheel_break_flg = 0;
    dist = get_dist_between_top(pCtrl);
    pCf->level = (dist == 0.0f) ? 0 :
                 (dist < 1000.0f) ? 1 :
                 (dist < 2000.0f) ? 2 :
                 (dist < 5000.0f) ? 3 :
                 (dist < 10000.0f) ? 4 :
                 (dist < 20000.0f) ? 5 :
                 (dist < 80000.0f) ? 6 : 7;
    if (pCf->level == 0) {
        if (pCf->top_keep_time < 200) pCf->top_keep_time++;
    } else {
        pCf->top_keep_time = 0;
    }
    dir_y0 = (int)(651.8986f * FUN_0011f840(pOm->mModel.mPos_x - pOm->mModel.mOld_x,
                                             pOm->mModel.mPos_z - pOm->mModel.mOld_z)) & 0xfff;
    dir_y0 = Dir_value_get(pCtrl->mModel.mDir_y - dir_y0 + 2048);
    if (pOm->mScr_adj_flag < 0 || pOm->mObj_adj_flag) {
        if (dir_y0 > 0) {
            dir_y1 = 1024 - (dir_y0 & 0xfff);
            dir_y1 = ABS(dir_y1);
            if (dir_y1 > 512) dir_y1 = 512;
            spd_x = -pCtrl->mSpd_x;
            if (spd_x > 0.0f) spd_x = 0.0f;
            pCtrl->mSpd_x = spd_x - pCtrl->mSpd_z * (float)dir_y1 / 4096.0f;
            if (pCtrl->mSpd_x < -10.0f) pCtrl->mSpd_x = -10.0f;
            if (pCf->spd_adj_x > 0.0f) pCf->spd_adj_x = 0.9f * -pCf->spd_adj_x;
        } else {
            dir_y1 = 3072 - (dir_y0 & 0xfff);
            dir_y1 = ABS(dir_y1);
            if (dir_y1 > 512) dir_y1 = 512;
            spd_x = -pCtrl->mSpd_x;
            if (spd_x < 0.0f) spd_x = 0.0f;
            pCtrl->mSpd_x = spd_x + pCtrl->mSpd_z * (float)dir_y1 / 4096.0f;
            if (pCtrl->mSpd_x > 10.0f) pCtrl->mSpd_x = 10.0f;
            if (pCf->spd_adj_x < 0.0f) pCf->spd_adj_x = 0.9f * -pCf->spd_adj_x;
        }
        if (pOm->mObj_adj_flag & 8) {
            classOM * pTarget_om;
            OM0A_FREE * pTarget_om_free;
            classCTRL * pTc;
            CTRL01_FREE * pTf;
            classEMNPC_EX * pTe;

            pTarget_om = (classOM *)pOm->mAdj_obj.mpOm_adr;
            if (pTarget_om && pTarget_om->mId != pCf->pOm->mId &&
                (pTarget_om->mId == 67 || pTarget_om->mId == 11 || pTarget_om->mId == 37)) {
                pTc = ((OM0A_FREE *)pTarget_om->mpFree)->pParent;
                pTf = (CTRL01_FREE *)pTc->mpFree;
                if (pTc) {
                    if (se_area_check(&pChar->mModel.mPos_x)) se_call(0x50a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                    pTf->push_group = pCf->pChar->mGroup;
                    if (ABS(pCf->slide_spd_x) > 1.0f) {
                        if (ABS(pTf->slide_spd_xx) < 1.0f) {
                            pTf->slide_spd_xx += pCf->slide_spd_x * DAT_0045b110[pCf->chariot_kind];
                            pTf->slide_spd_x = 0.0f;
                            pTf->slide_dir = 0;
                            pTf->slide_timer = -16;
                            pTf->attacked_timer = 30;
                            pTc->mSpd_z *= 0.8f;
                            if (pTarget_om->mId != 37 && pTarget_om->mLife >= 0) Em06_damage_set((classEMNPC_EX *)pTf->pChar, 0);
                            pCf->pChar->mSpd_x = 0.0f;
                            pCf->spd_adj_x = 0.0f;
                            pCf->slide_spd_x *= -0.5f;
                            pCf->slide_dir = -pCf->slide_dir;
                            cheer_cnt_add(&DAT_004fe920, -1, 0, -1, 64);
                        }
                    } else if (side_check(&pCf->pChar->mModel.mPos_x, pCf->pChar->mModel.mDir_y, &pTf->pChar->mModel.mPos_x) > 0) {
                        pCf->spd_adj_x = 5.0f;
                    } else {
                        pCf->spd_adj_x = -5.0f;
                    }
                }
            }
        }
        if (pOm->mScr_adj_flag < 0) {
            int shock_value;
            float shock_hosei;

            pCf->spd_adj_x = 0.0f;
            if (!pCf->push_group) pCtrl->mSpd_z *= 0.9f;
            spd_z = pCtrl->mSpd_z;
            if (pOm->mId != 37) {
                if (dir_y0 > 768 && dir_y0 < 2048) {
                    Set_hit_chariot_particle(pOm->mModel.mpWmat[4][3], dir_y0);
                    if (!DAT_004b1d0c || !(DAT_004be564 & 0x800)) {
                        if (pCf->life_r > 0) {
                            if ((pCf->life_r -= (int)(0.5f * spd_z / 2.0f)) < 0) {
                                pCf->life_r = 0;
                                wheel_break_flg = 1;
                            }
                        }
                    }
                }
                if (dir_y0 < -768 && dir_y0 > -2048) {
                    Set_hit_chariot_particle(pOm->mModel.mpWmat[5][3], dir_y0);
                    if (!DAT_004b1d0c || !(DAT_004be564 & 0x800)) {
                        if (pCf->life_l > 0) {
                            if ((pCf->life_l -= (int)(0.5f * spd_z / 2.0f)) < 0) {
                                pCf->life_l = 0;
                                wheel_break_flg = 1;
                            }
                        }
                    }
                }
            }
            dir_y1 = ABS(dir_y0) + 512;
            if (dir_y1 > 1024) dir_y1 = 1024;
            if (pCf2->race_no == 5) {
                shock_value = ABS(dir_y0);
                if (shock_value > 500) shock_value = 500;
                pCtrl->mSpd_z *= (5000.0f - shock_value) / 5000.0f;
            } else {
                shock_value = ABS(dir_y0);
                if (shock_value > 500) shock_value = 500;
                pCtrl->mSpd_z *= (float)(dir_y1 * dir_y1) / 1048576.0f;
            }
            if (DAT_004b1d0c || !pCf->push_group) shock_hosei = 5.0f; else shock_hosei = 0.5f;
            shock_value = (int)(spd_z * shock_hosei * (250000.0f - shock_value * shock_value) / 250000.0f +
                                (600.0f - shock_value) / 1200.0f * (spd_z * shock_hosei));
            if (!DAT_004b1d0c || !(DAT_004be564 & 0x800)) pCf->life_body -= (short)shock_value;
            if (spd_z >= 16.0f) {
                if (se_area_check(&pChar->mModel.mPos_x)) {
                    se_call(0x50a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                    if (DAT_004b1d0c) {
                        se_call(0x20a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                    } else {
                        se_call(0x30a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                    }
                }
                if (DAT_004b1d0c) {
                    if (!(DAT_004be564 & 0x800)) {
                        if (ABS(dir_y0) < 256) pCf->life_body -= (short)(DAT_0045b100[pCf->chariot_kind] / 16);
                    }
                    vib_set_small(&DAT_004bc400, 0, 10);
                    vib_set_large(&DAT_004bc400, 0, 90, 50, 20);
                } else if (!pCf->push_group) {
                    if (ABS(dir_y0) < 256) {
                        pCf->life_body -= (short)DAT_0045b100[pCf->chariot_kind];
                    } else if (ABS(dir_y0) < 512) {
                        pCf->life_body -= (short)(DAT_0045b100[pCf->chariot_kind] / 2);
                    }
                    if (ABS(((CTRL01_FREE *)pCf2->pPlayer->mpFree)->slide_spd_x) > 1.0f) {
                        cheer_cnt_add(&DAT_004fe920, -1, 0, -1, 64);
                        ((CTRL01_FREE *)pCf2->pPlayer->mpFree)->slide_spd_x = 0.0f;
                        ((CTRL01_FREE *)pCf2->pPlayer->mpFree)->slide_dir = 0;
                        ((CTRL01_FREE *)pCf2->pPlayer->mpFree)->slide_timer = -16;
                        pCf->life_body -= (short)(shock_value * 2);
                        if (pCf->life_body > 0) {
                            pCtrl->mSpd_z *= 0.9f;
                            pCf->push_group = 255;
                            pCf->push_timer = 0;
                        }
                        DAT_004b1d64 |= 1;
                    }
                } else {
                    if (ABS(dir_y0) < 256) {
                        pCf->life_body -= (short)(DAT_0045b100[pCf->chariot_kind] / 8);
                    } else if (ABS(dir_y0) < 512) {
                        pCf->life_body -= (short)(DAT_0045b100[pCf->chariot_kind] / 16);
                    }
                }
                if (pOm->mId != 37 && !(DAT_00552548 & 8) && !pCf2->race_abort_flg &&
                    pCf->pChar->mLife >= 0 && pCf->life_body <= 0) {
                    if (!pCf->push_group && !DAT_004b1d0c) DAT_004b1d64 |= 0x40;
                    parts_break(pCtrl);
                    parts_disp_change(&pCf->pOm->mModel, 1, 21);
                    pCtrl->mRno1 = 2;
                    if (DAT_004b1d0c) {
                        vib_set_small(&DAT_004bc400, 0, 10);
                        vib_set_large(&DAT_004bc400, 0, 90, 50, 20);
                        pCf2->race_abort_flg = 1;
                        pCf->pChar->mMuteki_flag = -1;
                    } else {
                        damage_start((classEMNPC_CORE *)pCf->pChar, 15, 0);
                        pCf->pChar->mLife = -1;
                    }
                    if (se_area_check(&pChar->mModel.mPos_x)) se_call(0x90a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                    return;
                }
            }
            if (ABS(dir_y0) < 1024) pCtrl->mModel.mDir_y += (short)(dir_y0 * ((int)pCtrl->mSpd_z + 2) / 2048);
            if (DAT_004b1d0c && pCtrl->mSpd_z > 0.0f) {
                if (pCtrl->mSpd_z > 8.0f) {
                    vib_set_small(&DAT_004bc400, 0, 10);
                    vib_set_large(&DAT_004bc400, 0, 0, 0, 1);
                } else {
                    vib_set_small(&DAT_004bc400, 0, 6);
                    vib_set_large(&DAT_004bc400, 0, 0, 0, 1);
                }
            }
            if (se_area_check(&pChar->mModel.mPos_x)) se_call(0xd0a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
        }
        pCtrl->mModel.mPos_x = pOm->mModel.mPos_x;
        pCtrl->mModel.mPos_z = pOm->mModel.mPos_z;
    }
    if (pCf->o_vs_s_muteki_timer) pCf->o_vs_s_muteki_timer--;

    if ((pOm->mAdj_obj.mAdj_flag | pOm->mAdj_obj.mAdj_flag_old) & 8) {
        classOM * pTarget_om;
        classCTRL * pTc;
        CTRL01_FREE * pTf;
        classEMNPC_EX * pTe;
        sceVu0FVECTOR vec;

        pTarget_om = (classOM *)pOm->mAdj_obj.mpOm_adr;
        if (pTarget_om) {
            if (pTarget_om->mId == 67 || pTarget_om->mId == 11 || pTarget_om->mId == 37) {
                pTc = ((OM0A_FREE *)pTarget_om->mpFree)->pParent;
                if (pTc) {
                    pTf = (CTRL01_FREE *)pTc->mpFree;
                    pCf->push_timer = 60;
                    pTf->push_group = pCf->pChar->mGroup;
                    if (ABS(pCf->slide_spd_x) > 1.0f) {
                        if (ABS(pTf->slide_spd_xx) < 1.0f) {
                            pTf->slide_spd_xx += pCf->slide_spd_x * DAT_0045b110[pCf->chariot_kind];
                            pTf->slide_spd_x = 0.0f;
                            pTf->slide_dir = 0;
                            pTf->slide_timer = -16;
                            pTf->attacked_timer = 30;
                            pTc->mSpd_z *= 0.8f;
                            if (pTarget_om->mId != 37 && pTarget_om->mLife >= 0) Em06_damage_set((classEMNPC_EX *)pTf->pChar, 0);
                            pCf->pChar->mSpd_x = 0.0f;
                            pCf->spd_adj_x = 0.0f;
                            pCf->slide_spd_x *= -0.5f;
                            pCf->slide_dir = -pCf->slide_dir;
                            cheer_cnt_add(&DAT_004fe920, -1, 0, -1, 64);
                        }
                    } else if (ABS(pCf->slide_spd_xx) < 1.0f) {
                        sceVu0SubVector(vec, &pCtrl->mModel.mPos_x, &pTarget_om->mModel.mPos_x);
                        pCf->slide_spd_xx = vec[0] / 50.0f;
                        pCf->slide_spd_x = 0.0f;
                        pCf->attacked_timer = 6;
                        pCf->slide_dir = 0;
                        pCf->slide_timer = -16;
                        if (se_area_check(&pChar->mModel.mPos_x)) se_call(0x80a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                    }
                }
            }
            if (pTarget_om->mId == 60) pCtrl->mSpd_z *= 0.6f;
        }
    } else if (pCf->push_timer > 0) {
        pCf->push_timer--;
    } else {
        pCf->push_group = 255;
    }

    pCf->spd_max_z = DAT_0045b0c0[pCf->chariot_kind] * DAT_0045af70[pCf->chariot_kind][pCf->level];
    if (pCtrl->mSpd_z > 0.0f) {
        if (pCf->foot_sound_cnt <= 0) {
            d0 = (int)pCtrl->mSpd_z;
            if (d0 > 30) d0 = 30;
            pCf->foot_sound_cnt = 55 - d0;
            if (DAT_004b1d0c) {
                se_call(0x40a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
            } else {
                se_call(0xf0a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
            }
        }
        pCf->foot_sound_cnt--;
        if (!pCf->wheel_sound_cnt) {
            pCf->wheel_sound_cnt = 15;
            if (se_area_check(&pChar->mModel.mPos_x)) {
                if (DAT_004b1d0c) {
                    if (pCf->wheel_sound_tgl) {
                        se_call(0xa0a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                    } else {
                        se_call(0xb0a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                    }
                } else if (pCf->wheel_sound_tgl) {
                    se_call(0x100a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                } else {
                    se_call(0x110a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                }
            }
            pCf->wheel_sound_tgl ^= 1;
        }
        if (DAT_004b1d0c) {
            pCf->vib_body_cnt++;
            if (pCf->vib_body_cnt > 32) {
                vib_set_small(&DAT_004bc400, 0, 1);
                vib_set_large(&DAT_004bc400, 0, 50, 70, 14);
                pCf->vib_body_cnt = 0;
            }
        } else if (!pCf->wheel_sound_cnt) {
            pCf->wheel_sound_cnt = 12;
        }
        pCf->wheel_sound_cnt--;
    }

    if ((pHit = get_hit_work_adr(&pOm->mHit, 0)) && (pHit->damage_attr & 0x8000000000000000)) {
        float damage_rate;
        sceVu0FVECTOR pos;

        if (DAT_004ea14a) {
            if (pCf->life_r <= 0) {
                sceVu0CopyVector(pos, pOm->mModel.mpWmat[4][3]);
            } else {
                sceVu0CopyVector(pos, pOm->mModel.mpWmat[4][3]);
                pos[1] += 42.0f;
                add_wheel_ofs(pos, pOm->mModel.mDir_y);
            }
            if (pCtrl->mSpd_z > 1.0f) Set_hit_chariot_particle(pos, pCtrl->mModel.mDir_y + 2048);
        }
        if (pOm->mId == 67) {
            damage_rate = DAT_0045b130[DAT_004be304] / 2.0f;
        } else {
            damage_rate = 0.125f;
            if (pHit->pDamage_work->mId == 67) damage_rate = 0.25f;
            if (pHit->pDamage_work->mId == 37) damage_rate = 0.25f;
        }
        if (pOm->mId != 37) {
            if (!DAT_004b1d0c || !(DAT_004be564 & 0x800)) {
                if (pCf->life_r > 0) {
                    if ((pCf->life_r -= (int)(pCtrl->mSpd_z * damage_rate)) < 0) {
                        pCf->life_r = 0;
                        wheel_break_flg = 1;
                    }
                }
            }
        } else {
            if ((pCf->life_r -= (int)(pCtrl->mSpd_z * damage_rate) / 2) < pCf->life_max / 2) pCf->life_r = pCf->life_max / 2;
        }
        if (DAT_004ea14a) {
            if (se_area_check(&pChar->mModel.mPos_x)) se_call(0x50a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
        }
    }
    if ((pHit = get_hit_work_adr(&pOm->mHit, 1)) && (pHit->damage_attr & 0x8000000000000000)) {
        float damage_rate;
        sceVu0FVECTOR pos;

        if (DAT_004ea14a) {
            if (pCf->life_l <= 0) {
                sceVu0CopyVector(pos, pOm->mModel.mpWmat[5][3]);
            } else {
                sceVu0CopyVector(pos, pOm->mModel.mpWmat[5][3]);
                pos[1] += 42.0f;
                add_wheel_ofs(pos, pOm->mModel.mDir_y);
            }
            if (pCtrl->mSpd_z > 1.0f) Set_hit_chariot_particle(pos, pCtrl->mModel.mDir_y + 2048);
        }
        if (pOm->mId == 67) {
            damage_rate = DAT_0045b130[DAT_004be304] / 2.0f;
        } else {
            damage_rate = 0.125f;
            if (pHit->pDamage_work->mId == 67) damage_rate = 0.25f;
            if (pHit->pDamage_work->mId == 37) damage_rate = 0.25f;
        }
        if (pOm->mId != 37) {
            if (!DAT_004b1d0c || !(DAT_004be564 & 0x800)) {
                if (pCf->life_l > 0) {
                    if ((pCf->life_l -= (int)(pCtrl->mSpd_z * damage_rate)) < 0) {
                        pCf->life_l = 0;
                        wheel_break_flg = 1;
                    }
                }
            }
        } else {
            if ((pCf->life_l -= (int)(pCtrl->mSpd_z * damage_rate) / 2) < pCf->life_max / 2) pCf->life_l = pCf->life_max / 2;
        }
        if (!DAT_004ea14a) {
            if (se_area_check(&pChar->mModel.mPos_x)) se_call(0x50a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
        }
    }

    if (pCf->life_r == 0 || pCf->life_l == 0) {
        pCf->wheel_break_sound++;
        if (pCf->wheel_break_sound > 30) {
            if (se_area_check(&pChar->mModel.mPos_x)) se_call(0xd0a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
            pCf->wheel_break_sound = 0;
        }
    }
    if (DAT_004b1d0c) {
        if (--pCf->wheel_cure_timer) {
            pCf->wheel_cure_timer = 244;
            if (pCf->life_r < pCf->life_max / 3 && pCf->life_r > 0) pCf->life_r++;
            if (pCf->life_l < pCf->life_max / 3 && pCf->life_l > 0) pCf->life_l++;
        }
    }

    pCf->pNode = near_node_get_only(&DAT_00545210, &pChar->mModel.mPos_x);
    pCf->route_dist = near_dist_calc(&DAT_00545210, pCf->pNode, &pCtrl->mModel.mPos_x);
    pCf->straight_flg = 0;
    if (pCf->pNode) {
        bet_dist = near_node_dist_get(&DAT_00545210, pCf->pNode, &pChar->mModel.mPos_x);
        if (pCf->pNode->order_id == 0 && bet_dist < 15000.0f) pCf->straight_flg = 1;
        if (pCf->pNode->order_id == 19 && bet_dist > 1000.0f) pCf->straight_flg = 1;
        if (pCf->pNode->order_id == 20 && bet_dist < 15000.0f) pCf->straight_flg = 1;
        if (pCf->pNode->order_id == 39 && bet_dist > 1000.0f) pCf->straight_flg = 1;
    }
    ctrl01_mode_change_check(pCtrl);

    if (pChar && pCf2->wait_flg == 0) {
        unsigned int speed_up_flg;
        unsigned int speed_down_flg;
        int spd_id;
        int stamina_flag;
        float speed_c;
        float naiseki;
        OM0A_FREE * pOf;
        short dir;
        CTRL01_FREE * pTf;

        speed_up_flg = 0;
        speed_down_flg = 0;
        if (!(pCtrl->mCondition2 & 2)) {
            spd_id = 2; if (pCtrl->mSpd_z > 20.0f) spd_id = 0; else if (pCtrl->mSpd_z > 10.0f) spd_id = 1;
            spd_add = DAT_0045b0d0[pCf->chariot_kind] * DAT_0045af10[spd_id][pCf->level];
            if (pChar->mCondition & 8) speed_down_flg = 1;
            if (pChar->mCondition & 4) {
                if (pCf->life_r > 0 && pCf->life_l > 0 && pCf->stamina >= 4096) speed_up_flg = 1;
                if (Vu0_distance(&pChar->mModel.mPos_x, &pCf2->pPlayer->mModel.mPos_x) < 1500.0f) {
                    se_call(0x10a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                }
            }
            if (speed_down_flg) {
                if (se_area_check(&pChar->mModel.mPos_x)) se_call(0x20a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
            }
            if (speed_up_flg) {
                float spd = pCtrl->mSpd_z;
                if (spd < pCf->spd_max_z) {
                    if (spd + spd_add > pCf->spd_max_z) {
                        pCtrl->mSpd_z = spd + spd_add / 10.0f;
                        if (pCtrl->mSpd_z < pCf->spd_max_z) pCtrl->mSpd_z = pCf->spd_max_z;
                    } else {
                        pCtrl->mSpd_z = spd + spd_add;
                    }
                } else {
                    pCtrl->mSpd_z = spd + spd_add / 10.0f;
                }
                pCf->stamina -= 4096;
                pCf->spd_timer = 30;
            } else if (speed_down_flg) {
                pCtrl->mSpd_z -= 0.4f * DAT_0045b0d0[pCf->chariot_kind];
                if (pCtrl->mSpd_z < 0.0f) pCtrl->mSpd_z = 0.0f;
                pCf->spd_timer = 0;
            } else {
                stamina_flag = -1;
                if (pChar->mCondition & 2) {
                    if (pCf->stamina < 4096) {
                        if (pCtrl->mSpd_z < 5.0f) {
                            stamina_flag = 3;
                        } else if (pCtrl->mSpd_z < 10.0f) {
                            stamina_flag = 4;
                        }
                    }
                } else {
                    if (pCtrl->mSpd_z > pCf->spd_max_z) {
                        if ((pCtrl->mSpd_z -= 0.2f) < pCf->spd_max_z) pCtrl->mSpd_z = pCf->spd_max_z;
                    }
                    stamina_flag = (pCtrl->mSpd_z < 10.0f) ? 0 : (pCtrl->mSpd_z < 20.0f) ? 1 : 2;
                }
                if (stamina_flag >= 0) {
                    pCf->stamina += (DAT_004b0df0[pCf->chariot_kind] * DAT_0045b070[stamina_flag][pCf->level]) / 256;
                    if (pCf->stamina > pCf->stamina_max) pCf->stamina = pCf->stamina_max;
                }
                if (pCf->spd_timer) pCf->spd_timer--;
            }
            if (pChar->mCondition & 0x40) {
                spd_adj = pCtrl->mSpd_z / 5.0f;
                if (ABS(pCf->spd_adj_x += pCf->pChar->mSpd_x) > spd_adj) {
                    if (pCf->spd_adj_x > 0.0f) {
                        pCf->spd_adj_x = spd_adj;
                    } else {
                        pCf->spd_adj_x = -spd_adj;
                    }
                }
            } else if (!(pChar->mCondition & 2) || (pCf->stamina < 4096 && pCtrl->mSpd_z > 10.0f)) {
                if (pCf2->race_no != 5) {
                    if (pCtrl->mSpd_z > 4.0f && !pCf->spd_timer) {
                        pCtrl->mSpd_z -= 0.008f;
                        if (pCtrl->mSpd_z < 0.0f) pCtrl->mSpd_z = 0.0f;
                    }
                } else if (!pCf->spd_timer) {
                    pCtrl->mSpd_z -= 0.016f;
                    if (pCtrl->mSpd_z < 0.0f) pCtrl->mSpd_z = 0.0f;
                }
            }
            if (pChar->mCondition2 & 4) {
                pCtrl->mSpd_z -= 0.1f;
                if (pCtrl->mSpd_z < 0.0f) pCtrl->mSpd_z = 0.0f;
            }
            if (pCf->life_r <= 0) {
                pCtrl->mSpd_z *= 0.98f;
                if (pCtrl->mSpd_z < 0.0f) pCtrl->mSpd_z = 0.0f;
            }
            if (pCf->life_l <= 0) {
                pCtrl->mSpd_z *= 0.98f;
                if (pCtrl->mSpd_z < 0.0f) pCtrl->mSpd_z = 0.0f;
            }
            if ((pCf->life_r <= 0 || pCf->life_l <= 0) && pCtrl->mSpd_z < 0.1f && DAT_004b1d0c) pCf2->race_abort_flg = 1;

            if (pCf->slide_timer == -16) {
                naiseki = slide_naiseki(pCtrl->mModel.mDir_y, pOm->mModel.mpWmat[3]);
                naiseki = ABS(naiseki);
                naiseki = 1.0f - naiseki;
                speed_c = 2.0f * (pCtrl->mSpd_z / pCf->spd_max_z);
                if (speed_c > 1.0f) speed_c = 1.0f;
                if (pChar->mCondition & 0x10) {
                    pCf->slide_timer = 8;
                    pCf->slide_dir = -2.5 * speed_c * naiseki;
                    pCf->slide_spd_x /= 2.0f;
                    pCf->stamina -= 4096;
                    if (se_area_check(&pChar->mModel.mPos_x)) se_call(0x140a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                } else if (pChar->mCondition & 0x20) {
                    pCf->slide_timer = 8;
                    pCf->slide_dir = 2.5 * speed_c * naiseki;
                    pCf->slide_spd_x /= 2.0f;
                    pCf->stamina -= 4096;
                    if (se_area_check(&pChar->mModel.mPos_x)) se_call(0x140a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
                }
                if (pCf->stamina < 0) pCf->stamina = 0;
            } else {
                pCf->slide_timer--;
                if (pCf->slide_timer >= 0) {
                    pCf->slide_spd_x += (float)pCf->slide_dir;
                    pOf = (OM0A_FREE *)pOm->mpFree;
                    Set_sandsmoke(pOf->pos_wheel[0], 5);
                    Set_sandsmoke(pOf->pos_wheel[1], 5);
                }
            }

            if (DAT_004b1d0c) {
                if (!(DAT_00552548 & 8)) control_dir_set((classPLAYER *)pCf->pChar);
                if (pCf->pNode) {
                    dir = Dir_get(0.0f, 0.0f, pCf->pNode->dir_vec[0], pCf->pNode->dir_vec[2]);
                    if (!(DAT_00552548 & 8)) {
                        if ((short)Dir_ck(pCtrl->mModel.mDir_y, dir, 1720)) {
                            DAT_004b1d18++;
                            if (DAT_004b1d18 > 50) DAT_004b1d18 = 0;
                            if (DAT_004b1d18 < 30) Disp_moji_info_to_chariot(8);
                        } else {
                            DAT_004b1d18 = 0;
                        }
                    }
                }
                if (pCf->pRace_ctrl->mRno2 != 1) {
                    if (pCf2->race_no != 5) Ctrl01_run_record_line(pCtrl);
                    if (DAT_00552548 & 4) pCtrl->mSpd_z *= 0.996f;
                } else if (pCf->mode && (pTc2 = pCf->pTarget_ctrl)) {
                    pTf = (CTRL01_FREE *)pTc2->mpFree;
                    if (pTf->pChar->mLife > 0 && !speed_down_flg) {
                        if (pCf->total_dist < pTf->total_dist) {
                            float t = pTc2->mSpd_z;
                            float m = pCtrl->mSpd_z;
                            if (m < t) pCtrl->mSpd_z = m + (1.2f * t - m) / 10.0f;
                        } else {
                            float t = pTc2->mSpd_z;
                            float m = pCtrl->mSpd_z;
                            if (m > t && t > 10.0f) pTc2->mSpd_z = t + (1.2f * m - t) / 10.0f;
                        }
                    }
                }
            } else if (pCf->pRace_ctrl->mRno2 != 1) {
                Ctrl01_run_record_line(pCtrl);
                if (DAT_00552548 & 2) pCtrl->mSpd_z *= 0.996f;
            } else if (pCf->pNode) {
                Ctrl01_run_record_line(pCtrl);
            }
        }

        {
            float a = DAT_0045aff0[pCf->chariot_kind][0];
            if (ABS(pCtrl->mSpd_x) < a) {
                pCtrl->mSpd_x = 0.0f;
            } else if (*(int *)&pCtrl->mSpd_x > 0) {
                pCtrl->mSpd_x -= a;
            } else {
                pCtrl->mSpd_x += a;
            }
        }
        if (ABS(pCf->spd_adj_x) < 0.2f) {
            pCf->spd_adj_x = 0.0f;
        } else if (pCf->spd_adj_x > 0.0f) {
            pCf->spd_adj_x -= 0.2f;
        } else {
            pCf->spd_adj_x += 0.2f;
        }
        if (ABS(pCf->slide_spd_x) < 0.14f) {
            pCf->slide_spd_x = 0.0f;
        } else {
            pCf->slide_spd_x *= 0.97f;
        }
        if (ABS(pCf->slide_spd_xx) < 0.14f) {
            pCf->slide_spd_xx = 0.0f;
        } else {
            pCf->slide_spd_xx *= 0.97f;
        }
        if (pCtrl->mSpd_z > pCf->spd_max_z) pCtrl->mSpd_z = (pCtrl->mSpd_z + pCf->spd_max_z) / 2.0f;
        spd_z = pCtrl->mSpd_z;
        if (spd_z) {
            if (spd_z < 5.0f) {
                spd_z = 5.0f;
            } else if (spd_z < 10.0f) {
                spd_z = 10.0f;
            }
        }
        Pos_set(pCtrl, pCtrl->mSpd_x + pCf->spd_adj_x + pCf->slide_spd_x + pCf->slide_spd_xx, 0.0f,
                spd_z - ABS(pCf->spd_adj_x / 2.0f));
    }

    if (wheel_break_flg) se_call(0x70a0b00, 0, &pChar->mModel.mPos_x, 0, 0, 0);
    pCf->pGet_wep = 0;
    if (DAT_004b1d0c) {
        float wep_dist0;
        float wep_dist1;

        wep_dist0 = 300.0f;
        for (pList = DAT_004e69f0; pList; pList = pList->pNext) {
            Vu0CopyVectorMoveW(pos0, &pCf->pChar->mModel.mPos_x);
            pos0[1] = 0.0f;
            pWep = (classWEAPON *)pList->pObj;
            if (!(pWep->mBe_flag & 8)) {
                switch (pWep->mParent_jnt_status) {
                case 2:
                    if (pWep->mpParent && !pWep->mParent_wep_no && pWep->mpParent->mGroup == 2 && pWep->mpParent->mId == 244) break;
                    continue;
                case 0:
                    break;
                default:
                    continue;
                }
                Vu0CopyVectorMoveW(pos1, &pWep->mModel.mPos_x);
                pos1[1] = 0.0f;
                wep_dist1 = Vu0_distance(pos0, pos1);
                if (wep_dist1 < wep_dist0) {
                    pCf->pGet_wep = pWep;
                    wep_dist0 = wep_dist1;
                }
            }
        }
    }
    if (pChar) {
        pChar->mSpd_z = pCtrl->mSpd_z;
        pChar->mObj_adj_flag = pOm->mObj_adj_flag;
        pChar->mScr_adj_flag = pOm->mScr_adj_flag;
    }
    Vu0_make_matrix_Y(mat, pCtrl->mModel.mDir_y);
    for (int i = 0; i < 2; i++) {
        pEm = pCf->pEm[i];
        if (pEm) {
            pEm->mSpd_x = pCtrl->mSpd_x;
            pEm->mSpd_y = pCf->slide_spd_x;
            pEm->mSpd_z = pCtrl->mSpd_z;
            if (pOm->mScr_adj_flag < 0) {
                if (!pEm->mFree0) {
                    pEm->mFree1 = attr;
                } else if ((!(pEm->mFree0 & 1) && dir_y0 < 0) || ((pEm->mFree0 & 1) && dir_y0 > 0)) {
                    if ((attr & 0xf) > 1) pEm->mFree1 = (attr & 0xf0) | 1;
                    else pEm->mFree1 = 0;
                } else {
                    pEm->mFree1 = attr;
                }
            } else {
                pEm->mFree1 = 0;
            }
        }
    }
    sceVu0CopyVector(&pOm->mModel.mPos_x, &pCtrl->mModel.mPos_x);
    {
        float sx = ABS(pCtrl->mSpd_x);
        float r = (float)(rand_get() & 0xff);
        pOm->mModel.mPos_y += r * (pCtrl->mSpd_z + sx) / 2048.0f;
    }
    pOm->mModel.mDir_y = pCtrl->mModel.mDir_y;
    pOm->mSpd_x = pCtrl->mSpd_x;
    pOm->mSpd_z = spd_z;
}

#pragma always_inline reset

#endif
