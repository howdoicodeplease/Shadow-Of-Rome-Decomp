// Recovered from om0a.cpp: Om0a_jnt_calc at 0x293900, 5800 bytes.
// om0a; pos_now[3] clamp written with the sin_s/cos_s short-param inlines and no _sh148 local (fixes the last FP colouring)

// Recovered from om0a.cpp: Om0a_jnt_calc at 0x293900, 5800 bytes.

#ifndef RECOVERED_OM0A_JNT_CALC_CPP
#define RECOVERED_OM0A_JNT_CALC_CPP

#include "include/vu0.h"

#define ABS(x) (((x) < 0) ? -(x) : (x))

class ACT_ATR_PARAM;
class ADJ_OBJ_WORK;
class ADJ_SCR_FORM_WORK;
class ADJ_SCR_PRIM;
class HIT_WORK;
class ITEM_CARRY_INFO;
class LOCKON_WORK;
class MD_PARTS_WORK;
class MOD_HEAD;
class QWORD;
class RACE_ROUTE_NODE;
class WEP_ATTACK_PARAM_INIT_TBL;
class WEP_MOTION_ID_TBL;
class _JNT_WK;
class classADJ_OBJ;
class classADJ_SCR;
class classADJ_SCR_CYLINDER;
class classADJ_SCR_LINE;
class classADJ_SCR_MAN;
class classCHAIN;
class classCHARACTER;
class classCTRL;
class classEFFECT;
class classEMNPC_CORE;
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
// class _JNT_WK, DWARF record 0x1965b
class _JNT_WK {
public:
    float L_m[3][4];
    float Pos_x;
    float Pos_y;
    float Pos_z;
    float Pos_w;
    float Inv_mat[4][4];
    float Hokan_mat[4][4];
    short Dir_x;
    short Dir_y;
    short Dir_z;
    short Dir_w;
    float Rot_z;
    unsigned char _pad3_4[4];
    float ((*pOya_mat)[4])[4];
    unsigned char Be_flg;
    unsigned char nOya;
    unsigned short Attr;
    unsigned char _pad4_8[8];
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
    unsigned char _pad5_4[4];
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
    unsigned char _pad7_8[8];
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
    unsigned char _pad8_12[12];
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
    unsigned char _pad9_12[12];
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
    unsigned char _pad10_16[16];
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
    unsigned char _pad13_2[2];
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
    unsigned char _pad14_12[12];
    float mSlip_mat[4][4];
};
// class classOBJ_MODEL, DWARF record 0x605278
class classOBJ_MODEL : public classWORK_CORE {
public:
    MOD_HEAD *mpLoad_model;
    unsigned char _pad6_12[12];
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
    unsigned char _pad11_8[8];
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
    unsigned char _pad12_12[12];
    classADJ_OBJ mAdj_obj;
    float mHeight;
    short mWeight;
    short mMomentum;
    unsigned char _pad15_8[8];
    float mBefore_adj_pos[4];
    unsigned int mEfc_flag;
    unsigned char *mpEfc_data_buff;
    int mCheck_result;
    unsigned char _pad16_4[4];
    float mGnd_pos[4];
    float mGnd_pos_old[4];
    float mGnd_norm[4];
    classADJ_SCR_MAN *mpGnd_manager;
    float (*mpCheck_pos)[4];
    float *mpCheck_ofs_y;
    unsigned int mGnd_manage_status;
    short mGnd_manage_time;
    short mGnd_manage_timer;
    unsigned char _pad17_12[12];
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
    unsigned char _pad18_3[3];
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
    unsigned char _pad19_8[8];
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
    unsigned char _pad22_8[8];
    float mModel_pos0[4];
    float mModel_pos1[4];
    float mModel_pos_old0[4];
    float mModel_pos_old1[4];
    float mLen;
    ADJ_SCR_PRIM *mpCurrent_prim;
    unsigned char _pad23_8[8];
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
    unsigned char _pad20_2[2];
    classOBJ_MODEL *mpParent;
    float mInit_pos[4];
    short mInit_dir[3];
    short mSecall_check;
    unsigned char _pad21_8[8];
    classADJ_SCR_CYLINDER mAdj_scr;
    classHIT mHit;
    classLOCKON mLockon;
    unsigned long mAttribute;
    unsigned char mChar_group;
    unsigned char mHit_enable_char_group;
    unsigned char mTarget_char_group;
    unsigned char mWep_guard_enable_flag;
    unsigned char _pad24_4[4];
    unsigned long mDamage_attr;
    unsigned long mDamage_ex_attr;
    unsigned short mDamage_dir;
    unsigned short mOil_result;
    unsigned short mHoney_result;
    unsigned char mCut_result;
    unsigned char mHit_stop_result;
    short mStun_result;
    unsigned char _pad25_2[2];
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
    unsigned char _pad26_1[1];
    int mHold_scr_adj_flag;
    unsigned char _pad27_12[12];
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
    unsigned char _pad28_1[1];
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
    unsigned char _pad29_4[4];
    unsigned long mAux_control_condition_backup;
    unsigned long mAux_control_condition_old_backup;
    float mAux_control_spd_y_backup;
    float mAux_control_spd_z_backup;
    unsigned int (*mAux_control_func)(classCHARACTER *);
    classOBJ_MODEL *mpAux_control;
    ACT_ATR_PARAM *mAct_atr_param;
    unsigned char _pad30_4[4];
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
    unsigned char _pad31_2[2];
    void *mpBody_effect_tbl;
    short mRolling_dir;
    signed char mAux_trans_flag;
    unsigned char mUpdate_matrix_flag;
    unsigned char _pad32_8[8];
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
    unsigned char _pad33_1[1];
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
// class classADJ_SCR_LINE, DWARF record 0x6111c7
class classADJ_SCR_LINE : public classADJ_SCR {
public:
    unsigned char _pad36_8[8];
    float mPoint0[4];
    float mPoint1[4];
    float mOffset[4];
    signed char mPoint_type;
    unsigned char _pad37_15[15];
    float mLine_pos0[4];
    float mLine_pos1[4];
    float mLine_dist;
    unsigned char _pad38_12[12];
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
    unsigned char _pad34_2[2];
    unsigned int mModel_attribute;
    unsigned char _pad35_8[8];
    classADJ_SCR_LINE mAdj_line;
    void *mpProg_adr;
    void *mpAfter_prog_adr;
    void *mpQuit_prog_adr;
    void *mpFree;
    unsigned char _pad39_16[16];
    unsigned char mOm_free[32];
};


struct EFC_WORK {
    unsigned char _pad_0[47];
    unsigned char mWheel_lv;        // +0x2f
};

extern float DAT_004232f0[];
extern float DAT_004272f0[];
extern float DAT_00459c00[];
extern unsigned int DAT_004ec270;

#define SIN(d) DAT_004232f0[(d) & 0xfff]
#define COS(d) DAT_004232f0[((d) + 1024) & 0xfff]
static inline float cos_s(short d) { return DAT_004232f0[(d + 1024) & 0xfff]; }
static inline float sin_i(int d) { return DAT_004232f0[d & 0xfff]; }
static inline float sin_s(short d) { return DAT_004232f0[d & 0xfff]; }
#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" float sqrtf(float);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" void Vu0_make_matrix_Z(void *, short);
extern "C" void Vu0_make_matrix_XYZ_ntrans(void *, short *);
extern "C" void offset_set__12classADJ_SCRFfffi(classADJ_SCR *, float, float, float, int);
extern "C" void offset_set__12classADJ_OBJFfffi(classADJ_OBJ *, float, float, float, int);
extern "C" int Obj_adjust(classADJ_OBJ *, int);
extern "C" int wall_adj(classADJ_SCR_CYLINDER *, int);
extern "C" int adj_info_get__12classADJ_SCRFi(classADJ_SCR *, int);
extern "C" int floor_check_pos__17classADJ_SCR_LINEFPfPf(classADJ_SCR_LINE *, float *, float *);
extern "C" int Dir_diff_get(int, int);
extern "C" float FUN_0011f840(float, float);
extern "C" float Vu0_vector_length(float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_value_get(int);

void Om0a_jnt_calc(classOM *pOm)
{
    float pos_now[10][4];
    float pos_old[10][4];
    float (*pWmat)[4];
    float (*pWmat_p)[4];
    sceVu0FMATRIX mat;
    sceVu0FVECTOR sub;
    sceVu0FVECTOR norm;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR spring_pos;
    sceVu0FVECTOR vec0;
    sceVu0FVECTOR vec1;
    sceVu0FVECTOR vec2;
    sceVu0FVECTOR vec3;
    _JNT_WK *pJnt;
    float height_scr;
    float height_cha;
    float height_r;
    float height_l;
    float spd_max;
    float spd_add;
    float len;
    int count0;
    int count1;
    short ang_y0;
    short ang_y1;
    short ang_y2;
    short dir_diff;
    signed char ground_flag[10];
    OM0A_FREE *pOf;
    CTRL01_FREE *pCf;

    pOf = (OM0A_FREE *)pOm->mpFree;
    pCf = (CTRL01_FREE *)pOf->pParent->mpFree;
    if (!(pOf->pParent->mCondition2 & 8)) {
        sceVu0SubVector(sub, pOm->mModel.mpWmat[2][3], pOm->mModel.mpWmat[0][3]);
        Vu0_make_matrix_Y(mat, -pOm->mModel.mDir_y);
        sceVu0MulMatrix((float (*)[4])sub, mat, (float (*)[4])sub);
        offset_set__12classADJ_SCRFfffi(&pOm->mAdj_scr, sub[0], 0.0f, sub[2], 0);
        {
            offset_set__12classADJ_OBJFfffi(&pOm->mAdj_obj, sub[0], -90.0f, sub[2], 0);
        }
        {
            sceVu0SubVector(sub, pOm->mModel.mpWmat[3][3], pOm->mModel.mpWmat[0][3]);
        }
        Vu0_make_matrix_Y(mat, -pOm->mModel.mDir_y);
        {
            sceVu0MulMatrix((float (*)[4])sub, mat, (float (*)[4])sub);
        }
        offset_set__12classADJ_SCRFfffi(&pOm->mAdj_scr, sub[0], 0.0f, sub[2], 1);
        offset_set__12classADJ_OBJFfffi(&pOm->mAdj_obj, sub[0], -90.0f, sub[2], 1);
        pOm->mObj_adj_flag = Obj_adjust(&pOm->mAdj_obj, 0);
    } else {
        pOm->mObj_adj_flag = 0;
    }
    sceVu0CopyVector(pos, &pOm->mModel.mPos_x);
    if ((pOm->mScr_adj_flag = wall_adj(&pOm->mAdj_scr, 0)) != 0) {
        if (pOm->mSpd_z > 10.0f && !pOm->mTimer0) {
            pOm->mTimer0 = 30;
            pOf->spd[3][1] += pOm->mSpd_z / 3.0f;
        }
    }
    if (!adj_info_get__12classADJ_SCRFi(&pOm->mAdj_scr, 0) && adj_info_get__12classADJ_SCRFi(&pOm->mAdj_scr, 1)) {
        sceVu0SubVector(sub, &pOm->mModel.mPos_x, pos);
        sceVu0AddVector(pOm->mModel.mpWmat[3][3], pOm->mModel.mpWmat[3][3], sub);
        sceVu0CopyVector(&pOm->mModel.mPos_x, pos);
        sceVu0AddVector(&pOm->mModel.mOld_x, &pOm->mModel.mOld_x, sub);
        pOm->mScr_adj_flag &= 0x7fffffff;
    }
    if (pOm->mTimer0) pOm->mTimer0--;
    Vu0_make_matrix_XYZ_ntrans(pOm->mModel.mDir_mat, &pOm->mModel.mDir_x);
    pOm->mModel.mPos_w = 1.0f;
    pOm->mModel.mAttribute |= 0x40;
    for (count0 = 2; count0 < 4; count0++) {
        pWmat = pOm->mModel.mpWmat[count0];
        Vu0CopyVectorMove(pos_old[count0], pWmat[3]);
    }
    for (count0 = 0; count0 < 2; count0++) {
        pJnt = &pOm->mModel.mpJnt[count0];
        pWmat = pOm->mModel.mpWmat[count0];
        sceVu0MulMatrix(pWmat, *pJnt->pOya_mat, pJnt->L_m);
        Vu0CopyVectorMove(pos_now[count0], pWmat[3]);
    }

    pOf->rad_wheel_r[0] = (pOf->rad_wheel_r[0] + Vu0FloatToInt(10.0f * pOm->mSpd_z)) & 0xfff;
    pOf->rad_wheel_r[1] = ((pCf->life_max - pCf->life_r) << 8) / pCf->life_max;
    pOf->rad_wheel_l[0] = (pOf->rad_wheel_r[0] + 1024) & 0xfff;
    pOf->rad_wheel_l[1] = ((pCf->life_max - pCf->life_l) << 8) / pCf->life_max;
    vec3[0] = 45.0f * sin_s(pOf->rad_wheel_r[1]);
    vec3[1] = 0.0f;
    vec3[2] = 0.0f;
    vec3[3] = 0.0f;
    sceVu0ApplyMatrix(vec3, pOm->mModel.mpWmat[4], vec3);
    vec0[0] = pOm->mModel.mpWmat[4][3][0] - vec3[0];
    vec0[2] = pOm->mModel.mpWmat[4][3][2] - vec3[2];
    vec0[3] = 0.0f;
    if (pCf->life_r > 0) {
        vec0[1] = 45.0f * (1.0f - ABS(sin_s(pOf->rad_wheel_r[0]) * sin_s(pOf->rad_wheel_r[1])));
    } else {
        vec0[1] = 0.0f;
    }
    vec3[0] = 45.0f * sin_s(pOf->rad_wheel_l[1]);
    vec3[1] = 0.0f;
    vec3[2] = 0.0f;
    height_r = vec0[1];
    vec3[3] = 0.0f;
    sceVu0ApplyMatrix(vec3, pOm->mModel.mpWmat[5], vec3);
    vec1[0] = pOm->mModel.mpWmat[5][3][0] + vec3[0];
    vec1[2] = pOm->mModel.mpWmat[5][3][2] + vec3[2];
    vec1[3] = 0.0f;
    if (pCf->life_l > 0) {
        vec1[1] = 45.0f * (1.0f - ABS(sin_s(pOf->rad_wheel_l[0]) * sin_s(pOf->rad_wheel_l[1])));
    } else {
        vec1[1] = 0.0f;
    }
    height_l = vec1[1];

    dir_diff = Dir_diff_get(pOm->mModel.mDir_y, pOm->mDir_y_old);
    if (pCf->life_r > 0 && pCf->life_l > 0 &&
        ((!(pOf->centrifugal_spd < 0.0f) && dir_diff < 0) || (pOf->centrifugal_spd <= 0.0f && dir_diff > 0))) {
        if (pOm->mSpd_z < 15.0f) {
            spd_max = 0.0f;
        } else {
            spd_max = pOm->mSpd_z - 15.0f;
            if (spd_max > 13.0f) spd_max = 13.0f;
        }
        if (dir_diff < 0) {
            if ((pOf->centrifugal_spd += 0.004f * spd_max) > spd_max) pOf->centrifugal_spd = spd_max;
        } else {
            if ((pOf->centrifugal_spd -= 0.004f * spd_max) < -spd_max) pOf->centrifugal_spd = -spd_max;
        }
    } else {
        if (ABS(dir_diff) > 1) {
            spd_add = 0.1f;
        } else {
            spd_add = 0.6f;
        }
        if (pOf->centrifugal_spd > 0.0f) {
            if ((pOf->centrifugal_spd -= spd_add) < 0.0f) pOf->centrifugal_spd = 0.0f;
        } else {
            if ((pOf->centrifugal_spd += spd_add) > 0.0f) pOf->centrifugal_spd = 0.0f;
        }
    }
    pOf->dir_diff_old = dir_diff;

    if (pCf->life_r > 0 && pCf->life_l > 0) {
        if (pOf->centrifugal_spd > 0.0f) {
            if (pOm->mSpd_z > 15.0f) vec1[1] += pOf->centrifugal_spd * (pOm->mSpd_z - 15.0f) / 2.0f;
        } else {
            if (pOm->mSpd_z > 15.0f) vec0[1] -= pOf->centrifugal_spd * (pOm->mSpd_z - 15.0f) / 2.0f;
        }
    }

    if (pOm->mFree1) {
        if (floor_check_pos__17classADJ_SCR_LINEFPfPf(&pOm->mAdj_line, vec0, &height_scr)) {
            if (vec0[1] < height_scr) vec0[1] = height_scr;
            if (vec0[1] > height_scr + 120.0f) vec0[1] = 120.0f + height_scr;
        } else {
            vec0[1] = 0.0f;
        }
        if (floor_check_pos__17classADJ_SCR_LINEFPfPf(&pOm->mAdj_line, vec1, &height_scr)) {
            if (vec1[1] < height_scr) vec1[1] = height_scr;
            if (vec1[1] > 120.0f + height_scr) vec1[1] = 120.0f + height_scr;
        } else {
            vec1[1] = 0.0f;
        }
    } else {
        if (vec0[1] < 0.0f) vec0[1] = 0.0f;
        if (vec0[1] > 120.0f) vec0[1] = 120.0f;
        if (vec1[1] < 0.0f) vec1[1] = 0.0f;
        if (vec1[1] > 120.0f) vec1[1] = 120.0f;
    }

    if (pOf->centrifugal_spd == 0.0f) {
        if (pCf->life_r > 0 && pCf->life_l > 0) {
            if (vec0[1] < vec1[1]) {
                vec2[1] = vec0[1] - 45.0f;
            } else {
                vec2[1] = vec1[1] - 45.0f;
            }
        } else if (pCf->life_r > 0) {
            vec2[1] = vec0[1] - 45.0f;
        } else if (pCf->life_l > 0) {
            vec2[1] = vec1[1] - 45.0f;
        } else {
            vec2[1] = 0.0f;
        }
    } else if (pOf->centrifugal_spd > 0.0f) {
        vec2[1] = vec0[1] - 45.0f;
    } else {
        vec2[1] = vec1[1] - 45.0f;
    }

    sceVu0SubVector(vec3, vec1, vec0);
    if (ABS(vec3[1]) > 2.0f) {
        pOf->rad_chariot[2] = (1024 - Vu0FloatToInt(651.8986f * FUN_0011f840(sqrtf(vec3[0] * vec3[0] + vec3[2] * vec3[2]), vec3[1]))) & 0xfff;
    } else {
        pOf->rad_chariot[2] = 0;
    }

    if (pCf->life_r > 0 && pCf->life_l > 0) {
        height_cha = 256.0f * DAT_004272f0[RAND() & 0x3f] * (pOm->mSpd_z + ABS(pOm->mSpd_x)) / 2048.0f +
                     70.0f * (1.0f + ABS(SIN(pOf->rad_chariot[2])));
    } else if (pCf->life_r > 0 || pCf->life_l > 0) {
        height_cha = 512.0f * DAT_004272f0[RAND() & 0x3f] * (pOm->mSpd_z + ABS(pOm->mSpd_x)) / 2048.0f +
                     (70.0f * (1.0f - ABS(SIN(pOf->rad_chariot[2]))) - 15.0f);
    } else {
        height_cha = 25.0f + 1024.0f * DAT_004272f0[RAND() & 0x3f] * (pOm->mSpd_z + ABS(pOm->mSpd_x)) / 2048.0f;
    }
    if (height_cha < 0.0f) height_cha = 0.0f;
    height_cha += vec2[1];

    for (count0 = 2; count0 < 4; count0++) {
        if (count0 == 2) {
            sceVu0AddVector(pos_now[(int)count0], pos_old[count0], pOf->spd[count0]);
        } else {
            pOf->spd[count0][1] += -3.6f;
            sceVu0AddVector(pos_now[count0], pos_old[count0], pOf->spd[count0]);
            pos_now[count0][1] -= -1.8f;
        }
    }
    for (count0 = 3; count0 < 3; count0++) {
        sceVu0SubVector(sub, pos_now[count0 - 1], pos_now[count0 - 2]);
        sceVu0Normalize(norm, sub);
        sceVu0ScaleVector(spring_pos, norm, DAT_00459c00[count0]);
        sceVu0AddVector(spring_pos, spring_pos, pos_now[count0 - 1]);
        sceVu0SubVector(spring_pos, spring_pos, pos_now[count0]);
        sceVu0ScaleVector(spring_pos, spring_pos, 0.15f);
        spring_pos[3] = 0.0f;
        sceVu0AddVector(pos_now[count0], pos_now[count0], spring_pos);
    }
    height_scr = 0.0f;
    for (count0 = 0; count0 < 3; count0++) {
        for (count1 = 2; count1 < 4; count1++) {
            sceVu0SubVector(sub, pos_now[count1], pos_now[count1 - 1]);
            sceVu0Normalize(norm, sub);
            len = Vu0_vector_length(sub) - DAT_00459c00[count1];
            if (count1 == 2) {
                sceVu0ScaleVector(sub, norm, len);
                sub[1] = 0.0f;
                sceVu0SubVector(pos_now[count1], pos_now[count1], sub);
            } else {
                sceVu0ScaleVector(sub, norm, 0.45f * len);
                sceVu0AddVector(pos_now[count1 - 1], pos_now[count1 - 1], sub);
                sceVu0ScaleVector(sub, norm, 0.55f * len);
                sceVu0SubVector(pos_now[count1], pos_now[count1], sub);
            }
            if (pOm->mFree1) {
                pos[0] = pos_now[count1][0];
                pos[1] = 100.0f + pos_now[count1][1];
                pos[2] = pos_now[count1][2];
                pos[3] = 1.0f;
                if (!floor_check_pos__17classADJ_SCR_LINEFPfPf(&pOm->mAdj_line, pos, &height_scr)) height_scr = 0.0f;
            }
            if (count1 == 2) {
                pos_now[count1][1] = 60.0f + height_scr;
            } else {
                len = height_scr + height_cha;
                if (pos_now[count1][1] < len) {
                    if (!(pOf->spd[count1][1] <= -14.4f)) {
                        pos_now[count1][1] = len;
                    } else {
                        pos_now[count1][1] = len + -0.5f * pOf->spd[count1][1];
                    }
                }
                ang_y0 = Dir_value_get(Dir_get(pos_now[0][0], pos_now[0][2], pos_now[1][0], pos_now[1][2]));
                ang_y1 = Dir_value_get(Dir_get(pos_now[2][0], pos_now[2][2], pos_now[3][0], pos_now[3][2]));
                short dir_diff2;
                if (ABS(dir_diff2 = Dir_diff_get(ang_y0, ang_y1)) > 832) {
                    if (dir_diff2 > 0) {
                        dir_diff2 = (ang_y0 + 832) & 0xfff;
                    } else {
                        dir_diff2 = (ang_y0 + 3264) & 0xfff;
                    }
                    pos_now[3][0] = pos_now[2][0] + 130.0f * sin_s(dir_diff2);
                    pos_now[3][2] = pos_now[2][2] + 130.0f * cos_s(dir_diff2);
                }
            }
        }
    }

    for (count0 = 2; count0 < 4; count0++) {
        if (pOm->mFree1) {
            pos[0] = pos_now[count0][0];
            pos[1] = 100.0f + pos_now[count0][1];
            pos[2] = pos_now[count0][2];
            pos[3] = 1.0f;
            if (!floor_check_pos__17classADJ_SCR_LINEFPfPf(&pOm->mAdj_line, pos, &height_scr)) height_scr = 0.0f;
        }
        ground_flag[count0] = 0;
        if (ABS(pos_now[count0][1] - height_scr) < 3.0f + height_cha) {
            if (Vu0_vector_length(pOf->spd[count0]) < 9.0f) ground_flag[count0] = 1;
        }
        if (ground_flag[count0]) {
            pOf->spd[count0][0] = 0.0f;
            {
                pOf->spd[count0][1] = 0.0f;
            }
            pOf->spd[count0][2] = 0.0f;
        } else {
            sceVu0SubVector(sub, pos_now[count0], pos_old[count0]);
            sceVu0ScaleVector(pOf->spd[count0], sub, 0.9f);
        }
        pOf->spd[count0][3] = 0.0f;
    }

    for (count0 = 2; count0 < 4; count0++) {
        pJnt = &pOm->mModel.mpJnt[count0];
        pWmat_p = *pJnt->pOya_mat;
        pWmat = pOm->mModel.mpWmat[count0];
        Vu0CopyVectorMove(pWmat[3], pos_now[count0]);
        if (ground_flag[count0]) {
            pWmat[1][0] = 0.0f;
            pWmat[1][1] = 1.0f;
            pWmat[1][2] = 0.0f;
            pWmat[1][3] = 0.0f;
        } else {
            Vu0CopyVectorMove(pWmat[1], pWmat_p[1]);
        }
    }
    Vu0_make_matrix_Z(mat, pOf->rad_chariot[2]);
    sceVu0MulMatrix(pOm->mModel.mpWmat[3], pOm->mModel.mpWmat[3], mat);
    sceVu0CopyVector(pOf->spd_old, &pOm->mSpd_x);
    pOm->mEfc_flag &= ~3;
    if (pOm->mSpd_z > 0.0f) {
        sceVu0CopyVector(pOf->pos_wheel[0], vec0);
        sceVu0CopyVector(pOf->pos_wheel[1], vec1);
        pOf->pos_wheel[0][1] -= height_r;
        pOf->pos_wheel[1][1] -= height_l;
        if (!(pOf->centrifugal_spd < 0.0f)) pOm->mEfc_flag |= 1;
        if (pOf->centrifugal_spd <= 0.0f) pOm->mEfc_flag |= 2;
        if (pOm->mSpd_z < 5.0f) {
            ((EFC_WORK *)pOf->pEfc[0])->mWheel_lv = 0;
            ((EFC_WORK *)pOf->pEfc[1])->mWheel_lv = 0;
        } else if (pOm->mSpd_z < 15.0f) {
            ((EFC_WORK *)pOf->pEfc[0])->mWheel_lv = 1;
            ((EFC_WORK *)pOf->pEfc[1])->mWheel_lv = 1;
        } else {
            ((EFC_WORK *)pOf->pEfc[0])->mWheel_lv = 2;
            ((EFC_WORK *)pOf->pEfc[1])->mWheel_lv = 2;
        }
    }
}

#endif
