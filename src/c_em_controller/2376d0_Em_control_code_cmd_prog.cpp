// Recovered from c_em_controller.cpp: Em_control_code_cmd_prog at 0x2376d0, 14048 bytes.
// big10 clean C

// Em_control_code_cmd_prog  0x2376d0  (14048 bytes)  from c_em_controller.cpp

#ifndef RECOVERED_EM_CONTROL_CODE_CMD_PROG_CPP
#define RECOVERED_EM_CONTROL_CODE_CMD_PROG_CPP

#include "include/vu0.h"

class classCHARACTER;
class classENEMY_MAN;
class classENEMY_PLOT;
class classMOTION_SPLINE;
class classWORLD_MAP;
class classWORLD_ROUTE;
class classEMNPC_CORE;

class classWORK_CORE {
public:
    unsigned char m0;               // +0x00
    unsigned char mKind;            // +0x01
    unsigned char _pad_2[0x44 - 0x2];
    int mArea;                      // +0x44
    unsigned char _pad_48[8];
    sceVu0FVECTOR mFloor_pos;       // +0x50
    unsigned char _pad_60[0x30];
    sceVu0FVECTOR mPos;             // +0x90
};

class EMC_TASK_DESTINATION;
class EMC_TASK_PARAM;
class EMC_THREAD_WORK;
class EMPLOT_EMR_NODE_WORK;
class EMPLOT_INDICATE_AREA_WORK;
class LOCKON_PRESEARCH_WORK;
class WORK_INIT_TBL;
class classCHARACTER;
class classEM_CTRLCODE;
class classEM_SHARING;
class classOBJ_MODEL;
class classOM;
class classWEAPON;
class classWORK_CORE;

// class EMC_TASK_PARAM, DWARF record 0x2bf11e
class EMC_TASK_PARAM {
public:
    unsigned char mWait_type;
    unsigned char mWait_end_term_id;
    unsigned char mLockon_dst_id;
    signed char emc_reserved3[1];
    int mWait_end_term_arg;
    int mLockon_dst_arg0;
    int mLockon_dst_arg1;
    int mLockon_dst_arg2;
    unsigned char mMove_type;
    unsigned char mMove_dst_id;
    signed char emc_reserved4[2];
    int mMove_dst_arg0;
    int mMove_dst_arg1;
    int mMove_dst_arg2;
    unsigned char mTurn_type;
    signed char mTurn_spd_type;
    short mTurn_spd;
    unsigned char mTurn_dir_type;
    unsigned char mTurn_end_term_id;
    signed char emc_reserved5[2];
    int mTurn_end_term_arg0;
    int mTurn_end_term_arg1;
    int mTurn_end_term_arg2;
    unsigned char mAction_id;
    unsigned char mAction_type;
    signed char emc_reserved6[2];
    int mAction_type_arg0;
    int mAction_type_arg1;
    int mAction_type_arg2;
    signed char mAction_end_term_id;
    signed char emc_reserved7[3];
    int mAction_end_term_arg;
    int mMotion_id;
    int mMotion_attr;
    short mMotion_start_frame;
    short mMotion_hokan_frame;
    int mMotion_end_term_id;
    int mMotion_end_term_arg;
};
// class WORK_INIT_TBL, DWARF record 0x7092d1
class WORK_INIT_TBL {
public:
    signed char be_flag;
    unsigned char group;
    unsigned char id;
    unsigned char type;
    unsigned char kind;
    unsigned char set_no;
    unsigned char reserved[2];
    signed char free0;
    signed char free1;
    signed char free2;
    signed char free3;
    float pos_x;
    float pos_y;
    float pos_z;
    short dir_y;
    unsigned short reserved2;
};
// class EMC_WORK_INIT_TBL, DWARF record 0x705a43
class EMC_WORK_INIT_TBL {
public:
    WORK_INIT_TBL core;
    int ctrl_type;
    int ctrl_attr;
};
// class EMPLOT_INDICATE_AREA_WORK, DWARF record 0x50877
class EMPLOT_INDICATE_AREA_WORK {
public:
    signed char set_no;
    unsigned char id;
    unsigned char type;
    signed char reserved0;
    short ang;
    short indicate_dir;
    unsigned int attr;
    classCHARACTER *pChar;
    float pos[4];
    float rad[4];
    float mat[4][4];
};
// class EMC_THREAD_WORK, DWARF record 0x2bfee6
class EMC_THREAD_WORK {
public:
    signed char id;
    signed char resume_flag;
    signed char mask_flag;
    signed char reserved[1];
    signed char status;
    signed char read_depth;
    short sleep_timer;
    unsigned char *(pCode_top_adr[8]);
    unsigned char *(pRead_adr[8]);
    unsigned char *pSleep_adr;
    unsigned char *pResume_adr;
    unsigned int read_program_id[8];
    unsigned int thread_id[8];
    unsigned int data_no[8];
    unsigned char flow_no;
    unsigned char flow_step_rno0;
    unsigned char flow_step_rno1;
    unsigned char flow_step_rno2;
};
// class classEM_CTRLCODE, DWARF record 0x2bde29
class classEM_CTRLCODE {
public:
    void *mpReleation_adr;
    void *mpCmd_prog_adr;
    void *mpReg_read_prog_adr;
    void *mpReg_write_prog_adr;
    void *mpPreset_func_prog_adr;
    unsigned char *(mpEmc_code_adr[4]);
    EMC_THREAD_WORK mEmc_thread_work[8];
    EMC_THREAD_WORK *mpCurrent_thread;
    short mEmc_run_thread;
    unsigned char mEmc_test_flag;
    signed char mEmc_thread_chg_flag;
    unsigned char *mpEmc_suspend_delay_adr;
    int mEmc_suspend_delay_depth;
    int mEmc_result_reg;
    short mWatch_func_result_reg;
    short mFunc_result_reg;
    int mEmc_manage_work_num;
    classWORK_CORE *mpEmc_manage_work;
    int mFree_reg_i[16];
    short mTimer[2];
    short mTimer_add[2];
    int mTask_id;
    unsigned char mTask_rno0;
    unsigned char mTask_rno1;
    unsigned char mTask_rno2;
    unsigned char mTask_rno3;
    signed char mEmc_task_wait_flag;
    signed char mEmc_task_resume_break_flag;
    signed char mEmc_prog_break_flag;
    signed char mEmc_message_disable_flag;
    signed char mEmc_thread_chg_rsv_flag;
    signed char mEmc_rsv_thread;
    signed char mEmc_rsv_flow;
    signed char mEmc_rsv_set_flag;
};
// class LOCKON_PRESEARCH_WORK, DWARF record 0x2c96be
class LOCKON_PRESEARCH_WORK {
public:
    float dis;
    classOBJ_MODEL *pObj;
};
// class EMC_TASK_DESTINATION, DWARF record 0x2b9d29
class EMC_TASK_DESTINATION {
public:
    classOBJ_MODEL *pWork;
    classOBJ_MODEL *pWork_adr;
    short ang;
    signed char reserved[6];
};
// class classEM_CONTROLLER, DWARF record 0x2b0159
class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    signed char mCtrl_env_type;
    signed char mCtrl_env_chg_flag;
    signed char mWorld_ctrl_flag;
    signed char mController_move_flag;
    classWORK_CORE *mpCtrl_env_class;
    float mCtrl_env_spd;
    classEM_SHARING *mpSharing_class;
    float mSight_rad;
    float mHearing_rad;
    short mSight_ang_x;
    short mSight_ang_y;
    signed char mLost_mask_group_bit;
    signed char mCharacter_target_sight_flag;
    unsigned char _pad1_2[2];
    float mNear_dist_range;
    float mFar_dist_range;
    short mRot_spd_slow;
    short mRot_spd_fast;
    float mWep_get_dist;
    float mEscape_point_get_dist;
    short mEscape_point_except_ang;
    signed char mCharacter_target_sight_check_bit;
    signed char mAdj_pushed_flag;
    unsigned int mMeasure_sys_flag;
    short mController_timer;
    short mAng_measure;
    float mMove_dist;
    short mTarget_lost_time;
    short mTarget_lost_check_timer;
    signed char mTask_id_old;
    signed char mTask_action_id_old;
    signed char mTask_id_next;
    signed char mTask_action_id_next;
    unsigned char mTask_action_type_next;
    signed char emc_reserved6[3];
    int mTask_action_type_arg_next[3];
    signed char mAction_end_flag;
    signed char mSensor_status;
    signed char mProtect_target_group;
    signed char mTask_resume_flag;
    classWORK_CORE *mpCharacter_target;
    classWORK_CORE *mpSight_target;
    classWEAPON *mpWeapon_target;
    classWEAPON *mpCarry_target;
    void *mpDamage_target;
    void *mpTouch_target;
    unsigned char _pad2_12[12];
    float mDamage_pos_target[4];
    float mSound_target[4];
    classWORK_CORE *mpCall_target;
    classOM *mpOm_target;
    unsigned char _pad3_8[8];
    float mSys_req_pos[4];
    float mSys_req_stop_range;
    unsigned short mTarget_set_flag;
    unsigned short mTarget_detect_flag;
    unsigned short mTarget_lock_flag;
    unsigned short mTarget_lost_flag;
    signed char mCall_type;
    signed char mMessage_used_flag;
    signed char mAtck_type_reg;
    signed char mWep_hand_disable_flag;
    LOCKON_PRESEARCH_WORK mSight_char[32];
    signed char mSight_char_num;
    signed char mSight_char_search_flag;
    signed char mArrow_use_flag;
    signed char mBattle_entry_flag;
    unsigned char *mpArrow_action_list;
    unsigned char _pad4_8[8];
    float mInit_pos[4];
    short mInit_dir;
    short mInit_area_no;
    EMC_TASK_PARAM mTask_param[8];
    EMC_TASK_PARAM *mpCurrent_param;
    unsigned char _pad5_8[8];
    EMC_TASK_DESTINATION mTask_dst;
    short mTask_timer;
    signed char mTask_dst_id;
    signed char mTask_dst_type;
    int mTask_dst_area_no;
    float mTask_stop_dist;
    float mTask_stop_offset;
    float mTask_stop_range;
    float mTask_ratio;
    signed char mTask_stop_dist_type;
    signed char mTask_stop_reverse_flag;
    signed char mTask_dst_away_flag;
    signed char mDamage_reaction_end_flag;
    short mTask_move_adj_dir;
    signed char mMove_task_result;
    signed char mMove_task_continue_flag;
    EMPLOT_EMR_NODE_WORK *mpTask_dst_emr_node;
    EMPLOT_EMR_NODE_WORK *mpEmr_current_node;
    EMPLOT_INDICATE_AREA_WORK *mpIndicate;
    short mQuick_turn_dir;
    short mQuick_turn_dir_spd;
    signed char mEm_sys_call_no;
    signed char mEm_sys_call_reply;
    short mSuspicion_timer;
    short mSuspicion_timer_add;
    short mTask_wait_rot_spd;
    signed char mPl_ex_search_flag;
    signed char mPl_protect_flag;
    signed char mPl_protect_timer;
    signed char mTired_flag;
    short mWall_check_result;
    signed char mAttack_hit_flag;
    unsigned char mObstruct_check_mask_flag;
    unsigned long mCondition_trg;
    unsigned long mCondition2_trg;
    signed char mFire_away_flag;
    signed char emc_reserved7[3];
    unsigned char _pad6_12[12];
};


struct WEP_ID_TBL {
    short id;
    short val;
};

extern unsigned short DAT_004be2e8;
extern classWORK_CORE *DAT_004e6e60;
extern unsigned long DAT_00434570[];
extern WEP_ID_TBL DAT_00458bf0[];
extern int DAT_00526f20;
extern int DAT_00526f50;
extern int DAT_00556a10;
extern int DAT_004e7ce0;
extern EMC_WORK_INIT_TBL DAT_005201b0;
typedef int (*EMC_FUNC)(classEM_CONTROLLER *, int, int, int, int);
extern EMC_FUNC DAT_004b0d68[] __attribute__((section(".sdata")));
extern EMC_FUNC DAT_00458790[];

extern "C" int Emc_env_wep_attr_check(classEM_CONTROLLER *, int, signed long, int);
extern "C" unsigned char *read_adr_jump(classEM_CTRLCODE *, int);
extern "C" int Emc_env_target_wep_id_get(classWORK_CORE *, int);
extern "C" int world_route_area_get(classWORLD_MAP *, int, float *, int);
extern "C" int Emc_env_damage_id_get(classEM_CONTROLLER *);
extern "C" int sitatuki_enable_check(classEM_CONTROLLER *, int);
extern "C" int Emc_env_pos_get(classEM_CONTROLLER *, float *);
extern "C" int Emc_env_my_area_get(classEM_CONTROLLER *);
extern "C" int target_pos_get(classEM_CONTROLLER *, float *, int *, int);
extern "C" int route_dst_pos_calc(classWORLD_ROUTE *, float *, int, float *, int, float *);
extern "C" int Emc_env_obstruct_check(classEM_CONTROLLER *, int);
extern "C" int free_arg_get_int(classEM_CTRLCODE *);
extern "C" EMPLOT_INDICATE_AREA_WORK *indicate_area_check(classENEMY_PLOT *, float *, int);
extern "C" EMPLOT_INDICATE_AREA_WORK *FUN_00316c10(classENEMY_PLOT *, float *, int, int);
extern "C" int Emc_env_attack_wep_check(classEM_CONTROLLER *, int, int);
extern "C" classOBJ_MODEL *Emc_env_near_char_search(classEM_CONTROLLER *, int);
extern "C" int Pl_stealth_check(classOBJ_MODEL *);
extern "C" void pl_target_num_add(classENEMY_MAN *, int);
extern "C" void Emc_env_char_call(classEM_CONTROLLER *, int, int, float);
extern "C" void Emc_env_flush_call(classEM_CONTROLLER *);
extern "C" int Emc_env_battle_code_calc(classEM_CONTROLLER *);
extern "C" void thread_chg_reserve(classEM_CTRLCODE *, int, int);
extern "C" classCHARACTER *target_work_adr_get(classEM_CONTROLLER *, int);
extern "C" void Emc_env_direct_call(classEM_CONTROLLER *, classCHARACTER *, int);
extern "C" EMPLOT_INDICATE_AREA_WORK *free_indicate_area_get_opt(classENEMY_PLOT *, int, int, int);
extern "C" EMPLOT_INDICATE_AREA_WORK *free_indicate_area_get(classENEMY_PLOT *, int, int);
extern "C" void rel_indicate_area_clear(classENEMY_PLOT *, int, int, classCHARACTER *);
extern "C" int Emc_env_target_detect_set(classEM_CONTROLLER *, int);
extern "C" classOBJ_MODEL *Emc_env_sight_om_search(classEM_CONTROLLER *, int, unsigned long);
extern "C" classOBJ_MODEL *Emc_env_around_om_search(classEM_CONTROLLER *, float, int, unsigned long);
extern "C" classOBJ_MODEL *Emc_env_indicator_char_search(classEM_CONTROLLER *, int, int, short, int, unsigned long);
extern "C" classWEAPON *Emc_env_indicator_wep_search(classEM_CONTROLLER *, int, int, unsigned long, int, unsigned long);
extern "C" void target_unlock(classEM_CONTROLLER *, int);
extern "C" int target_work_check(classEM_CONTROLLER *);
extern "C" classOBJ_MODEL *Emc_env_sight_char_search(classEM_CONTROLLER *, int, int, unsigned long);
extern "C" classOBJ_MODEL *Emc_env_around_char_search(classEM_CONTROLLER *, float, int, int, unsigned long);
extern "C" classOBJ_MODEL *Emc_env_sight_act_char_search(classEM_CONTROLLER *, int, int);
extern "C" int Emc_env_sight_presearch(classEM_CONTROLLER *);
extern "C" classWEAPON *Emc_env_sight_wep_search(classEM_CONTROLLER *, unsigned long, int, unsigned long);
extern "C" classWEAPON *Emc_env_around_wep_search(classEM_CONTROLLER *, float, unsigned long, int, unsigned long);
extern "C" int Emc_env_sound_target_search(classEM_CONTROLLER *, float *);
extern "C" classWEAPON *Emc_env_sight_carry_wep_search(classEM_CONTROLLER *);
extern "C" classWEAPON *Emc_env_around_carry_wep_search(classEM_CONTROLLER *, float);
extern "C" int manage_flag_check(classENEMY_MAN *, classWORK_CORE *, int, unsigned int, int);
extern "C" classOBJ_MODEL *Emc_env_sight_lock_char_search(classEM_CONTROLLER *, int);
extern "C" classOBJ_MODEL *Emc_env_around_lock_char_search(classEM_CONTROLLER *, int, float);
extern "C" classOBJ_MODEL *Emc_env_sight_char_exact_search(classEM_CONTROLLER *, int);
extern "C" int Emc_env_dir_get(classEM_CONTROLLER *);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern "C" classWORK_CORE *model_work_set(classEM_CTRLCODE *, EMC_WORK_INIT_TBL *);
extern "C" classWORK_CORE *manage_model_entry(classEM_CTRLCODE *, int, classWORK_CORE *);
extern "C" int Emc_env_model_equip(classEM_CONTROLLER *, int, int, int, int, int, int);
extern "C" classWORK_CORE *manage_model_adr_get(classEM_CTRLCODE *, int);
extern "C" int Emc_env_model_erase(classWORK_CORE *);
extern "C" void thread_all_suspend(classEM_CTRLCODE *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);

static inline int Emc_read(classEM_CTRLCODE *p)
{
    return *(*(int **)(p->mpCurrent_thread->read_depth * 4 + (char *)p->mpCurrent_thread->pRead_adr))++;
}

static inline void work_pos_get(classWORK_CORE *pWork, float *pos, int *pArea)
{
    switch (pWork->mKind) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 8:
        sceVu0CopyVector(pos, pWork->mPos);
        if (pArea != 0) {
            *pArea = DAT_004be2e8;
        }
        break;
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x44:
    case 0x48:
        Vu0CopyVectorSched(pos, pWork->mFloor_pos);
        if (pArea != 0) {
            *pArea = pWork->mArea;
        }
        break;
    }
}


static inline void target_lock_set(classEM_CONTROLLER *pCtrl, int flag)
{
    pCtrl->mTarget_lock_flag |= flag;
    if (flag & 1) {
        if (pCtrl->mTarget_lock_flag & 1) {
            pCtrl->mTarget_lost_check_timer = pCtrl->mTarget_lost_time;
            pCtrl->mCharacter_target_sight_flag = 1;
        }
    }
}

#define TASK_SET(brk, id) \
    pEmc->mEmc_task_resume_break_flag = brk; \
    pEmc->mTask_id = id; \
    *(int *)&pEmc->mTask_rno0 = 0; \
    pEmc->mEmc_task_wait_flag = 1;

#define TARGET_FOUND(bit, field, ptr, lockchk) \
    if (ptr) { \
        pCtrl->mTarget_detect_flag |= bit; \
        if (d0 || !(lockchk & bit)) { \
            pCtrl->mTarget_set_flag |= bit; \
            pCtrl->field = ptr; \
            if (d0) { \
                pCtrl->mTarget_lock_flag |= bit; \
            } \
        } \
    }

int Em_control_code_cmd_prog(classEM_CTRLCODE *pEmc, unsigned int cmd)
{
    int end_status;
    int stop_flag;
    int d0;
    unsigned int not_flag;
    int d1;
    int d2;
    int d4;
    int d3;
    int d5;
    int d6;
    int d7;
    int ival0;
    int ival1;
    signed long ival64;
    signed long ival64_1;
    int correct_flag;
    unsigned int pack;
    classWEAPON *pWep;
    classOBJ_MODEL *pObj;
    classCHARACTER *pChr;
    classWORK_CORE *pWcore;
    EMC_TASK_PARAM *pParam;
    EMC_WORK_INIT_TBL *pMdlset;
    sceVu0FVECTOR vec;
    EMPLOT_INDICATE_AREA_WORK *pIndicator;
    classEM_CONTROLLER *pCtrl;
    sceVu0FVECTOR vec0;
    sceVu0FVECTOR vec1;
    sceVu0FMATRIX mat;

    end_status = 0;
    correct_flag = 0;
    pCtrl = (classEM_CONTROLLER *)pEmc->mpReleation_adr;
    pMdlset = &DAT_005201b0;
    pParam = &pCtrl->mTask_param[pCtrl->mpCurrent_thread->id];
    switch (cmd) {
    case 0:
    case 1:
        break;
    case 16:
        pack = Emc_read(pEmc);
        d2 = Emc_read(pEmc);
        d0 = pack & 0xffff;
        d1 = (pack >> 16) & 0xffff;
        d4 = Emc_read(pEmc);
        d3 = Emc_read(pEmc);
        ival64 = ((signed long)d2 << 32) | ((signed long)d4 & 0xffffffff);
        correct_flag = Emc_env_wep_attr_check(pCtrl, d0, ival64, d1);
        if (!(correct_flag ^ 0)) {
            read_adr_jump(pEmc, d3);
        }
        break;
    case 17:
        pack = Emc_read(pEmc);
        d0 = pack & 0xffff;
        d2 = Emc_read(pEmc);
        d3 = Emc_read(pEmc);
        d1 = (pack >> 16) & 0xffff;
        if (d2 == -1) {
            __typeof__(pCtrl->mpCtrl_env_class) _sh3 = pCtrl->mpCtrl_env_class;
            if (Emc_env_target_wep_id_get(_sh3, d1) == -1) correct_flag = 0; else correct_flag = 1;
            d4 = 0;
        } else {
            if (d2 == Emc_env_target_wep_id_get(pCtrl->mpCtrl_env_class, d1)) correct_flag = 1; else correct_flag = 0;
        }
        if (!(correct_flag ^ d0)) {
            read_adr_jump(pEmc, d3);
        }
        break;
    case 18:
        d0 = Emc_read(pEmc);
        not_flag = 0;
        d1 = Emc_read(pEmc);
        d3 = Emc_read(pEmc);
        ival0 = DAT_004be2e8;
        switch (d1) {
        case 0x1:
            if (pCtrl->mpCharacter_target) {
                work_pos_get(pCtrl->mpCharacter_target, vec, &ival0);
            } else {
                not_flag = 1;
            }
            break;
        case 0x2:
            if (pCtrl->mpWeapon_target) {
                work_pos_get((classWORK_CORE *)pCtrl->mpWeapon_target, vec, &ival0);
            } else {
                not_flag = 1;
            }
            break;
        case 0x4:
            if (pCtrl->mpDamage_target) {
                work_pos_get((classWORK_CORE *)pCtrl->mpDamage_target, vec, &ival0);
            } else {
                not_flag = 1;
            }
            break;
        case 0x8:
            if (pCtrl->mpTouch_target) {
                work_pos_get((classWORK_CORE *)pCtrl->mpTouch_target, vec, &ival0);
            } else {
                not_flag = 1;
            }
            break;
        case 0x10:
            sceVu0CopyVector(vec, pCtrl->mDamage_pos_target);
            break;
        case 0x20:
            sceVu0CopyVector(vec, pCtrl->mSound_target);
            break;
        case 0x40:
            if (pCtrl->mpCarry_target) {
                work_pos_get((classWORK_CORE *)pCtrl->mpCarry_target, vec, &ival0);
            } else {
                not_flag = 1;
            }
            break;
        case 0x100:
            if (pCtrl->mpSight_target) {
                work_pos_get(pCtrl->mpSight_target, vec, &ival0);
            } else {
                not_flag = 1;
            }
            break;
        case 0x200:
            if (pCtrl->mpOm_target) {
                __typeof__(pCtrl->mpOm_target) _sh13 = pCtrl->mpOm_target;
                work_pos_get((classWORK_CORE *)_sh13, vec, &ival0);
            } else {
                not_flag = 1;
            }
            break;
        }
        if (not_flag == 0) {
            if (world_route_area_get((classWORLD_MAP *)&DAT_00526f20, ival0, vec, 0) >= 0) {
                correct_flag = 1;
            }
        }
        correct_flag ^= d0;
        if (!correct_flag) {
            read_adr_jump(pEmc, d3);
        }
        break;
    case 19:
        d0 = Emc_read(pEmc);
        d1 = Emc_read(pEmc);
        if (d0 != Emc_env_damage_id_get(pCtrl)) {
            read_adr_jump(pEmc, d1);
        }
        break;
    case 20:
        d0 = Emc_read(pEmc);
        d1 = Emc_read(pEmc);
        if (pCtrl->mEm_sys_call_no != d0) {
            read_adr_jump(pEmc, d1);
        }
        break;
    case 21:
        d0 = Emc_read(pEmc);
        d1 = Emc_read(pEmc);
        d7 = Emc_env_target_wep_id_get(pCtrl->mpCtrl_env_class, d0);
        if (d7 == -1) {
            d2 = -1;
        } else if (DAT_00434570[d7] & 0x40000000) {
            d2 = 10;
        } else if (!(DAT_00434570[d7] & 0x0f000000)) {
            d2 = -1;
        } else {
            WEP_ID_TBL *pTbl;
            d2 = -1;
            for (pTbl = DAT_00458bf0; pTbl->id != -1; pTbl++) {
                if (pTbl->id == d7) {
                    d2 = pTbl->val;
                    break;
                }
            }
        }
        if (d2 == -1) {
            read_adr_jump(pEmc, d1);
        } else {
            pCtrl->mAtck_type_reg = d2;
        }
        break;
    case 22:
        d0 = Emc_read(pEmc);
        d1 = Emc_read(pEmc);
        d2 = Emc_read(pEmc);
        correct_flag = sitatuki_enable_check(pCtrl, d1);
        if (!(correct_flag ^ d0)) {
            read_adr_jump(pEmc, d2);
        }
        break;
    case 23:
        d0 = Emc_read(pEmc);
        d1 = Emc_read(pEmc);
        d2 = Emc_read(pEmc);
        d3 = Emc_read(pEmc);
        Emc_env_pos_get(pCtrl, vec0);
        ival0 = Emc_env_my_area_get(pCtrl);
        if (target_pos_get(pCtrl, vec1, &ival1, d1)) {
            if (d2 == 0) {
                if (route_dst_pos_calc((classWORLD_ROUTE *)&DAT_00526f50, vec, ival0, vec0, ival1, vec1) > 0) {
                    correct_flag = 1;
                }
            } else {
                pCtrl->mEmc_result_reg = 0;
                if (pCtrl->mpSharing_class && *((signed char *)pCtrl->mpSharing_class + 4)) {
                    pCtrl->mEmc_result_reg = 1;
                    if (route_dst_pos_calc((classWORLD_ROUTE *)&DAT_00526f50, vec, ival0, vec0, ival1, vec1) > 0) {
                        correct_flag = 1;
                    }
                }
            }
        }
        if (!(correct_flag ^ d0)) {
            read_adr_jump(pEmc, d3);
        }
        break;
    case 24:
    case 25:
        pack = Emc_read(pEmc);
        not_flag = pack & 0xffff;
        d4 = Emc_read(pEmc);
        d0 = (pack >> 16) & 0xffff;
        if (Emc_env_obstruct_check(pCtrl, d0)) {
            correct_flag = 1;
        } else {
            correct_flag = 0;
        }
        if (cmd == 25) {
            correct_flag ^= 1;
        }
        if (!(correct_flag ^ not_flag)) {
            read_adr_jump(pEmc, d4);
        }
        break;
    case 26:
        pack = Emc_read(pEmc);
        not_flag = pack & 0xffff;
        d1 = (pack >> 16) & 0xffff;
        d2 = Emc_read(pEmc);
        d4 = Emc_read(pEmc);
        d3 = Emc_read(pEmc);
        ival64 = ((signed long)d2 << 32) | ((signed long)d4 & 0xffffffff);
        if (pCtrl->mpCharacter_target) {
            switch (pCtrl->mpCharacter_target->mKind) {
            case 0:
            case 1:
            case 2:
                pWep = ((classWEAPON **)((char *)pCtrl->mpCharacter_target + 1308))[d1];
                if (pWep) {
                    if ((*(unsigned long *)((char *)pWep + 1256) & 0x3000000000000000) == ival64) {
                        correct_flag = 1;
                    }
                }
                break;
            }
        }
        if (!(correct_flag ^ not_flag)) {
            read_adr_jump(pEmc, d3);
        }
        break;
    case 27:
        pack = Emc_read(pEmc);
        not_flag = pack & 0xffff;
        d0 = (pack >> 16) & 0xffff;
        d1 = Emc_read(pEmc);
        d2 = free_arg_get_int(pEmc);
        d3 = free_arg_get_int(pEmc);
        d4 = Emc_read(pEmc);
        d5 = 0;
        switch (d0) {
        case 0:
            Emc_env_pos_get(pCtrl, vec);
            d5 = 1;
            break;
        case 1:
            if (target_pos_get(pCtrl, vec, &d6, d1)) {
                if (DAT_004be2e8 == d6 || d6 == -1) {
                    d5 = 1;
                }
            }
            break;
        case 2:
            if (DAT_004e6e60) {
                d5 = 1;
                sceVu0CopyVector(vec, DAT_004e6e60->mPos);
            }
            break;
        }
        if (d5) {
            if (d3 == -1) {
                if (indicate_area_check((classENEMY_PLOT *)&DAT_00556a10, vec, d2)) {
                    correct_flag = 1;
                }
            } else {
                if (FUN_00316c10((classENEMY_PLOT *)&DAT_00556a10, vec, d2, d3)) {
                    correct_flag = 1;
                }
            }
        }
        if (!(correct_flag ^ not_flag)) {
            read_adr_jump(pEmc, d4);
        }
        break;
    case 28:
        pack = Emc_read(pEmc);
        d0 = pack & 0xffff;
        d1 = (pack >> 16) & 0xffff;
        d4 = Emc_read(pEmc);
        correct_flag = Emc_env_attack_wep_check(pCtrl, d0, d1);
        if (!(correct_flag ^ 0)) {
            read_adr_jump(pEmc, d4);
        }
        break;
    case 30:
        pack = Emc_read(pEmc);
        d0 = pack & 0xffff;
        d1 = (pack >> 16) & 0xffff;
        d2 = Emc_read(pEmc);
        d3 = Emc_read(pEmc);
        if (d2 == -1) {
            if (Emc_env_target_wep_id_get(DAT_004e6e60, d1) == -1) correct_flag = 0; else correct_flag = 1;
            d4 = 0;
        } else {
            if (d2 == Emc_env_target_wep_id_get(DAT_004e6e60, d1)) correct_flag = 1; else correct_flag = 0;
        }
        if (!(correct_flag ^ d0)) {
            read_adr_jump(pEmc, d3);
        }
        break;
    case 31:
        pack = Emc_read(pEmc);
        d0 = pack & 0xffff;
        d1 = (pack >> 16) & 0xffff;
        d2 = Emc_read(pEmc);
        d3 = Emc_read(pEmc);
        if (d2 == -1) {
            if (Emc_env_target_wep_id_get(pCtrl->mpCharacter_target, d1) == -1) correct_flag = 0; else correct_flag = 1;
            d4 = 0;
        } else {
            if (d2 == Emc_env_target_wep_id_get(pCtrl->mpCharacter_target, d1)) correct_flag = 1; else correct_flag = 0;
        }
        if (!(correct_flag ^ d0)) {
            read_adr_jump(pEmc, d3);
        }
        break;
    case 48:
        pCtrl->mSight_rad = Emc_read(pEmc);
        pCtrl->mSight_ang_y = Emc_read(pEmc);
        break;
    case 49:
        pCtrl->mHearing_rad = Emc_read(pEmc);
        break;
    case 50:
        pCtrl->mTarget_lost_time = Emc_read(pEmc);
        break;
    case 51:
        pCtrl->mNear_dist_range = Emc_read(pEmc);
        pCtrl->mFar_dist_range = Emc_read(pEmc);
        break;
    case 80:
        d0 = Emc_read(pEmc);
        pObj = Emc_env_near_char_search(pCtrl, d0);
        if (pObj) {
            pCtrl->mTarget_set_flag |= 1;
            pCtrl->mTarget_lock_flag |= 1;
            pCtrl->mpCharacter_target = (classWORK_CORE *)pObj;
            if (pCtrl->mTarget_lock_flag & 1) {
                pCtrl->mTarget_lost_check_timer = pCtrl->mTarget_lost_time;
                pCtrl->mCharacter_target_sight_flag = 1;
            }
            if (Pl_stealth_check(pObj)) {
                pCtrl->mCharacter_target_sight_flag = 0;
            }
            if (d0 != 0) {
                d4 = 0;
            } else {
                pl_target_num_add((classENEMY_MAN *)&DAT_004e7ce0, 1);
            }
        } else {
            pCtrl->mCharacter_target_sight_flag = 0;
        }
        break;
    case 81:
        d0 = Emc_read(pEmc);
        pCtrl->mLost_mask_group_bit |= (signed char)(1 << d0);
        break;
    case 82:
        pack = Emc_read(pEmc);
        d1 = pack & 0xffff;
        d0 = pack & 0xffff;
        d2 = Emc_read(pEmc);
        Emc_env_char_call(pCtrl, d0, d1, Vu0IntToFloat(d2));
        break;
    case 83:
        Emc_env_flush_call(pCtrl);
        break;
    case 84:
        pCtrl->mEmc_result_reg = Emc_env_battle_code_calc(pCtrl);
        break;
    case 85:
        d0 = Emc_read(pEmc);
        d1 = free_arg_get_int(pEmc);
        d2 = free_arg_get_int(pEmc);
        d3 = free_arg_get_int(pEmc);
        d4 = free_arg_get_int(pEmc);
        pCtrl->mEmc_result_reg = DAT_004b0d68[d0](pCtrl, d1, d2, d3, d4);
        break;
    case 86:
        d0 = Emc_read(pEmc);
        d1 = free_arg_get_int(pEmc);
        d2 = free_arg_get_int(pEmc);
        d3 = free_arg_get_int(pEmc);
        d4 = free_arg_get_int(pEmc);
        pCtrl->mEmc_result_reg = DAT_00458790[d0](pCtrl, d1, d2, d3, d4);
        break;
    case 87:
        d0 = free_arg_get_int(pEmc);
        d1 = free_arg_get_int(pEmc);
        thread_chg_reserve(pEmc, d0, d1);
        if (pCtrl->mCtrl_env_type == 1 && pCtrl->mpCtrl_env_class) {
            *((signed char *)pCtrl->mpCtrl_env_class + 1931) = 1;
        }
        break;
    case 88:
        d0 = Emc_read(pEmc);
        d1 = free_arg_get_int(pEmc);
        pChr = target_work_adr_get(pCtrl, d0);
        if (pChr) {
            Emc_env_direct_call(pCtrl, pChr, d1);
        }
        break;
    case 89:
        d0 = Emc_read(pEmc);
        d1 = free_arg_get_int(pEmc);
        d2 = free_arg_get_int(pEmc);
        d3 = Emc_read(pEmc);
        switch (d0) {
        case 0:
            pChr = (classCHARACTER *)pCtrl->mpCtrl_env_class;
            break;
        default:
            pChr = target_work_adr_get(pCtrl, d0);
            break;
        }
        if (d3) {
            pIndicator = free_indicate_area_get_opt((classENEMY_PLOT *)&DAT_00556a10, d1, d2, d3);
        } else {
            pIndicator = free_indicate_area_get((classENEMY_PLOT *)&DAT_00556a10, d1, d2);
        }
        if (pCtrl->mCtrl_env_type == 1 && pIndicator) {
            pIndicator->pChar = pChr;
            pCtrl->mEmc_result_reg = 1;
        } else {
            pCtrl->mEmc_result_reg = 0;
        }
        break;
    case 90:
        d0 = Emc_read(pEmc);
        d1 = free_arg_get_int(pEmc);
        d2 = free_arg_get_int(pEmc);
        switch (d0) {
        case 0:
            pChr = (classCHARACTER *)pCtrl->mpCtrl_env_class;
            break;
        default:
            pChr = target_work_adr_get(pCtrl, d0);
            break;
        }
        rel_indicate_area_clear((classENEMY_PLOT *)&DAT_00556a10, d1, d2, pChr);
        break;
    case 91:
        {
            d0 = Emc_read(pEmc);
            Emc_env_target_detect_set(pCtrl, d0);
        }
        break;
    case 92:
        d0 = Emc_read(pEmc);
        pCtrl->mMeasure_sys_flag |= (unsigned short)d0;
        break;
    case 93:
        d0 = Emc_read(pEmc);
        pCtrl->mMeasure_sys_flag &= ~(unsigned short)d0;
        break;
    case 109:
        {
            d0 = Emc_read(pEmc);
            d1 = free_arg_get_int(pEmc);
            d3 = Emc_read(pEmc);
        }
        d4 = Emc_read(pEmc);
        d5 = Emc_read(pEmc);
        ival64 = ((signed long)d4 << 32) | ((signed long)d5 & 0xffffffff);
        pCtrl->mTarget_detect_flag &= ~0x200;
        pCtrl->mTarget_set_flag &= ~0x200;
        if (d1 < 0) {
            pObj = Emc_env_sight_om_search(pCtrl, d3, ival64);
        } else {
            pObj = Emc_env_around_om_search(pCtrl, Vu0IntToFloat(d1), d3, ival64);
        }
        TARGET_FOUND(0x200, mpOm_target, (classOM *)pObj, pCtrl->mTarget_lock_flag)
        break;
    case 110:
        {
            d0 = Emc_read(pEmc);
            d1 = free_arg_get_int(pEmc);
            d6 = free_arg_get_int(pEmc);
        }
        pack = Emc_read(pEmc);
        d2 = (short)(pack & 0xffff);
        d3 = (pack >> 16) & 0xffff;
        d4 = Emc_read(pEmc);
        d5 = Emc_read(pEmc);
        ival64 = ((signed long)d4 << 32) | ((signed long)d5 & 0xffffffff);
        pCtrl->mTarget_detect_flag &= ~0x100;
        pCtrl->mTarget_set_flag &= ~0x100;
        pObj = Emc_env_indicator_char_search(pCtrl, d1, d6, d2, d3, ival64);
        TARGET_FOUND(0x100, mpSight_target, (classWORK_CORE *)pObj, pCtrl->mTarget_lock_flag)
        break;
    case 111:
        d0 = Emc_read(pEmc);
        d1 = free_arg_get_int(pEmc);
        d7 = free_arg_get_int(pEmc);
        d3 = Emc_read(pEmc);
        d4 = Emc_read(pEmc);
        ival64 = ((signed long)d3 << 32) | ((signed long)d4 & 0xffffffff);
        d2 = Emc_read(pEmc);
        d5 = Emc_read(pEmc);
        d6 = Emc_read(pEmc);
        ival64_1 = ((signed long)d5 << 32) | ((signed long)d6 & 0xffffffff);
        pWep = Emc_env_indicator_wep_search(pCtrl, d1, d7, ival64, d2, ival64_1);
        TARGET_FOUND(0x2, mpWeapon_target, pWep, pCtrl->mTarget_lock_flag)
        break;
    case 112:
        d0 = Emc_read(pEmc);
        target_lock_set(pCtrl, d0);
        break;
    case 113:
        d0 = Emc_read(pEmc);
        target_unlock(pCtrl, d0);
        break;
    case 114:
        d0 = Emc_read(pEmc);
        d1 = Emc_read(pEmc);
        d2 = Emc_read(pEmc);
        if (pCtrl->mTarget_set_flag & d1) correct_flag = 1; else correct_flag = 0;
        correct_flag ^= d0;
        if (!correct_flag) {
            read_adr_jump(pEmc, d2);
        }
        break;
    case 115:
        d0 = Emc_read(pEmc);
        d1 = Emc_read(pEmc);
        {
            d2 = Emc_read(pEmc);
        }
        d3 = pCtrl->mTarget_lock_flag & d1;
        d3 &= target_work_check(pCtrl);
        {
            stop_flag = d3 ? 1 : 0;
        }
        correct_flag = d0 ^ stop_flag;
        if (!correct_flag) {
            read_adr_jump(pEmc, d2);
        }
        break;
    case 116:
        d0 = Emc_read(pEmc);
        d1 = Emc_read(pEmc);
        d2 = Emc_read(pEmc);
        if (pCtrl->mTarget_lost_flag & d1) correct_flag = 1; else correct_flag = 0;
        correct_flag ^= d0;
        if (!correct_flag) {
            read_adr_jump(pEmc, d2);
        }
        break;
    case 117:
        d0 = Emc_read(pEmc);
        d1 = free_arg_get_int(pEmc);
        pack = Emc_read(pEmc);
        d2 = (short)(pack & 0xffff);
        d4 = Emc_read(pEmc);
        d5 = Emc_read(pEmc);
        d3 = (pack >> 16) & 0xffff;
        ival64 = ((signed long)d4 << 32) | ((signed long)d5 & 0xffffffff);
        pCtrl->mTarget_detect_flag &= ~0x100;
        pCtrl->mTarget_set_flag &= ~0x100;
        if (d1 < 0) {
            pObj = Emc_env_sight_char_search(pCtrl, d2, d3, ival64);
        } else {
            pObj = Emc_env_around_char_search(pCtrl, Vu0IntToFloat(d1), d2, d3, ival64);
        }
        TARGET_FOUND(0x100, mpSight_target, (classWORK_CORE *)pObj, pCtrl->mTarget_lock_flag)
        break;
    case 118:
        pack = Emc_read(pEmc);
        d0 = pack & 0xffff;
        d1 = (pack >> 16) & 0xffff;
        d2 = Emc_read(pEmc);
        {
            pCtrl->mTarget_detect_flag &= ~0x100;
        }
        pCtrl->mTarget_set_flag &= ~0x100;
        pObj = Emc_env_sight_act_char_search(pCtrl, d0, d2);
        if (pObj) {
            pCtrl->mTarget_detect_flag |= 0x100;
            if (d1 || !(pCtrl->mTarget_set_flag & 0x100)) {
                pCtrl->mTarget_set_flag |= 0x100;
                pCtrl->mpSight_target = (classWORK_CORE *)pObj;
                if (d1) {
                    pCtrl->mTarget_lock_flag |= 0x100;
                }
            }
        }
        break;
    case 119:
        if (!pCtrl->mSight_char_search_flag) {
            pCtrl->mSight_char_num = Emc_env_sight_presearch(pCtrl);
            pCtrl->mSight_char_search_flag = 1;
        }
        break;
    case 120:
        d0 = Emc_read(pEmc);
        d1 = free_arg_get_int(pEmc);
        d3 = Emc_read(pEmc);
        d4 = Emc_read(pEmc);
        ival64 = ((signed long)d3 << 32) | ((signed long)d4 & 0xffffffff);
        d2 = Emc_read(pEmc);
        d5 = Emc_read(pEmc);
        d6 = Emc_read(pEmc);
        ival64_1 = ((signed long)d5 << 32) | ((signed long)d6 & 0xffffffff);
        if (d1 < 0) {
            pWep = Emc_env_sight_wep_search(pCtrl, ival64, d2, ival64_1);
        } else {
            pWep = Emc_env_around_wep_search(pCtrl, Vu0IntToFloat(d1), ival64, d2, ival64_1);
        }
        TARGET_FOUND(0x2, mpWeapon_target, pWep, pCtrl->mTarget_lock_flag)
        break;
    case 121:
        d0 = Emc_read(pEmc);
        if (Emc_env_sound_target_search(pCtrl, vec0)) {
            pCtrl->mTarget_detect_flag |= 0x20;
            if (d0 || !(pCtrl->mTarget_lock_flag & 0x20)) {
                pCtrl->mTarget_set_flag |= 0x20;
                sceVu0CopyVector(pCtrl->mSound_target, vec0);
                if (d0) {
                    pCtrl->mTarget_lock_flag |= 0x20;
                }
            }
        }
        break;
    case 122:
        d0 = Emc_read(pEmc);
        d1 = Emc_read(pEmc);
        d2 = Emc_read(pEmc);
        if (pCtrl->mTarget_detect_flag & d1) correct_flag = 1; else correct_flag = 0;
        correct_flag ^= d0;
        if (!correct_flag) {
            read_adr_jump(pEmc, d2);
        }
        break;
    case 123:
        d0 = Emc_read(pEmc);
        d1 = Emc_read(pEmc);
        d2 = Emc_read(pEmc);
        switch (d0) {
        case 0x1:
            {
                pWcore = pCtrl->mpCharacter_target;
            }
            break;
        case 0x2:
            pWcore = (classWORK_CORE *)pCtrl->mpWeapon_target;
            break;
        case 0x40:
            pWcore = (classWORK_CORE *)pCtrl->mpCarry_target;
            break;
        case 0x4:
            pWcore = (classWORK_CORE *)pCtrl->mpDamage_target;
            break;
        case 0x8:
            pWcore = (classWORK_CORE *)pCtrl->mpTouch_target;
            break;
        case 0x80:
            pWcore = pCtrl->mpCall_target;
            break;
        case 0x100:
            pWcore = pCtrl->mpSight_target;
            break;
        case 0x200:
            pWcore = (classWORK_CORE *)pCtrl->mpOm_target;
            break;
        default:
            pWcore = 0;
            break;
        }
        if (pWcore) {
            if ((d2 & 1) || !(pCtrl->mTarget_lock_flag & d1)) {
                switch (d1) {
                case 0x1:
                    pCtrl->mpCharacter_target = pWcore;
                    pCtrl->mTarget_set_flag |= 0x1;
                    break;
                case 0x2:
                    {
                        {
                            pCtrl->mpWeapon_target = (classWEAPON *)pWcore;
                        }
                        pCtrl->mTarget_set_flag |= 0x2;
                    }
                    break;
                case 0x40:
                    pCtrl->mpCarry_target = (classWEAPON *)pWcore;
                    pCtrl->mTarget_set_flag |= 0x40;
                    break;
                case 0x4:
                    pCtrl->mpDamage_target = pWcore;
                    pCtrl->mTarget_set_flag |= 0x4;
                    break;
                case 0x8:
                    pCtrl->mpTouch_target = pWcore;
                    pCtrl->mTarget_set_flag |= 0x8;
                    break;
                case 0x80:
                    pCtrl->mpCall_target = pWcore;
                    pCtrl->mTarget_set_flag |= 0x80;
                    break;
                case 0x100:
                    pCtrl->mpSight_target = pWcore;
                    pCtrl->mTarget_set_flag |= 0x100;
                    break;
                case 0x200:
                    pCtrl->mpOm_target = (classOM *)pWcore;
                    pCtrl->mTarget_set_flag |= 0x200;
                    break;
                case 0x10:
                    if (pWcore) {
                        sceVu0CopyVector(pCtrl->mDamage_pos_target, pWcore->mPos);
                        pCtrl->mTarget_set_flag |= 0x10;
                    }
                    break;
                case 0x20:
                    if (pWcore) {
                        sceVu0CopyVector(pCtrl->mSound_target, pWcore->mPos);
                        pCtrl->mTarget_set_flag |= 0x20;
                    }
                    break;
                default:
                    pWcore = 0;
                    break;
                }
                if ((d2 & 2) && pWcore) {
                    target_lock_set(pCtrl, d1);
                }
            }
        }
        break;
    case 124:
        d0 = Emc_read(pEmc);
        d2 = free_arg_get_int(pEmc);
        if (d2 < 0) {
            pWep = Emc_env_sight_carry_wep_search(pCtrl);
        } else {
            pWep = Emc_env_around_carry_wep_search(pCtrl, Vu0IntToFloat(d2));
        }
        TARGET_FOUND(0x40, mpCarry_target, pWep, pCtrl->mTarget_lock_flag)
        break;
    case 125:
        pack = Emc_read(pEmc);
        d0 = (signed char)(pack & 0xff);
        d1 = (pack >> 8) & 0xff;
        d2 = (pack >> 16) & 0xff;
        d3 = Emc_read(pEmc);
        if (d0 < 0) {
            switch (pCtrl->mCtrl_env_type) {
            case 0:
                d0 = *((unsigned char *)pCtrl->mpCtrl_env_class + 132);
                break;
            case 1:
                d0 = *((unsigned char *)pCtrl->mpCtrl_env_class + 1104);
                break;
            }
        }
        correct_flag = manage_flag_check((classENEMY_MAN *)&DAT_004e7ce0, pCtrl->mpCtrl_env_class, d0, 1 << d1, d2);
        if (!(correct_flag ^ 0)) {
            read_adr_jump(pEmc, d3);
        }
        break;
    case 126:
        pack = Emc_read(pEmc);
        d0 = pack & 0xffff;
        d1 = (pack >> 16) & 0xffff;
        d2 = free_arg_get_int(pEmc);
        pCtrl->mTarget_detect_flag &= ~0x100;
        pCtrl->mTarget_set_flag &= ~0x100;
        if (d2 < 0) {
            pObj = Emc_env_sight_lock_char_search(pCtrl, d1);
        } else {
            pObj = Emc_env_around_lock_char_search(pCtrl, d1, Vu0IntToFloat(d2));
        }
        TARGET_FOUND(0x100, mpSight_target, (classWORK_CORE *)pObj, pCtrl->mTarget_lock_flag)
        break;
    case 127:
        d0 = Emc_read(pEmc);
        d1 = free_arg_get_int(pEmc);
        d2 = free_arg_get_int(pEmc);
        pCtrl->mTarget_detect_flag &= ~0x100;
        pCtrl->mTarget_set_flag &= ~0x100;
        if (d1 < 0) {
            pObj = Emc_env_sight_char_exact_search(pCtrl, d2);
        } else {
            pObj = 0;
        }
        TARGET_FOUND(0x100, mpSight_target, (classWORK_CORE *)pObj, pCtrl->mTarget_lock_flag)
        break;
    case 144:
        d0 = Emc_read(pCtrl);
        pMdlset->core.be_flag = 1;
        pack = Emc_read(pCtrl);
        pMdlset->core.group = pack;
        pMdlset->core.id = pack >> 8;
        pMdlset->core.type = pack >> 16;
        pMdlset->core.kind = pack >> 24;
        pMdlset->ctrl_type = Emc_read(pCtrl);
        pMdlset->ctrl_attr = Emc_read(pCtrl);
        {
            pack = Emc_read(pCtrl);
            pMdlset->core.free0 = pack;
        }
        pMdlset->core.free1 = pack >> 8;
        pMdlset->core.free2 = pack >> 16;
        pMdlset->core.free3 = pack >> 24;
        vec0[0] = Emc_read(pCtrl);
        vec0[1] = Emc_read(pCtrl);
        vec0[2] = Emc_read(pCtrl);
        vec0[3] = 1.0f;
        d1 = Emc_env_dir_get(pCtrl);
        Vu0_make_matrix_Y(mat, d1);
        sceVu0ApplyMatrix(vec0, mat, vec0);
        Emc_env_pos_get(pCtrl, vec1);
        pMdlset->core.pos_x = vec0[0] + vec1[0];
        __typeof__(vec0[1]) _sh124 = vec0[1];
        pMdlset->core.pos_y = _sh124 + vec1[1];
        pMdlset->core.pos_z = vec0[2] + vec1[2];
        pMdlset->core.dir_y = d1 + (short)Emc_read(pCtrl);
        pWcore = model_work_set(pCtrl, pMdlset);
        if (pWcore) {
            manage_model_entry(pCtrl, d0, pWcore);
        }
        break;
    case 145:
        d0 = Emc_read(pCtrl);
        pack = Emc_read(pCtrl);
        d2 = (pack >> 8) & 0xff;
        d1 = pack & 0xff;
        d3 = (pack >> 16) & 0xff;
        d4 = (pack >> 24) & 0xff;
        d5 = Emc_read(pCtrl);
        Emc_env_model_equip(pCtrl, d0, d1, d2, d3, d4, d5);
        break;
    case 146:
        d0 = Emc_read(pCtrl);
        d1 = Emc_read(pCtrl);
        d2 = Emc_read(pCtrl);
        d3 = Emc_read(pCtrl);
        d4 = Emc_read(pCtrl);
        d5 = Emc_read(pCtrl);
        d6 = Emc_read(pCtrl);
        pWcore = manage_model_adr_get(pCtrl, d0);
        if (pWcore) {
            switch (pWcore->mKind) {
            case 8:
                short s6 = d6;
                *(float *)((char *)pWcore + 1688) = d1;
                *(float *)((char *)pWcore + 1692) = d2;
                *(float *)((char *)pWcore + 1696) = d3;
                *(short *)((char *)pWcore + 1700) = d4;
                *(short *)((char *)pWcore + 1702) = d5;
                *(short *)((char *)pWcore + 1704) = s6;
                break;
            }
        }
        break;
    case 147:
        d0 = Emc_read(pCtrl);
        d1 = Emc_read(pCtrl);
        pWcore = manage_model_adr_get(pCtrl, d0);
        if (pWcore) {
            if (d1 != 0) {
                *(unsigned short *)((char *)pWcore + 6) |= 2;
            } else {
                *(unsigned short *)((char *)pWcore + 6) &= ~2;
            }
        }
        break;
    case 148:
        Emc_env_model_erase(pCtrl->mpCtrl_env_class);
        thread_all_suspend(pCtrl);
        return 1;
    case 176:
        TASK_SET(0, 0)
        break;
    case 177:
        pParam->mWait_type = free_arg_get_int(pEmc);
        break;
    case 178:
        pParam->mWait_end_term_id = Emc_read(pEmc);
        pParam->mWait_end_term_arg = free_arg_get_int(pEmc);
        break;
    case 179:
        pParam->mLockon_dst_id = Emc_read(pEmc);
        for (d0 = 0; d0 < 3; d0++) {
            (&pParam->mLockon_dst_arg0)[d0] = free_arg_get_int(pEmc);
        }
        break;
    case 180:
        TASK_SET(1, 0)
        break;
    case 192:
        TASK_SET(0, 1)
        break;
    case 193:
        pParam->mMove_type = free_arg_get_int(pEmc);
        break;
    case 194:
        pParam->mMove_dst_id = Emc_read(pEmc);
        for (d0 = 0; d0 < 3; d0++) {
            (&pParam->mMove_dst_arg0)[d0] = free_arg_get_int(pEmc);
        }
        pCtrl->mTask_dst_area_no = free_arg_get_int(pEmc);
        break;
    case 195:
        TASK_SET(1, 1)
        break;
    case 208:
        TASK_SET(0, 2)
        break;
    case 209:
        pParam->mTurn_type = free_arg_get_int(pEmc);
        break;
    case 210:
        pParam->mTurn_spd_type = free_arg_get_int(pEmc);
        pParam->mTurn_spd = free_arg_get_int(pEmc);
        break;
    case 211:
        pParam->mTurn_dir_type = free_arg_get_int(pEmc);
        break;
    case 212:
        pParam->mTurn_end_term_id = Emc_read(pEmc);
        for (d0 = 0; d0 < 3; d0++) {
            (&pParam->mTurn_end_term_arg0)[d0] = free_arg_get_int(pEmc);
        }
        break;
    case 213:
        TASK_SET(1, 2)
        break;
    case 224:
        TASK_SET(0, 3)
        pCtrl->mAttack_hit_flag = 0;
        break;
    case 225:
        pParam->mAction_id = free_arg_get_int(pEmc);
        break;
    case 226:
        pParam->mAction_type = free_arg_get_int(pEmc);
        for (d0 = 0; d0 < 3; d0++) {
            (&pParam->mAction_type_arg0)[d0] = free_arg_get_int(pEmc);
        }
        break;
    case 227:
        pParam->mAction_end_term_id = Emc_read(pEmc);
        pParam->mAction_end_term_arg = free_arg_get_int(pEmc);
        break;
    case 228:
        TASK_SET(1, 3)
        pCtrl->mAttack_hit_flag = 0;
        break;
    case 240:
        TASK_SET(0, 4)
        break;
    case 241:
        pParam->mMotion_id = free_arg_get_int(pEmc);
        break;
    case 242:
        pParam->mMotion_start_frame = free_arg_get_int(pEmc);
        pParam->mMotion_hokan_frame = free_arg_get_int(pEmc);
        pParam->mMotion_attr = free_arg_get_int(pEmc);
        break;
    case 243:
        pParam->mMotion_end_term_id = Emc_read(pEmc);
        pParam->mMotion_end_term_arg = free_arg_get_int(pEmc);
        break;
    case 244:
        {
        __typeof__(pCtrl->mpCtrl_env_class) _sh154 = pCtrl->mpCtrl_env_class;
        classWORK_CORE *pEnv = _sh154;
        d0 = Emc_read(pEmc);
        d4 = Emc_read(pEmc);
        if (pCtrl->mCtrl_env_type == 1) {
            if (d0 == frame_no_get(*(classMOTION_SPLINE **)((char *)pEnv + 540), 0)) {
                correct_flag = 1;
            }
        }
        if (!(correct_flag ^ 0)) {
            read_adr_jump(pEmc, d4);
        }
        }
        break;
    case 245:
        TASK_SET(1, 4)
        break;
    }
    return end_status;
}

#endif
