// Recovered from c_salvo_check.cpp: move at 0x3b0010, 3064 bytes.
// que_set+point store wrapped in point_set/rate_set inlines, dead ret locals, Vu0FloatToInt in cases 0 and 1

// classSALVO_CHECK::move at 0x3b0010 (c_salvo_check.cpp), 3064 bytes.
// Runs every salvo check work, turns successful checks into audience
// points (with chain bonus and repeat reduction), queues them for the
// audience and counts down the chain and counter timers.

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

#include "include/vu0.h"

class classCHARACTER;

class classWEAPON {
public:
    unsigned char mAttr0;               // +0x000
    unsigned char _pad_1[0x397 - 1];
    signed char mRno;                   // +0x397
};

struct SALVO_ACT_INFO_TBL {
    float point;                        // +0x00
    signed char action_type;            // +0x04
    unsigned char _pad_5[3];
    signed char type;                   // +0x08
    unsigned char group;                // +0x09
    unsigned char _pad_a[2];
};

class SALVO_CHECK_WORK {
public:
    signed char be_flag;
    unsigned char id;
    signed char Rno0;
    signed char Rno1;
    short timer0;
    short timer1;
    classCHARACTER *pTarget;
    unsigned char check_id;
    unsigned char flag;
    signed char reserved[2];
    float pos[4];
    SALVO_CHECK_WORK *pPrev;
    SALVO_CHECK_WORK *pNext;
    signed char reserved2[8];
};

class SALVO_POINT_QUE {
public:
    unsigned char id;
    unsigned char chain;
    signed char action_type;
    signed char first_atck;
    int point;
};

struct SALVO_RECORD {
    unsigned short cnt:15;
    unsigned short flag:1;
};

struct SAVE_DATA {
    unsigned char _pad_0[0x410];
    SALVO_RECORD salvo[256];
};

extern unsigned int DAT_004b1d68 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1ac8[] __attribute__((section(".sdata")));
extern unsigned char DAT_004be304;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_00551410;
extern SALVO_ACT_INFO_TBL DAT_00495890[];
extern SALVO_ACT_INFO_TBL DAT_00483460[];
extern SAVE_DATA DAT_00551c00;
extern unsigned int DAT_00551a54[];

class classSALVO_CHECK {
public:
    unsigned int mChariot_salvo_flg_old;
    unsigned char mCage_flag;
    signed char mPl_damage_flag;
    signed char mPl_kill_flag;
    signed char reserved0[1];
    unsigned int mRoom_gimmick;
    unsigned char _pad106_4[4];
    SALVO_CHECK_WORK mSalvo_check_work[16];
    SALVO_CHECK_WORK *(mpSalvo_check_tag[256]);
    signed char mBe_flag;
    signed char mFirst_check_flag;
    signed char reserved1[2];
    short mChain_timer;
    short mChain_cnt;
    int mLast_point;
    signed char mPrev_ok_id;
    unsigned char mChop_counter;
    unsigned char mFracture_counter;
    signed char mFirst_atck_flag;
    unsigned char mFury_counter;
    unsigned char mThrow_hit_counter;
    signed char mLiftoff_timer;
    signed char mLiftoff_counter;
    signed char mInto_flame_timer;
    signed char mInto_flame_counter;
    signed char mPressed_timer;
    signed char mPressed_counter;
    unsigned char mThrow_in_counter;
    unsigned char mOm30_break_counter;
    signed char mDomino_timer;
    signed char mDomino_counter;
    unsigned char mDecius_nail_counter;
    unsigned char mBird_kill_counter;
    unsigned char mSalvo_kind_num;
    signed char mBed_of_nails_flag;
    unsigned char mSalvo_act_cnt[256];
    unsigned short mSalvo_reduce_cnt[256];
    unsigned int mResearch_mask_flag[8];
    classCHARACTER *mpPl_damage_target;
    classWEAPON *mpThrow_out_weapon;
    classWEAPON *mpBarca_rock_near;
    SALVO_POINT_QUE mSalvo_point_que[1][64];
    short mSalvo_point_stack_num[1];
    short mSalvo_point_next_timer;

    void move();
    void pl_trg_check();
    void em_trg_check();
    void om_trg_check();
    int send_salvo(int prio);
    SALVO_CHECK_WORK *salvo_check_work_open(int id, classCHARACTER *pTg);

    short chain_timer_max_get() {
        return (short)((DAT_004b1ac8[DAT_004be304] * 300) / 100);
    }
    int first_check(int id) {
        return (mSalvo_act_cnt[id] != 0) ^ 1;
    }
    SALVO_POINT_QUE *que_set(int prio, unsigned char id, int chain, signed char action_type, int first_atck) {
        SALVO_POINT_QUE *pQue;
        if (mSalvo_point_stack_num[prio] >= 64) {
            return 0;
        }
        pQue = &mSalvo_point_que[prio][mSalvo_point_stack_num[prio]];
        pQue->id = id;
        pQue->chain = chain;
        pQue->action_type = action_type;
        pQue->first_atck = first_atck;
        mSalvo_point_stack_num[prio]++;
        return pQue;
    }
    SALVO_POINT_QUE *point_set(int prio, unsigned char id, int chain, int first_atck, int point) {
        SALVO_POINT_QUE *pQue = que_set(prio, id, chain, 0, first_atck);
        if (pQue) {
            pQue->point = point;
        }
        return pQue;
    }
    SALVO_POINT_QUE *rate_set(int prio, unsigned char id, float rate, int first_atck) {
        SALVO_POINT_QUE *pQue = que_set(prio, id, 0, 1, first_atck);
        if (pQue) {
            *(float *)&pQue->point = rate;
        }
        return pQue;
    }
    void work_del(SALVO_CHECK_WORK *pWork) {
        if (pWork->be_flag) {
            if (pWork == mpSalvo_check_tag[pWork->check_id]) {
                mpSalvo_check_tag[pWork->check_id] = pWork->pNext;
            } else {
                if (pWork->pPrev) {
                    pWork->pPrev->pNext = pWork->pNext;
                }
                if (pWork->pNext) {
                    pWork->pNext->pPrev = pWork->pPrev;
                }
            }
        }
        pWork->be_flag = 0;
        pWork->pPrev = 0;
        pWork->pNext = 0;
    }
    void chain_cnt_up() {
        int ret;
        if (++mChain_cnt > 99) {
            mChain_cnt = 99;
        }
        ret = 0;
    }
    int point_reduce(int point, int id) {
        if (!mSalvo_act_cnt[id]) {
            point *= 2;
        } else {
            point /= mSalvo_reduce_cnt[id];
            if (point < 10) {
                point = 10;
            }
            if ((mSalvo_act_cnt[id] % 2) == 0) {
                if (mSalvo_reduce_cnt[id] < 0x8000) {
                    mSalvo_reduce_cnt[id] *= 2;
                }
            }
        }
        return point;
    }
    int point_bonus(SALVO_ACT_INFO_TBL *pInfo, int point) {
        int ret = 0;
        return Vu0FloatToInt(pInfo->point * (float)point);
    }
    void next_timer_set() {
        mSalvo_point_next_timer = (DAT_004ea16c & 4) ? 10 : 30;
    }
};

extern int (*DAT_004844e0[])(classSALVO_CHECK *, SALVO_CHECK_WORK *);

void classSALVO_CHECK::move()
{
    SALVO_CHECK_WORK *pWork;
    SALVO_ACT_INFO_TBL *pInfo_tbl;
    int i;
    int point;
    int result;
    int chain_reset_flag;
    int prio;

    if (!mBe_flag) {
        return;
    }
    mBed_of_nails_flag = 0;
    mPl_damage_flag = 0;
    mPl_kill_flag = 0;
    if (!(DAT_004ea16c & 4)) {
        pl_trg_check();
        em_trg_check();
        if (mRoom_gimmick & 0x1c) {
            om_trg_check();
        }
        for (i = 0; i < 256; i++) {
            for (pWork = mpSalvo_check_tag[i]; pWork; pWork = pWork->pNext) {
                chain_reset_flag = 0;
                if (!DAT_004844e0[pWork->id]) {
                    continue;
                }
                result = DAT_004844e0[pWork->id](this, pWork);
                switch (result) {
                case 0:
                    continue;
                case 2:
                    chain_reset_flag = 1;
                case 1:
                    if (DAT_00551410) {
                        pInfo_tbl = &DAT_00495890[pWork->id];
                    } else {
                        pInfo_tbl = &DAT_00483460[pWork->id];
                    }
                    switch (pInfo_tbl->action_type) {
                    case 0:
                        point = point_reduce(Vu0FloatToInt(pInfo_tbl->point), (unsigned char)pWork->id);
                        if (mChain_timer > 0) {
                            chain_cnt_up();
                        } else {
                            mChain_cnt = 1;
                        }
                        mChain_timer = chain_timer_max_get();
                        if (!point_set(0, pWork->id, mChain_cnt, first_check(pWork->id) ? 1 : 0, point)) {
                            send_salvo(0);
                            point_set(0, pWork->id, mChain_cnt, first_check(pWork->id) ? 1 : 0, point);
                            next_timer_set();
                        }
                        mLast_point = point;
                        break;
                    case 1:
                        point = point_bonus(pInfo_tbl, mLast_point);
                        if (mChain_timer > 0) {
                            chain_cnt_up();
                        } else {
                            mChain_cnt = 1;
                        }
                        mChain_timer = chain_timer_max_get();
                        if (!point_set(0, pWork->id, mChain_cnt, first_check(pWork->id) ? 1 : 0, point)) {
                            send_salvo(0);
                            point_set(0, pWork->id, mChain_cnt, first_check(pWork->id) ? 1 : 0, point);
                            next_timer_set();
                        }
                        mLast_point = point;
                        break;
                    case 2:
                        if (!rate_set(0, pWork->id, pInfo_tbl->point, first_check(pWork->id) ? 1 : 0)) {
                            send_salvo(0);
                            rate_set(0, pWork->id, pInfo_tbl->point, first_check(pWork->id) ? 1 : 0);
                            next_timer_set();
                        }
                        break;
                    }
                    if (chain_reset_flag) {
                        SALVO_CHECK_WORK *p;
                        int j;
                        mChain_timer = 0;
                        mChain_cnt = 1;
                        p = mSalvo_check_work;
                        for (j = 0; j < 16; j++, p++) {
                            if (p->be_flag && p->id == 7 && p->be_flag) {
                                work_del(p);
                            }
                        }
                    }
                    if (mSalvo_act_cnt[pWork->id] < 255) {
                        if (mSalvo_act_cnt[pWork->id] == 0) {
                            mSalvo_kind_num++;
                            switch (mSalvo_kind_num) {
                            case 20:
                                salvo_check_work_open(203, 0);
                                break;
                            case 30:
                                salvo_check_work_open(204, 0);
                                break;
                            case 40:
                                salvo_check_work_open(205, 0);
                                break;
                            }
                        }
                        mSalvo_act_cnt[pWork->id]++;
                    }
                    mPrev_ok_id = pWork->id;
                    if (DAT_00551c00.salvo[pWork->id].cnt < 9998) {
                        DAT_00551c00.salvo[pWork->id].cnt++;
                    } else {
                        DAT_00551c00.salvo[pWork->id].cnt = 9999;
                    }
                    DAT_00551a54[pWork->id >> 5] |= 1 << (pWork->id & 0x1f);
                case 3:
                    if (pWork->be_flag) {
                        work_del(pWork);
                    }
                    break;
                }
            }
        }
        mFirst_check_flag = 1;
    }
    for (prio = 0; prio < 1; prio++) {
        if (mSalvo_point_stack_num[prio] && mSalvo_point_next_timer <= 0) {
            if (send_salvo(prio)) {
                next_timer_set();
            }
            break;
        }
    }
    if (mSalvo_point_next_timer > 0) {
        mSalvo_point_next_timer--;
    }
    if (mChain_timer > 0) {
        mChain_timer--;
        if (mChain_timer <= 0) {
            mLast_point = 0;
        }
    } else {
        mLast_point = 0;
        mChain_cnt = 1;
    }
    if (mLiftoff_timer > 0) {
        if (--mLiftoff_timer <= 0) {
            mLiftoff_timer = 0;
            mLiftoff_counter = 0;
        }
    }
    if (mInto_flame_timer > 0) {
        if (--mInto_flame_timer <= 0) {
            mInto_flame_timer = 0;
            mInto_flame_counter = 0;
        }
    }
    if (mPressed_timer > 0) {
        if (--mPressed_timer <= 0) {
            mPressed_timer = 0;
            mPressed_counter = 0;
        }
    }
    if (mDomino_timer > 0) {
        if (--mDomino_timer <= 0) {
            mDomino_timer = 0;
            mDomino_counter = 0;
        }
    }
    mpThrow_out_weapon = 0;
    if (mpBarca_rock_near) {
        if ((mpBarca_rock_near->mAttr0 & 8) || mpBarca_rock_near->mRno != 6) {
            mpBarca_rock_near = 0;
        }
    }
    mChariot_salvo_flg_old = DAT_004b1d68;
}

#endif
