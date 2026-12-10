// Recovered from c_cockpit.cpp: check_round_items at 0x209c30, 9716 bytes.
// check_round_items: flag-free loop, per-continue pParam++, inline flag set

// classCOCKPIT::check_round_items at 0x209c30, 9716 bytes (c_cockpit.cpp).

#ifndef RECOVERED_CHECK_ROUND_ITEMS_CPP
#define RECOVERED_CHECK_ROUND_ITEMS_CPP

#include "include/vu0.h"

class classACT_ATR;
class classFADE_TASK;
class classMESSAGE;
class classSCENARIO;
class classWORK_CORE;
class classWORK_MAN;

class classOM {
public:
    unsigned char _pad_0[0x18];
    unsigned char mSwitch;          // +0x18
    unsigned char _pad_19;
    unsigned char mOm_flag;         // +0x1a
};

struct ACT_ATR_PARAM {
    unsigned char mType;            // +0x00
    unsigned char mSub;             // +0x01
    unsigned char _pad_2[0x10 - 2];
    classOM * mpObj;                // +0x10
    unsigned char _pad_14[0x30 - 0x14];
    float mPos[3];                  // +0x30
    int mDir;                       // +0x3c
    unsigned char _pad_40[0x66 - 0x40];
    unsigned char mAttr;            // +0x66
    unsigned char _pad_67[0x80 - 0x67];
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
};

class classCHARACTER {
public:
    unsigned char mBe_flag;         // +0x000
    unsigned char mGroup;           // +0x001
    unsigned char mId;              // +0x002
    unsigned char _pad_3[0x14 - 3];
    unsigned char mRno0;            // +0x014
    unsigned char mRno1;            // +0x015
    unsigned char mRno2;            // +0x016
    unsigned char mRno3;            // +0x017
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x020
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;             // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0x0b2
    unsigned char _pad_b4[0x300 - 0xb4];
    float mHeight;                  // +0x300
    unsigned char _pad_304[0x448 - 0x304];
    unsigned long mAttribute;       // +0x448
    unsigned char _pad_450[0x4ca - 0x450];
    signed char mCarry_flag;        // +0x4ca
    unsigned char _pad_4cb[0x514 - 0x4cb];
    classCHARACTER * mpTarget;      // +0x514
    unsigned char _pad_518[0x544 - 0x518];
    classWEAPON * mpHelmet;         // +0x544
    unsigned char _pad_548[0x588 - 0x548];
    ACT_ATR_PARAM * mpAct_atr_param; // +0x588
    unsigned char _pad_58c[0x5a8 - 0x58c];
    unsigned char mNeed_item[4][2]; // +0x5a8
    unsigned char _pad_5b0[0x690 - 0x5b0];
    unsigned int mRno_next;         // +0x690
    unsigned char _pad_694[0x696 - 0x694];
    unsigned char mItem_id;         // +0x696
    unsigned char mItem_num;        // +0x697
    unsigned char _pad_698[0x6b0 - 0x698];
    unsigned short mGet_flag;       // +0x6b0
    unsigned char _pad_6b2[0x6c2 - 0x6b2];
    unsigned char mPad_no;          // +0x6c2
    unsigned char _pad_6c3[0x6d0 - 0x6c3];
    short mHold_timer;              // +0x6d0
    unsigned char _pad_6d2[0x755 - 0x6d2];
    signed char mTalk_start_flag;   // +0x755
};

class classPLAYER : public classCHARACTER {
};

class classEMNPC_CORE : public classCHARACTER {
};

class ROUND_WORK {
public:
    unsigned int Type;
    int Id_Type;
    void * Addr;
    float Dist;
};

class classCOCKPIT {
public:
    unsigned char _pad_0[0x268];
    unsigned char mItem_num;        // +0x268
    signed char mItem_cnt;          // +0x269
    unsigned char _pad_26a[2];
    ROUND_WORK mRound_item[5];      // +0x26c
    unsigned char _pad_2bc[0x43ac - 0x2bc];
    unsigned char mRno0;            // +0x43ac
    unsigned char _pad_43ad[0x43d2 - 0x43ad];
    short mDisp_mes_id;             // +0x43d2
    unsigned char mPeep_door_move;  // +0x43d4
    unsigned char _pad_43d5[0x4405 - 0x43d5];
    unsigned char mSelect_anything; // +0x4405
    void check_round_items(void);
};

struct PAD_WORK {
    unsigned int trg;
    unsigned int rep;
    unsigned char _pad_8[60 - 8];
};

extern classCOCKPIT DAT_004ff610;
extern classWORK_MAN DAT_004e69e0;
extern classFADE_TASK DAT_00503b40;
extern classACT_ATR DAT_004e8080;
extern ACT_ATR_PARAM * DAT_004e8084;
extern ACT_ATR_PARAM * DAT_004e8094;
extern classSCENARIO DAT_00551c00;
extern unsigned int DAT_00552264[];
extern unsigned int DAT_00552230;
extern classMESSAGE DAT_004f0830;
extern PAD_WORK DAT_004bd318[];
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern unsigned short DAT_004be338;
extern int DAT_004be30c;
extern unsigned char DAT_004b0d20[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1c40 __attribute__((section(".sdata")));
extern unsigned char DAT_005039e0;
extern signed char DAT_005039e1;
extern unsigned char DAT_005039ec;

#define mess_wait_timer DAT_004b1c40
#define Cockpit DAT_004ff610

extern "C" float sqrtf(float);
extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" unsigned int fade_check(classFADE_TASK *);
extern "C" int near_act_atr_get(classACT_ATR *, float *, short, float, unsigned int);
extern "C" int Dir_diff_get(int, int);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" int Obstruct_check(classWORK_CORE *, float *, float *, unsigned int);
extern "C" short Dir_get(float, float, float, float);
extern "C" float Vu0_distance(float *, float *);
extern "C" unsigned char object_search_near(float, unsigned int);
extern "C" unsigned char stun_search_near(float, unsigned int);
extern "C" unsigned char talkable_search_near(float, unsigned int);
extern "C" unsigned char weapon_search_near(float, unsigned int);
extern "C" void Item_sort(classCOCKPIT *);
extern "C" unsigned int Pl_equip_exchange_param_set(classPLAYER *, classWEAPON *);
extern "C" void after_search_get_cloth(void);
extern "C" void helmet_steal_req(classEMNPC_CORE *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned char item_sub(classSCENARIO *, unsigned char, unsigned int, unsigned char);
extern "C" int Item_mess_set(unsigned char, int, unsigned int);
extern "C" unsigned char item_add(classSCENARIO *, unsigned char, unsigned int, unsigned char);
extern "C" int check_execute(classCHARACTER *, classCHARACTER *, unsigned char, unsigned char, unsigned short);
extern "C" void hit_trg_set_call(void);
extern "C" int Pl_wait_param_set(classPLAYER *, int);
extern "C" void peeping_mask(void);
extern "C" unsigned char item_check(classSCENARIO *, unsigned char, unsigned int);
extern "C" unsigned int Pl_pull_lever_param_set(classPLAYER *, classOM *);
extern "C" unsigned int Pl_tread_switch_param_set(classPLAYER *, classOM *);
extern "C" unsigned int Pl_roll_taru_param_set(classPLAYER *, void *);
extern "C" int Pl_equip_back_param_set(classPLAYER *);
extern "C" void com_damage_hold_param_set(classCHARACTER *, classCHARACTER *, int, int);
extern "C" unsigned char stun_search2(void);
extern "C" int queue_update(classMESSAGE *, short, unsigned char);

#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

static inline unsigned char pl_item_lv(void)
{
    int lv;

    if (pl_kind_is_main()) {
        return 0;
    }
    if (((DAT_004be338 >> 4) & 0xf) == 1) {
        lv = 1;
    } else {
        lv = 2;
    }
    return lv;
}

static inline void event_flag_set(unsigned int no)
{
    if (no) {
        DAT_00552264[no >> 5] |= 1 << (no & 31);
    }
}

static inline void round_item_clear(void)
{
    unsigned char j;

    for (j = 0; j < 1; j++) {
        Cockpit.mRound_item[j].Addr = 0;
        Cockpit.mRound_item[j].Type = 0;
        Cockpit.mRound_item[j].Id_Type = 0;
        Cockpit.mRound_item[j].Dist = 0.0f;
    }
    Cockpit.mItem_num = 0;
    DAT_005039e1 = -1;
    Cockpit.mItem_cnt = 0;
    DAT_005039e0 = 0;
}

static inline void round_act_set(classPLAYER * pPl, ACT_ATR_PARAM * pParam)
{
    if (Cockpit.mRound_item[0].Dist > Vu0_distance(pPl->mPos, pParam->mPos)) {
        int id_type = (pParam->mType << 8) | pParam->mSub;

        Cockpit.mRound_item[0].Type = 3;
        Cockpit.mRound_item[0].Id_Type = id_type;
        Cockpit.mRound_item[0].Addr = pParam;
        Cockpit.mRound_item[0].Dist = Vu0_distance(pPl->mPos, pParam->mPos);
        Cockpit.mItem_num = 1;
    }
}

#define ROUND_LAST() ((classCHARACTER *)Cockpit.mRound_item[Cockpit.mItem_num - 1].Addr)
#define ROUND_NOW() (Cockpit.mRound_item[Cockpit.mItem_cnt])

#define SEARCH_END()                                \
    {                                               \
        mRno0 = 0;                                  \
        DAT_004ea16c &= ~0x40000;                   \
        DAT_005039e1 = 127;                         \
        return;                                     \
    }

#define PL_ACT_SET(rno)                                                     \
    if (!(pPl->mAttribute & 0xc0)) {                                        \
        if (Pl_equip_back_param_set(pPl)) {                                 \
            pPl->mRno_next = pPl->mRno0 + (rno);                            \
        } else {                                                            \
            *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + (rno);              \
        }                                                                   \
    } else {                                                                \
        *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + (rno);                  \
    }

#define RNO_SET2(dst, c, a, b)     if (c) { dst = pPl->mRno0 + (a); } else { dst = pPl->mRno0 + (b); }

#define PL_ACT_SET2(c, a, b)     if (!(pPl->mAttribute & 0xc0)) {         if (Pl_equip_back_param_set(pPl)) {             RNO_SET2(pPl->mRno_next, c, a, b)         } else {             RNO_SET2(*(unsigned int *)&pPl->mRno0, c, a, b)         }     } else {         RNO_SET2(*(unsigned int *)&pPl->mRno0, c, a, b)     }

#define MESS_CLOSE()                                                        \
    {                                                                       \
        DAT_005039e1 = 127;                                                 \
        mRno0 = 0;                                                          \
        if (mDisp_mes_id != -1) {                                           \
            queue_update(&DAT_004f0830, mDisp_mes_id, 255);                 \
            mDisp_mes_id = -1;                                              \
        }                                                                   \
    }

void classCOCKPIT::check_round_items(void)
{
    classPLAYER * pPl;
    ACT_ATR_PARAM * pParam;
    int dir_diff;
    int hit_num;
    unsigned char i;
    unsigned char need_item_id;
    unsigned char need_flag;
    classCHARACTER * pChr;
    unsigned char pl_check;
    unsigned int rep;
    unsigned int trg;
    sceVu0FMATRIX mat0;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    classOM * pOm;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    need_flag = 1;
    if (!pPl) return;
    if (DAT_004ea16c & 0x8000000) return;
    if (fade_check(&DAT_00503b40) == 1) return;
    if (DAT_004ea16c & 0x100) {
        DAT_005039e1 = 127;
        mRno0 = 0;
        DAT_004ea16c &= ~0x40000;
        round_item_clear();
        return;
    }
    if (pPl->mCondition2 & 0x4fe) {
        DAT_005039e1 = 127;
        mRno0 = 0;
        DAT_004ea16c &= ~0x40000;
        round_item_clear();
        return;
    }
    if (DAT_004ea170 & 0x8000) {
        rep = 0;
        trg = 0;
    } else {
        rep = DAT_004bd318[pPl->mPad_no].rep;
        trg = DAT_004bd318[pPl->mPad_no].trg;
    }
    mSelect_anything = 0;
    switch (mRno0) {
    case 0:
        {
            unsigned char j;

            for (j = 0; j < 1; j++) {
                Cockpit.mRound_item[j].Addr = 0;
                Cockpit.mRound_item[j].Type = 0;
                Cockpit.mRound_item[j].Id_Type = 0;
                Cockpit.mRound_item[j].Dist = 0.0f;
            }
            Cockpit.mItem_cnt = 0;
            DAT_005039e1 = -1;
            DAT_005039e0 = 0;
            Cockpit.mItem_num = 0;
            DAT_005039ec = 0;
        }
        hit_num = near_act_atr_get(&DAT_004e8080, pPl->mPos, pPl->mDir_y, 0.0f, 0);
        if (hit_num) {
            pParam = DAT_004e8094;
            Cockpit.mRound_item[0].Dist = 1000.0f;
            for (i = 0; i < hit_num; i++) {
                switch (pParam->mType) {
                case 2:
                    switch (pParam->mSub) {
                    case 0:
                        if (ABS(Dir_diff_get(pPl->mDir_y, pParam->mDir)) <= 1664) { pParam++; continue; }
                        break;
                    case 1:
                        if (ABS(Dir_diff_get(pPl->mDir_y, pParam->mDir)) >= 384) { pParam++; continue; }
                        break;
                    case 2:
                        if (!(DAT_00552230 & 0x80000)) { pParam++; continue; }
                        if (pPl->mId & 0x10) {
                            dir_diff = ABS(Dir_diff_get(pPl->mDir_y, pParam->mDir));
                            if (pPl->mPos[1] > pParam->mPos[1]) {
                                if (dir_diff < 1024) break;
                                { pParam++; continue; }
                            } else {
                                if (dir_diff > 1024) break;
                                { pParam++; continue; }
                            }
                        }
                        { pParam++; continue; }
                    case 4:
                        if (!(DAT_00552230 & 0x100000)) { pParam++; continue; }
                        if (pPl->mId & 0x10) {
                            dir_diff = ABS(Dir_diff_get(pPl->mDir_y, pParam->mDir));
                            if (pPl->mPos[1] > pParam->mPos[1]) {
                                if (dir_diff < 1024) break;
                                { pParam++; continue; }
                            } else {
                                if (dir_diff > 1024) break;
                                { pParam++; continue; }
                            }
                        }
                        { pParam++; continue; }
                    case 14:
                        if (!pPl->mCarry_flag) {
                            if (sqrtf((pParam->mPos[0] - pPl->mPos[0]) * (pParam->mPos[0] - pPl->mPos[0])
                                      + (pParam->mPos[2] - pPl->mPos[2]) * (pParam->mPos[2] - pPl->mPos[2])) < 50.0f) {
                                sceVu0FVECTOR pos2 = { 0.0f, 0.0f, 150.0f, 1.0f };

                                sceVu0CopyVector(pos0, pPl->mPos);
                                pos0[1] += pPl->mHeight;
                                Vu0_make_matrix_Y(mat0, pPl->mDir_y);
                                sceVu0ApplyMatrix(pos1, mat0, pos2);
                                sceVu0AddVector(pos1, pos0, pos1);
                                if (Obstruct_check((classWORK_CORE *)pPl, pos1, pos0, 5)) { pParam++; continue; }
                                Vu0_make_matrix_Y(mat0, pPl->mDir_y - 224);
                                sceVu0ApplyMatrix(pos1, mat0, pos2);
                                sceVu0AddVector(pos1, pos0, pos1);
                                if (Obstruct_check((classWORK_CORE *)pPl, pos1, pos0, 5)) { pParam++; continue; }
                                Vu0_make_matrix_Y(mat0, pPl->mDir_y + 224);
                                sceVu0ApplyMatrix(pos1, mat0, pos2);
                                sceVu0AddVector(pos1, pos0, pos1);
                                if (!Obstruct_check((classWORK_CORE *)pPl, pos1, pos0, 5)) break;
                                { pParam++; continue; }
                            } else {
                                if (ABS(Dir_diff_get(pPl->mDir_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pParam->mPos[0], pParam->mPos[2]))) < 512) break;
                                { pParam++; continue; }
                            }
                        }
                        { pParam++; continue; }
                    }
                    break;
                case 0:
                case 4:
                case 6:
                case 7:
                case 10:
                case 11:
                    { pParam++; continue; }
                default:
                    { pParam++; continue; }
                case 8:
                    pOm = pParam->mpObj;
                    if (!(pOm->mOm_flag & 0x80) && (pPl->mCondition & 0x80)) {
                        pChr = (classCHARACTER *)pOm;
                    }
                    break;
                case 1:
                case 3:
                case 5:
                case 9:
                    break;
                }
                round_act_set(pPl, pParam);
                pParam++;
            }
        }
        Cockpit.mItem_num += object_search_near(100.0f, Cockpit.mItem_num);
        if (!DAT_005039ec) {
            if ((pPl->mId & 0xf0) == 0x10) {
                if (DAT_00552230 & 0x8000) {
                    Cockpit.mItem_num += stun_search_near(100.0f, Cockpit.mItem_num);
                }
                if (!DAT_005039ec && !(pPl->mCondition & 0x20000)) {
                    Cockpit.mItem_num += talkable_search_near(150.0f, Cockpit.mItem_num);
                    Cockpit.mItem_num += weapon_search_near(100.0f, Cockpit.mItem_num);
                }
            } else {
                Cockpit.mItem_num += talkable_search_near(150.0f, Cockpit.mItem_num);
                Cockpit.mItem_num += weapon_search_near(130.0f, Cockpit.mItem_num);
            }
        }
        Item_sort(&Cockpit);
        if (!Cockpit.mItem_num) {
            DAT_004ea16c &= ~0x40000;
            return;
        }
        if (DAT_004ea16c & 0x40000) {
            if (!(pPl->mCondition & 0x8000000000000UL)) {
                DAT_004ea16c &= ~0x40000;
                round_item_clear();
                return;
            }
            if ((pPl->mCondition & 0x80) && pPl->mHold_timer) {
                DAT_004ea16c &= ~0x40000;
                round_item_clear();
                return;
            }
        }
    case 1:
        if (!(DAT_004ea16c & 0x40000)) return;
        if (!(pPl->mCondition & 1)) return;
        mSelect_anything = 1;
        switch ((unsigned short)ROUND_NOW().Type) {
        case 1:
            if (!(mRound_item[i].Type & 0x80000000)) {
                classWEAPON * pWep = (classWEAPON *)ROUND_NOW().Addr;
                int wid = pWep->mId;
                if ((pPl->mId & 0x10) && (wid == 7 || wid == 9)) break;
                Pl_equip_exchange_param_set(pPl, (classWEAPON *)ROUND_NOW().Addr);
            }
            break;
        case 5:
            after_search_get_cloth();
            break;
        case 7: {
            classPLAYER * pPl2 = get_pl_work_adr(&DAT_004e69e0, 0, 0);
            if (pPl2 && ROUND_NOW().Addr && !(ROUND_NOW().Type & 0x80000000)) {
                Pl_equip_exchange_param_set(pPl2, ((classEMNPC_CORE *)ROUND_NOW().Addr)->mpHelmet);
                helmet_steal_req((classEMNPC_CORE *)ROUND_NOW().Addr);
                ((classEMNPC_CORE *)ROUND_NOW().Addr)->mpHelmet = 0;
            }
            break;
        }
        case 2:
            pChr = (classCHARACTER *)ROUND_NOW().Addr;
            if (pChr->mItem_id >= 8 && pChr->mItem_id < 11) {
                DAT_004be30c = DAT_004b0d20[pChr->mItem_id];
                if (DAT_004be30c == 19) {
                    se_call(0xb010d00, 22800, 0, 0, 0, 0);
                } else {
                    se_call(0xb040d00, 22800, 0, 0, 0, 0);
                }
                switch (pPl->mId) {
                case 17:
                    item_sub(&DAT_00551c00, pl_item_lv(), 10, 1);
                    break;
                case 19:
                    item_sub(&DAT_00551c00, pl_item_lv(), 9, 1);
                    break;
                case 20:
                    item_sub(&DAT_00551c00, pl_item_lv(), 8, 1);
                    break;
                case 16:
                    break;
                }
                DAT_004ea16c |= 0x100;
            } else {
                Item_mess_set(pChr->mItem_id, pChr->mItem_num, 0);
            }
            item_add(&DAT_00551c00, pl_item_lv(), pChr->mItem_id, pChr->mItem_num);
            event_flag_set(pChr->mGet_flag);
            pl_check = 2;
            check_execute(pChr, pPl, pl_check, 1, 0);
            break;
        case 3:
            switch (ROUND_NOW().Id_Type >> 8) {
            case 9:
                se_call(0x4000400, 22800, 0, 0, 0, 0);
            case 3:
            case 4:
            case 5:
                hit_trg_set_call();
                Pl_wait_param_set(pPl, -1);
                break;
            case 8:
                if (!ROUND_NOW().Addr) break;
                pChr = (classCHARACTER *)((ACT_ATR_PARAM *)ROUND_NOW().Addr)->mpObj;
                switch (pPl->mId & 0xf0) {
                case 0x10:
                    if (!(((classOM *)pChr)->mOm_flag & 0x80) && (pPl->mCondition & 0x80)) {
                        pl_check = 2;
                        check_execute(pChr, pPl, pl_check, 4, 0);
                        mRno0 = 7;
                        *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x1003300;
                        DAT_005039e1 = 5;
                        pPl->mpAct_atr_param = DAT_004e8084;
                        peeping_mask();
                        return;
                    }
                case 0:
                    for (i = 0; i < 4; i++) {
                        need_item_id = pChr->mNeed_item[i][0];
                        if (need_item_id) {
                            if (item_check(&DAT_00551c00, pl_item_lv(), need_item_id)) {
                                need_flag = 0;
                                break;
                            }
                            need_flag = 1;
                        }
                    }
                    switch (pPl->mId & 0xf0) {
                    case 0:
                        pl_check = 1;
                        break;
                    case 0x10:
                        pl_check = 2;
                        break;
                    default:
                        pl_check = 3;
                        break;
                    }
                    if (need_flag) {
                        if (check_execute(pChr, pPl, pl_check, 1, 0) != 1) {
                            break;
                        }
                    } else {
                        if (check_execute(pChr, pPl, pl_check, 2, need_item_id) != 1) break;
                    }
                    Pl_wait_param_set(pPl, -1);
                    break;
                }
                break;
            case 1:
                switch (ROUND_NOW().Id_Type & 0xff) {
                case 4:
                    switch (((ACT_ATR_PARAM *)ROUND_NOW().Addr)->mAttr) {
                    case 0:
                        pOm = ((ACT_ATR_PARAM *)ROUND_NOW().Addr)->mpObj;
                        if (check_execute((classCHARACTER *)pOm, pPl, 1, 1, 0) == 1) {
                            Pl_pull_lever_param_set(pPl, ((ACT_ATR_PARAM *)ROUND_NOW().Addr)->mpObj);
                        }
                        break;
                    case 1:
                        pOm = ((ACT_ATR_PARAM *)ROUND_NOW().Addr)->mpObj;
                        if (check_execute((classCHARACTER *)pOm, pPl, 1, 1, 0) == 1) {
                            Pl_tread_switch_param_set(pPl, ((ACT_ATR_PARAM *)ROUND_NOW().Addr)->mpObj);
                        }
                        break;
                    }
                    break;
                case 5:
                    Pl_roll_taru_param_set(pPl, ROUND_NOW().Addr);
                    break;
                case 1:
                    {
                        classOM * pSw = ((ACT_ATR_PARAM *)ROUND_NOW().Addr)->mpObj;
                        if (pSw) pSw->mSwitch = 1;
                    }
                    break;
                default:
                    if (!(mRound_item[i].Type & 0x80000000)) {
                        hit_trg_set_call();
                        Pl_wait_param_set(pPl, -1);
                    }
                    break;
                }
                break;
            case 2:
                pParam = (ACT_ATR_PARAM *)Cockpit.mRound_item[0].Addr;
                if (!pParam) break;
                pPl->mpAct_atr_param = pParam;
                switch (pParam->mSub) {
                case 0:
                    PL_ACT_SET(0x2200);
                    break;
                case 1:
                    PL_ACT_SET(0x1002200);
                    break;
                case 2:
                    dir_diff = ABS(Dir_diff_get(pPl->mDir_y, pParam->mDir));
                    if (pPl->mPos[1] > pParam->mPos[1]) {
                        if (dir_diff < 1024) {
                            PL_ACT_SET(0x1002400);
                        }
                    } else {
                        if (dir_diff > 1024) {
                            PL_ACT_SET(0x2400);
                        }
                    }
                    break;
                case 4:
                    dir_diff = ABS(Dir_diff_get(pPl->mDir_y, pParam->mDir));
                    if (pPl->mPos[1] > pParam->mPos[1]) {
                        if (dir_diff < 1024) {
                            PL_ACT_SET(0x1002300);
                        }
                    } else {
                        if (dir_diff > 1024) {
                            PL_ACT_SET(0x2300);
                        }
                    }
                    break;
                case 6:
                    if (pPl->mCarry_flag) break;
                    PL_ACT_SET2((pPl->mCondition & 0x80), 0x2001400, 0x2000f00);
                    break;
                case 7:
                    if (pPl->mCarry_flag) break;
                    PL_ACT_SET2((pPl->mCondition & 0x80), 0x1001400, 0x1000f00);
                    break;
                case 14:
                    if (pPl->mCarry_flag) break;
                    if (sqrtf((pParam->mPos[0] - pPl->mPos[0]) * (pParam->mPos[0] - pPl->mPos[0])
                              + (pParam->mPos[2] - pPl->mPos[2]) * (pParam->mPos[2] - pPl->mPos[2])) < 50.0f) {
                        *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x2500;
                    } else {
                        dir_diff = ABS(Dir_diff_get(pPl->mDir_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pParam->mPos[0], pParam->mPos[2])));
                        if (dir_diff < 512) {
                            *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x1002500;
                        }
                    }
                    break;
                case 15:
                    if (pPl->mCarry_flag) break;
                    *(unsigned int *)&pPl->mRno0 = ((pParam->mAttr + 2) << 24) + 0x2500 + pPl->mRno0;
                    break;
                default:
                    hit_trg_set_call();
                    break;
                }
                break;
            case 11:
                if (!(ROUND_LAST()->mCondition2 & 0x100000000UL)) SEARCH_END();
                mRno0 = 2;
                return;
            }
            break;
        case 4:
            se_call(0x4000400, 0x8889, 0, 0, 0, 0);
            ((classEMNPC_CORE *)ROUND_NOW().Addr)->mTalk_start_flag = 1;
            break;
        case 6: {
            classPLAYER * pPl2 = get_pl_work_adr(&DAT_004e69e0, 0, 0);
            classCHARACTER * pEm = (classCHARACTER *)ROUND_NOW().Addr;
            if (pPl2 && pEm && !(pPl2->mCondition & 0x2000000000UL) && (pEm->mCondition2 & 0x100000000UL)) {
                *(unsigned int *)&pPl2->mRno0 = pPl2->mRno0 + 0xb00;
                com_damage_hold_param_set(pPl2, pEm, 0, 0);
            }
            break;
        }
        }
        mRno0 = 0;
        DAT_004ea16c &= ~0x40000;
        round_item_clear();
        return;
    case 2:
        if (!(ROUND_LAST()->mCondition2 & 0x100000000UL)) SEARCH_END();
        if (mRound_item[Cockpit.mItem_cnt].Type & 0x80000000) return;
        pPl->mpTarget = (classCHARACTER *)ROUND_NOW().Addr;
        PL_ACT_SET(0x3200);
        Cockpit.mItem_num = stun_search2();
        mRno0 = 6;
        return;
    case 3:
        if (!(DAT_004ea16c & 0x40)) SEARCH_END();
        if (!(ROUND_LAST()->mCondition2 & 0x100000000UL)) SEARCH_END();
        if (trg & 0x10) {
            Cockpit.mItem_cnt++;
            if (Cockpit.mItem_cnt >= Cockpit.mItem_num) Cockpit.mItem_cnt = 0;
            mRno0 = 4;
            mess_wait_timer = 60;
            se_call(0x3000400, 0xfe00, 0, 0, 0, 0);
            return;
        }
        if (trg & 0x20) {
            Cockpit.mItem_cnt--;
            if (Cockpit.mItem_cnt < 0) Cockpit.mItem_cnt = Cockpit.mItem_num - 1;
            mess_wait_timer = 60;
            mRno0 = 4;
            se_call(0x3000400, 0xfe00, 0, 0, 0, 0);
            return;
        }
        if (trg & 1) {
            se_call(0x4000400, 0xfe00, 0, 0, 0, 0);
            mRno0 = 5;
        }
        if (trg & 2) {
            mRno0 = 0;
            Cockpit.mItem_cnt = 0;
            DAT_004ea16c &= ~0x40000;
            DAT_005039e1 = 127;
            se_call(0x6000400, 0xfe00, 0, 0, 0, 0);
            return;
        }
        break;
    case 4:
        if (!(DAT_004ea16c & 0x40)) SEARCH_END();
        if (!(ROUND_LAST()->mCondition2 & 0x100000000UL)) SEARCH_END();
        if (rep & 0x10) {
            Cockpit.mItem_cnt++;
            if (Cockpit.mItem_cnt >= Cockpit.mItem_num) Cockpit.mItem_cnt = 0;
            mess_wait_timer = 60;
            se_call(0x3000400, 0xfe00, 0, 0, 0, 0);
            return;
        }
        if (rep & 0x20) {
            Cockpit.mItem_cnt--;
            if (Cockpit.mItem_cnt < 0) Cockpit.mItem_cnt = Cockpit.mItem_num - 1;
            mess_wait_timer = 60;
            se_call(0x3000400, 0xfe00, 0, 0, 0, 0);
            return;
        }
        if (trg & 1) {
            se_call(0x4000400, 0xfe00, 0, 0, 0, 0);
            mRno0 = 5;
        }
        if (trg & 2) {
            mRno0 = 0;
            Cockpit.mItem_cnt = 0;
            DAT_004ea16c &= ~0x40000;
            DAT_005039e1 = 127;
            se_call(0x6000400, 0xfe00, 0, 0, 0, 0);
            return;
        }
        if (!mess_wait_timer) mRno0 = 3;
        mess_wait_timer--;
        return;
    case 5:
        if (!(ROUND_LAST()->mCondition2 & 0x100000000UL)) SEARCH_END();
        switch (ROUND_NOW().Id_Type >> 8) {
        case 0:
            DAT_005039e1 = 0;
            break;
        case 3:
            DAT_005039e1 = 3;
            break;
        case 4:
            DAT_005039e1 = 4;
            break;
        case 1:
            DAT_005039e1 = 1;
            break;
        case 2:
            DAT_005039e1 = 2;
            break;
        }
        mRno0 = 9;
        return;
    case 6:
        if (DAT_004ea16c & 0x40) mRno0 = 3;
        if (DAT_004ea16c & 2) SEARCH_END();
        if (!(ROUND_LAST()->mCondition2 & 0x100000000UL)) SEARCH_END();
        break;
    case 7:
        mRno0 = 8;
        peeping_mask();
        return;
    case 8:
        if (trg & 1) MESS_CLOSE();
        if (trg & 2) MESS_CLOSE();
        if (mPeep_door_move) {
            MESS_CLOSE();
            mPeep_door_move = 0;
        }
        peeping_mask();
        return;
    case 9:
        if (DAT_005039e1 == -1) {
            mRno0 = 0;
            DAT_004ea16c &= ~0x40000;
        }
        break;
    }
}

#endif
