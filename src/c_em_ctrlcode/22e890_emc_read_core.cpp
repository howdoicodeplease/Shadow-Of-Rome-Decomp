// Recovered from c_em_ctrlcode.cpp: emc_read_core at 0x22e890, 11244 bytes.
// fable clean C (3.0b50)

#ifndef RECOVERED_EMC_READ_CORE_CPP
#define RECOVERED_EMC_READ_CORE_CPP

#include "include/vu0.h"
// emc_read_core draft
class classCAMERA_CTRL {
public:
    char pad[4];
};
class classEM_CTRLCODE_MAN;
class classMESSAGE {
public:
    char pad[4];
};
class classOBJ_MODEL;
class classWORK_CORE;
struct EMC_DATA_TABLE_HEAD {
    unsigned short id;
    short type;
    int size;
    int offset;
    char reserved[4];
};

struct EMC_INFO {
    char pad0[0x14];
    unsigned char *pCode_adr[4];
};

class classEM_CTRLCODE_MAN;
extern classEM_CTRLCODE_MAN DAT_00523bd0;
extern unsigned int DAT_004ec270;
struct WORK_INIT_TBL {
    signed char be_flag;
    unsigned char group;
    unsigned char id;
    unsigned char type;
    unsigned char kind;
    unsigned char set_no;
    char reserved[2];
    signed char free0;
    signed char free1;
    signed char free2;
    signed char free3;
    float pos_x;
    float pos_y;
    float pos_z;
    short dir;
    char pad[2];
};

struct EMC_WORK_INIT_TBL {
    WORK_INIT_TBL core;
    int ctrl_type;
    int ctrl_attr;
};

extern EMC_WORK_INIT_TBL DAT_00520180;
extern classCAMERA_CTRL DAT_00523230;
extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;
extern short DAT_004f5742;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_00552508[];
extern unsigned int DAT_00552230[];
extern unsigned int DAT_00552548[];

class EMC_THREAD_WORK {
public:
    signed char id;
    signed char resume_flag;
    signed char mask_flag;
    signed char reserved[1];
    signed char status;
    signed char read_depth;
    short sleep_timer;
    unsigned char *pCode_top_adr[8];
    unsigned char *pRead_adr[8];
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

class classEM_CTRLCODE {
public:
    void *mpReleation_adr;
    int (*mpCmd_prog_adr)(classEM_CTRLCODE *, unsigned int);
    void *mpReg_read_prog_adr;
    void *mpReg_write_prog_adr;
    int (*mpPreset_func_prog_adr)(classEM_CTRLCODE *, int, int, int, int, int);
    unsigned char *mpEmc_code_adr[4];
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
    classOBJ_MODEL **mpEmc_manage_work;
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
    int emc_read_core(void);
};

extern "C" unsigned char *read_adr_jump(classEM_CTRLCODE *, int);
extern "C" int free_arg_get_int(classEM_CTRLCODE *);
extern "C" int reg_value_size_test(classEM_CTRLCODE *, int, int, int);
extern "C" int read_reg(classEM_CTRLCODE *, signed long *, float *, int);
extern "C" int value_size_test(classEM_CTRLCODE *, signed long, signed long, int);
extern "C" int FUN_0022e2a0(classEM_CTRLCODE *, float, float, int);
extern "C" void prog_break(classEM_CTRLCODE *);
extern "C" int data_get(classEM_CTRLCODE *, unsigned int, unsigned int, int);
extern "C" int value_calc(classEM_CTRLCODE *, signed long, signed long, int);
extern "C" void write_reg(classEM_CTRLCODE *, int, float, int);
extern "C" float FUN_0022e3c0(classEM_CTRLCODE *, float, float, int);
extern "C" EMC_DATA_TABLE_HEAD *data_table_head_adr_get(classEM_CTRLCODE *, unsigned int, unsigned int);
extern "C" EMC_INFO *info_search_by_prog_id(classEM_CTRLCODE_MAN *, unsigned int);
extern "C" unsigned char *read_next_depth_set(classEM_CTRLCODE *, unsigned char *, unsigned int);
extern "C" int emc_read(classEM_CTRLCODE *);
extern "C" void task_wait_break(classEM_CTRLCODE *, EMC_THREAD_WORK *);
extern "C" classOBJ_MODEL *model_work_set(classEM_CTRLCODE *, EMC_WORK_INIT_TBL *);
extern "C" classWORK_CORE *model_manage_init(classEM_CTRLCODE *, int);
extern "C" int aux_control_start(classCAMERA_CTRL *, float, unsigned char);
extern "C" int aux_control_move(classCAMERA_CTRL *, float *, short, short, float, unsigned char);
extern "C" int aux_control_end(classCAMERA_CTRL *);
extern "C" int set(classMESSAGE *, short, unsigned char, unsigned int);

#define RDB() (*mpCurrent_thread->pRead_adr[mpCurrent_thread->read_depth]++)
#define TH(n) ((n) < 0 ? mpCurrent_thread : &mEmc_thread_work[n])
#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)
#define REGINT(v)                                         \
    switch (read_reg(this, &ival0, &fval0, v)) {          \
    case 1:                                               \
        v = ival0;                                        \
        break;                                            \
    case 2:                                               \
        v = fval0;                                        \
        break;                                            \
    }
#define THREAD_WAKE(pTh) { EMC_THREAD_WORK *pW = &mEmc_thread_work[(pTh)->id]; pW->status = 0; pW->pSleep_adr = 0; mEmc_thread_work[0].mask_flag = 0; }
#define RD() (*((unsigned int *)mpCurrent_thread->pRead_adr[mpCurrent_thread->read_depth])++)

int classEM_CTRLCODE::emc_read_core(void)
{
    int stop_flag;
    int end_status;
    int result;
    unsigned int not_flag;
    unsigned int correct_flag;
    unsigned int code0;
    int d0;
    int d1;
    int d2;
    int d3;
    int d4;
    int d5;
    int type0;
    int type1;
    signed long ival0;
    signed long ival1;
    float fval0;
    float fval1;
    int secure_cnt;
    unsigned int cmd;
    int prog_id;
    unsigned char *pCmd_adr;
    unsigned char *pCode_adr;
    unsigned int pack;
    classOBJ_MODEL *pObj;
    EMC_WORK_INIT_TBL *pMdlset;
    int resume_set_cancel;
    EMC_THREAD_WORK *pTh;
    EMC_DATA_TABLE_HEAD *pTable_head;

    pMdlset = &DAT_00520180;
    end_status = 0;
    stop_flag = 0;
    secure_cnt = 4096;
    while (stop_flag == 0) {
        secure_cnt--;
        if (secure_cnt == 0) {
            end_status = -1;
            break;
        }
        pCmd_adr = mpCurrent_thread->pRead_adr[mpCurrent_thread->read_depth];
        if (!pCmd_adr) {
            end_status = -1;
            break;
        }
        if (mpEmc_suspend_delay_adr && mEmc_suspend_delay_depth == mpCurrent_thread->read_depth &&
            pCmd_adr >= mpEmc_suspend_delay_adr) {
            mpEmc_suspend_delay_adr = 0;
            stop_flag = 1;
            end_status = stop_flag;
            break;
        }
        resume_set_cancel = 0;
        cmd = RD();
        switch (cmd) {
        case 0:
            stop_flag = 1;
            end_status = 0;
            break;
        case 1: {
            code0 = RD();
            d0 = RD();
            if (code0 == mpCurrent_thread->thread_id[mpCurrent_thread->read_depth]) {
                correct_flag = 1;
            } else {
                correct_flag = 0;
            }
            if (!correct_flag) {
                read_adr_jump(this, d0);
            }
            break;
        }
        case 2:
            if (mpCurrent_thread->id == 0) {
                mWatch_func_result_reg = free_arg_get_int(this);
            } else {
                mFunc_result_reg = free_arg_get_int(this);
            }
            stop_flag = 1;
            end_status = 0;
            break;
        case 4: {
            code0 = RD();
            d0 = RD();
            d2 = RD();
            d1 = RD();
            if (d0 == mpCurrent_thread->thread_id[mpCurrent_thread->read_depth]) {
                correct_flag = 1;
            } else {
                correct_flag = 0;
            }
            if (!correct_flag) {
                read_adr_jump(this, d1);
                break;
            }
            mpCurrent_thread->pRead_adr[mpCurrent_thread->read_depth] += mpCurrent_thread->data_no[mpCurrent_thread->read_depth] * (code0 + 1);
            switch (code0) {
            case 0:
                mEmc_result_reg = RDB();
                break;
            case 1:
                mEmc_result_reg = RDB();
                mEmc_result_reg |= RDB() << 8;
                break;
            }
            stop_flag = 1;
            end_status = 0;
            break;
        }
        case 5: {
            code0 = RD();
            not_flag = code0 & 0xff;
            d0 = (code0 >> 8) & 0xff;
            d1 = (code0 >> 16) & 0xff;
            d2 = (code0 >> 24) & 0xff;
            d3 = RD();
            result = reg_value_size_test(this, d0, d1, d2);
            if (!(not_flag ^ result)) {
                read_adr_jump(this, d3);
            }
            break;
        }
        case 6: {
            code0 = RD();
            not_flag = code0 & 0xffff;
            d0 = (code0 >> 16) & 0xffff;
            d1 = RD();
            d2 = RD();
            d3 = RD();
            {
            signed long ival; float fval;
            switch (read_reg(this, &ival, &fval, d0)) {
            case 1:
                result = value_size_test(this, ival, (signed long)d1, d2);
                break;
            case 2:
                result = FUN_0022e2a0(this, fval, (float)(signed long)d1, d2);
                break;
            default:
                result = 0;
                break;
            }
            }
            if (!(not_flag ^ result)) {
                read_adr_jump(this, d3);
            }
            break;
        }
        case 7: {
            d0 = RD();
            d1 = RD();
            if (d0 < 0) {
                pTh = mpCurrent_thread;
            } else {
                pTh = &mEmc_thread_work[d0];
            }
            if (!pTh->resume_flag) {
                read_adr_jump(this, d1);
            }
            break;
        }
        case 8:
            d3 = RD();
            read_adr_jump(this, d3);
            break;
        case 9:
            stop_flag = 1;
            end_status = 0;
            prog_break(this);
            break;
        case 10: {
            signed long lv;
            code0 = RD();
            not_flag = code0 & 0xffff;
            d0 = (code0 >> 16) & 0xffff;
            d1 = RD();
            d4 = RD();
            d2 = RD();
            d3 = RD();
            ival0 = ((signed long)d1 << 32) | ((signed long)d4 & 0xffffffff);
            lv = ival0;
            {
            signed long ival; float fval;
            switch (read_reg(this, &ival, &fval, d0)) {
            case 1:
                result = value_size_test(this, ival, lv, d2);
                break;
            case 2:
                result = FUN_0022e2a0(this, fval, (float)lv, d2);
                break;
            default:
                result = 0;
                break;
            }
            }
            if (!(not_flag ^ result)) {
                read_adr_jump(this, d3);
            }
            break;
        }
        case 11: {
            d0 = RD();
            d1 = RD();
            if (mpCurrent_thread->thread_id[mpCurrent_thread->read_depth] != d0) {
                read_adr_jump(this, d1);
            }
            break;
        }
        case 12: {
            d0 = RD();
            d1 = RD();
            d2 = RD();
            if (d0 < 0) {
                pTh = mpCurrent_thread;
            } else {
                pTh = &mEmc_thread_work[d0];
            }
            if (pTh->flow_no != d1) {
                read_adr_jump(this, d2);
            }
            break;
        }
        case 13: {
            code0 = RD();
            d2 = (code0 >> 8) & 0xff;
            d3 = (code0 >> 16) & 0xff;
            d1 = RD();
            if ((&mpCurrent_thread->flow_step_rno0)[d2] != d3) {
                read_adr_jump(this, d1);
            }
            break;
        }
        case 14: {
            d0 = RD();
            d1 = RD();
            if (mEmc_run_thread != d0) {
                read_adr_jump(this, d1);
            }
            break;
        }
        case 15: {
            d0 = RD();
            d1 = RD();
            d2 = RD();
            d3 = RD();
            d4 = RD();
            d5 = RD();
            result = 0;
            if (mpPreset_func_prog_adr) {
                result = mpPreset_func_prog_adr(this, d0, d1, d2, d3, d4);
            }
            if (!result) {
                read_adr_jump(this, d5);
            }
            break;
        }
        case 32: {
            prog_id = RD();
            d0 = RD();
            d1 = RD();
            mEmc_result_reg = data_get(this, prog_id, d0, d1);
            break;
        }
        case 33: {
            d0 = RD();
            d1 = RD();
            prog_id = mpCurrent_thread->read_program_id[mpCurrent_thread->read_depth];
            mEmc_result_reg = data_get(this, prog_id, d0, d1);
            break;
        }
        case 34: {
            code0 = RD();
            d0 = code0 & 0xff;
            d1 = (code0 >> 8) & 0xff;
            d2 = (code0 >> 16) & 0xff;
            d3 = (code0 >> 24) & 0xff;
            type0 = read_reg(this, &ival0, &fval0, d1);
            type1 = read_reg(this, &ival1, &fval1, d2);
            switch (type0) {
            case 1:
                switch (type1) {
                case 1:
                    ival0 = value_calc(this, ival0, ival1, d3);
                    break;
                case 2:
                    ival0 = value_calc(this, ival0, (int)fval1, d3);
                    break;
                }
                write_reg(this, ival0, ival0, d0);
                break;
            case 2:
                switch (type1) {
                case 1:
                    fval0 = FUN_0022e3c0(this, fval0, ival1, d3);
                    break;
                case 2:
                    fval0 = FUN_0022e3c0(this, fval0, fval1, d3);
                    break;
                }
                write_reg(this, fval0, fval0, d0);
                break;
            }
            break;
        }
        case 35: {
            code0 = RD();
            d0 = code0 & 0xff;
            d1 = (code0 >> 8) & 0xff;
            d3 = (code0 >> 16) & 0xff;
            d2 = RD();
            type0 = read_reg(this, &ival0, &fval0, d1);
            switch (type0) {
            case 1:
                ival0 = value_calc(this, ival0, d2, d3);
                write_reg(this, ival0, ival0, d0);
                break;
            case 2:
                fval0 = FUN_0022e3c0(this, fval0, d2, d3);
                write_reg(this, fval0, fval0, d0);
                break;
            }
            break;
        }
        case 36: {
            code0 = RD();
            d0 = code0 & 0xffff;
            d1 = (code0 >> 16) & 0xffff;
            REGINT(d0);
            REGINT(d1);
            prog_id = mpCurrent_thread->read_program_id[mpCurrent_thread->read_depth];
            mEmc_result_reg = data_get(this, prog_id, d0, d1);
            break;
        }
        case 37: {
            prog_id = RD();
            code0 = RD();
            d0 = code0 & 0xffff;
            d1 = (code0 >> 16) & 0xffff;
            REGINT(d0);
            REGINT(d1);
            mEmc_result_reg = data_get(this, prog_id, d0, d1);
            break;
        }
        case 38: {
            code0 = RD();
            d0 = code0 & 0xffff;
            d1 = (code0 >> 16) & 0xffff;
            mEmc_result_reg = (RAND() % d1 < d0) ? 1 : 0;
            break;
        }
        case 39: {
            d0 = RD();
            prog_id = mpCurrent_thread->read_program_id[mpCurrent_thread->read_depth];
            pTable_head = data_table_head_adr_get(this, prog_id, d0);
            mEmc_result_reg = 0;
            if (pTable_head) {
                mEmc_result_reg = data_get(this, prog_id, d0, RAND() % pTable_head->size);
            }
            break;
        }
        case 40: {
            d0 = RD();
            REGINT(d0);
            prog_id = mpCurrent_thread->read_program_id[mpCurrent_thread->read_depth];
            pTable_head = data_table_head_adr_get(this, prog_id, d0);
            mEmc_result_reg = 0;
            if (pTable_head) {
                mEmc_result_reg = data_get(this, prog_id, d0, RAND() % pTable_head->size);
            }
            break;
        }
        case 41: {
            prog_id = RD();
            d0 = RD();
            pTable_head = data_table_head_adr_get(this, prog_id, d0);
            mEmc_result_reg = 0;
            if (pTable_head) {
                mEmc_result_reg = data_get(this, prog_id, d0, RAND() % pTable_head->size);
            }
            break;
        }
        case 42: {
            prog_id = RD();
            d0 = RD();
            REGINT(d0);
            pTable_head = data_table_head_adr_get(this, prog_id, d0);
            mEmc_result_reg = 0;
            if (pTable_head) {
                mEmc_result_reg = data_get(this, prog_id, d0, RAND() % pTable_head->size);
            }
            break;
        }
        case 43: {
            prog_id = RD();
            d0 = RD();
            REGINT(prog_id);
            REGINT(d0);
            pTable_head = data_table_head_adr_get(this, prog_id, d0);
            mEmc_result_reg = 0;
            if (pTable_head) {
                mEmc_result_reg = data_get(this, prog_id, d0, RAND() % pTable_head->size);
            }
            break;
        }
        case 64: {
            d0 = RD();
            prog_id = mpCurrent_thread->read_program_id[mpCurrent_thread->read_depth];
            if (prog_id == 0xffffffff) {
                pCode_adr = mpEmc_code_adr[2];
            } else {
                EMC_INFO *pInfo = info_search_by_prog_id(&DAT_00523bd0, prog_id);
                if (pInfo) {
                    pCode_adr = pInfo->pCode_adr[2];
                } else {
                    pCode_adr = 0;
                }
            }
            if (pCode_adr) {
                read_next_depth_set(this, pCode_adr, prog_id);
                mpCurrent_thread->thread_id[mpCurrent_thread->read_depth] = d0;
                end_status = emc_read(this);
                if (mEmc_prog_break_flag) {
                    prog_break(this);
                    end_status = 0;
                    stop_flag = 1;
                } else {
                    if (end_status == 1 || end_status == 2) {
                        stop_flag = 1;
                    }
                }
            }
            break;
        }
        case 65: {
            d0 = free_arg_get_int(this);
            d1 = free_arg_get_int(this);
            if (d0 < 0) {
                pTh = mpCurrent_thread;
                stop_flag = 1;
                end_status = stop_flag;
            } else {
                pTh = &mEmc_thread_work[d0];
            }
            *(unsigned int *)&pTh->flow_no = d1;
            task_wait_break(this, pTh);
            THREAD_WAKE(pTh);
            break;
        }
        case 66: {
            code0 = RD();
            d0 = code0 & 0xffff;
            d1 = (code0 >> 16) & 0xffff;
            pTh = mpCurrent_thread;
            if (d0 < 3) {
                (&pTh->flow_step_rno0)[d0] = d1;
                task_wait_break(this, pTh);
                THREAD_WAKE(pTh);
            }
            break;
        }
        case 67: {
            d0 = RD();
            pTh = mpCurrent_thread;
            if (d0 < 3) {
                (&pTh->flow_step_rno0)[d0]++;
                task_wait_break(this, pTh);
                THREAD_WAKE(pTh);
            }
            break;
        }
        case 68: {
            prog_id = RD();
            d0 = RD();
            if (prog_id == 0xffffffff) {
                pCode_adr = mpEmc_code_adr[2];
            } else {
                EMC_INFO *pInfo = info_search_by_prog_id(&DAT_00523bd0, prog_id);
                if (pInfo) {
                    pCode_adr = pInfo->pCode_adr[2];
                } else {
                    pCode_adr = 0;
                }
            }
            if (pCode_adr) {
                read_next_depth_set(this, pCode_adr, prog_id);
                mpCurrent_thread->thread_id[mpCurrent_thread->read_depth] = d0;
                end_status = emc_read(this);
                if (mEmc_prog_break_flag) {
                    prog_break(this);
                    end_status = 0;
                    stop_flag = 1;
                } else {
                    if (end_status == 1 || end_status == 2) {
                        stop_flag = 1;
                    }
                }
            }
            break;
        }
        case 69: {
            d0 = RD();
            resume_set_cancel = 1;
            end_status = 1;
            stop_flag = 1;
            mpCurrent_thread->status = 1;
            mpCurrent_thread->pSleep_adr = mpCurrent_thread->pRead_adr[mpCurrent_thread->read_depth];
            mpCurrent_thread->sleep_timer = d0;
            break;
        }
        case 70:
        case 71: {
            d0 = RD();
            if (d0 == -1) {
                d0 = mEmc_run_thread;
            }
            pTh = &mEmc_thread_work[mEmc_run_thread];
            if (mEmc_run_thread != d0) {
                pTh->status = 2;
                mEmc_run_thread = d0;
                if (mpCurrent_thread->id) {
                    if (!mEmc_task_wait_flag) {
                        pTh->pResume_adr = mpCurrent_thread->pRead_adr[mpCurrent_thread->read_depth];
                    }
                    mEmc_thread_work[0].mask_flag = 0;
                    resume_set_cancel = 1;
                    end_status = 2;
                    stop_flag = 1;
                }
                {
                    EMC_THREAD_WORK *pNext = &mEmc_thread_work[mEmc_run_thread];
                    if (pNext->status == 2) {
                        pNext->status = 3;
                        pNext->resume_flag = 1;
                        pNext->mask_flag = 0;
                    }
                }
            }
            mEmc_thread_chg_flag = 1;
            if (cmd == 71) {
                EMC_THREAD_WORK *pW = &mEmc_thread_work[d0];
                pW->status = 0;
                pW->pSleep_adr = 0;
                mEmc_thread_work[0].mask_flag = 0;
                *(unsigned int *)&pW->flow_no = 0;
                mEmc_thread_chg_flag = 2;
            }
            *(unsigned int *)&mTask_rno0 = 0;
            break;
        }
        case 72: {
            d0 = RD();
            d1 = RD();
            d2 = RD();
            d3 = RD();
            d4 = RD();
            if (mpPreset_func_prog_adr) {
                mpPreset_func_prog_adr(this, d0, d1, d2, d3, d4);
            }
            break;
        }
        case 96:
            mEmc_test_flag = 0;
            break;
        case 97:
            mEmc_test_flag = RD();
            break;
        case 98: {
            d0 = RD();
            d1 = RD();
            d2 = RD();
            d3 = RD();
            if (d0 < 0) {
                pTh = mpCurrent_thread;
            } else {
                pTh = &mEmc_thread_work[d0];
            }
            if (pTh->flow_no < d1 || d2 < pTh->flow_no) {
                read_adr_jump(this, d3);
            }
            break;
        }
        case 99: {
            d0 = RD();
            d1 = RD();
            d2 = RD();
            d3 = RD();
            if (d0 < 0) {
                pTh = mpCurrent_thread;
            } else {
                pTh = &mEmc_thread_work[d0];
            }
            if (pTh->flow_no >= d1 && pTh->flow_no <= d2) {
                read_adr_jump(this, d3);
            }
            break;
        }
        case 128: {
            d0 = RD();
            pMdlset->core.be_flag = 1;
            code0 = RD();
            pMdlset->core.group = code0;
            pMdlset->core.id = code0 >> 8;
            pMdlset->core.type = code0 >> 16;
            pMdlset->core.kind = code0 >> 24;
            pMdlset->ctrl_type = RD();
            pMdlset->ctrl_attr = RD();
            code0 = RD();
            pMdlset->core.free0 = code0;
            pMdlset->core.free1 = code0 >> 8;
            pMdlset->core.free2 = code0 >> 16;
            pMdlset->core.free3 = code0 >> 24;
            pMdlset->core.pos_x = (int)RD();
            pMdlset->core.pos_y = (int)RD();
            pMdlset->core.pos_z = (int)RD();
            pMdlset->core.dir = RD();
            pObj = model_work_set(this, pMdlset);
            if (pObj && d0 >= 0 && d0 < mEmc_manage_work_num) {
                if (!mpEmc_manage_work[d0]) {
                    mpEmc_manage_work[d0] = pObj;
                }
            }
            break;
        }
        case 129:
            d0 = RD();
            model_manage_init(this, d0);
            break;
        case 130:
            if (aux_control_start(&DAT_00523230, 1.0f, 0) == 1) {
                mEmc_result_reg = 1;
            } else {
                mEmc_result_reg = 0;
            }
            break;
        case 131: {
            float vec[4];
            vec[0] = Vu0IntToFloat(RD());
            vec[1] = (int)RD();
            vec[2] = (int)RD();
            vec[3] = 1.0f;
            d0 = RD();
            d1 = RD();
            aux_control_move(&DAT_00523230, vec, d0, d1, -1.0f, 0);
            break;
        }
        case 132:
            aux_control_end(&DAT_00523230);
            break;
        case 133:
            d0 = RD();
            if (d0 == 0) {
                DAT_004ea16c &= ~0x10000;
                DAT_004ea16c &= ~0x20000;
                DAT_004ea16c &= ~0x4000;
            } else {
                DAT_004ea16c &= ~0x10000;
                DAT_004ea16c |= 0x20000;
                DAT_004ea16c |= 0x4000;
            }
            break;
        case 134:
            d0 = RD();
            if (d0 == 0) {
                DAT_004ea16c |= 0x10000;
                DAT_004ea16c &= ~0x20000;
                DAT_004ea16c &= ~0x4000;
            } else {
                DAT_004ea16c |= 0x10000;
                DAT_004ea16c |= 0x20000;
                DAT_004ea16c |= 0x4000;
            }
            break;
        case 160: {
            resume_set_cancel = 1;
            d3 = RD();
            pTh = mpCurrent_thread;
            result = 0;
            if (pTh->resume_flag && mEmc_task_resume_break_flag && !mEmc_rsv_set_flag) {
                mEmc_task_wait_flag = 0;
                mEmc_task_resume_break_flag = 0;
                mEmc_thread_work[0].mask_flag = 0;
            }
            if (mEmc_task_wait_flag) {
                result = 1;
                mpCurrent_thread->status = 1;
                mpCurrent_thread->pSleep_adr = pCmd_adr;
                mpCurrent_thread->sleep_timer = -1;
            } else {
                mpCurrent_thread->status = 0;
                mpCurrent_thread->pSleep_adr = 0;
                *(unsigned int *)&mTask_rno0 = 0;
            }
            if (!result) {
                read_adr_jump(this, d3);
                break;
            }
            mpEmc_suspend_delay_adr = mpCurrent_thread->pCode_top_adr[mpCurrent_thread->read_depth] + d3;
            mEmc_suspend_delay_depth = mpCurrent_thread->read_depth;
            break;
        }
        case 161:
            task_wait_break(this, mpCurrent_thread);
            mpCurrent_thread->status = 0;
            mpCurrent_thread->pSleep_adr = 0;
            mEmc_thread_work[0].mask_flag = 0;
            break;
        case 162: {
            d0 = RD();
            d1 = RD();
            if (!mEmc_message_disable_flag) {
                if (d0 == 0) {
                    set(&DAT_004f0830, d1, DAT_0055140f ? 4 : 1, 0);
                } else {
                    set(&DAT_004f0830, d1, DAT_0055140f ? 3 : 0, 12);
                }
                resume_set_cancel = 1;
                end_status = 1;
                mpCurrent_thread->status = 1;
                stop_flag = 1;
                mpCurrent_thread->pSleep_adr = mpCurrent_thread->pRead_adr[mpCurrent_thread->read_depth];
                mpCurrent_thread->sleep_timer = 1;
            }
            break;
        }
        case 163: {
            d1 = RD();
            d0 = RD();
            if (mEmc_message_disable_flag) {
                result = 1;
            } else if (d1 == 0) {
                result = DAT_004f5742 ? 0 : 1;
            } else {
                result = DAT_004f5742 ? 0 : 1;
            }
            if (!result) {
                read_adr_jump(this, d0);
            }
            break;
        }
        case 164: {
            d1 = RD();
            if (mEmc_message_disable_flag) {
                result = 1;
            } else if (d1 == 0) {
                result = DAT_004f5742 ? 0 : 1;
            } else {
                result = DAT_004f5742 ? 0 : 1;
            }
            if (!result) {
                mpCurrent_thread->status = 1;
                mpCurrent_thread->pSleep_adr = pCmd_adr;
                mpCurrent_thread->sleep_timer = -1;
                mpEmc_suspend_delay_adr = mpCurrent_thread->pCode_top_adr[mpCurrent_thread->read_depth];
                mEmc_suspend_delay_depth = mpCurrent_thread->read_depth;
            } else {
                mpCurrent_thread->status = 0;
                mpCurrent_thread->pSleep_adr = 0;
            }
            break;
        }
        case 165: {
            d0 = RD();
            d1 = RD();
            switch (read_reg(this, &ival0, &fval0, d1)) {
            case 1:
                d2 = ival0;
                break;
            case 2:
                d2 = fval0;
                break;
            }
            if (!mEmc_message_disable_flag) {
                if (d0 == 0) {
                    set(&DAT_004f0830, d2, DAT_0055140f ? 4 : 1, 0);
                } else {
                    set(&DAT_004f0830, d2, DAT_0055140f ? 3 : 0, 12);
                }
                resume_set_cancel = 1;
                end_status = 1;
                mpCurrent_thread->status = 1;
                stop_flag = 1;
                mpCurrent_thread->pSleep_adr = mpCurrent_thread->pRead_adr[mpCurrent_thread->read_depth];
                mpCurrent_thread->sleep_timer = 1;
            }
            break;
        }
        case 166:
            d0 = RD();
            mEmc_result_reg = DAT_00552508[d0];
            break;
        case 167: {
            d0 = free_arg_get_int(this);
            d1 = RD();
            if (d1) {
                DAT_00552230[(unsigned int)d0 >> 5] |= 1 << (d0 & 0x1f);
            } else {
                DAT_00552230[(unsigned int)d0 >> 5] &= ~(1 << (d0 & 0x1f));
            }
            break;
        }
        case 168: {
            not_flag = RD();
            d4 = free_arg_get_int(this);
            d3 = RD();
            pCode_adr = (unsigned char *)&DAT_00552230[(unsigned int)d4 >> 5];
            result = (*(unsigned int *)pCode_adr & (1u << (d4 & 0x1f))) ? 1 : 0;
            if (!(result ^ not_flag)) {
                read_adr_jump(this, d3);
            }
            break;
        }
        case 169: {
            not_flag = RD();
            d4 = free_arg_get_int(this);
            d3 = RD();
            pCode_adr = (unsigned char *)&DAT_00552548[(unsigned int)d4 >> 5];
            result = (*(unsigned int *)pCode_adr & (1u << (d4 & 0x1f))) ? 1 : 0;
            if (!(result ^ not_flag)) {
                read_adr_jump(this, d3);
            }
            break;
        }
        default:
            if (mpCmd_prog_adr) {
                end_status = mpCmd_prog_adr(this, cmd);
                if (end_status) {
                    stop_flag = 1;
                }
            }
            break;
        }
        if (!resume_set_cancel && !mEmc_task_wait_flag) {
            mpCurrent_thread->pResume_adr = pCmd_adr;
        }
    }
    return end_status;
}

#endif
