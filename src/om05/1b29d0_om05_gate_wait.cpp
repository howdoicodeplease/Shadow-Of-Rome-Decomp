// Recovered from om05.cpp: om05_gate_wait at 0x1b29d0, 1576 bytes.
// om05_gate_wait

#ifndef RECOVERED_OM05_GATE_WAIT_CPP
#define RECOVERED_OM05_GATE_WAIT_CPP

// om05_gate_wait at 0x1b29d0, 1576 bytes.

#include "include/vu0.h"

class classACT_ATR;
class classEFFECT;
class classLOCKON_MAN;
class classMESSAGE;
class classMODEL;
class classSCENARIO;
struct ACT_ATR_PARAM;

struct HIT_WORK {
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
};

struct VIB_WORK;

struct OM05_FREE {
    unsigned char _pad_0[0x14];
    ACT_ATR_PARAM *mpAtr;          // +0x14
    unsigned char _pad_18[2];
    short mSe_timer;               // +0x1a
};

class classOM {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;          // +0x1
    unsigned char mId;             // +0x2
    unsigned char _pad_3[17];
    unsigned char mRno0;           // +0x14
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char mFree0;          // +0x18
    unsigned char mFree1;          // +0x19
    unsigned char _pad_1a[0x50 - 0x1a];
    unsigned char mModel[0x90 - 0x50]; // +0x50
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x380 - 0xa0];
    short mLife_max;               // +0x380
    short mLife;                   // +0x382
    unsigned char _pad_384[0x430 - 0x384];
    unsigned char mHit[0xc];       // +0x430
    unsigned char mLockon[0x478 - 0x43c]; // +0x43c
    void * mpDamage_parent;        // +0x478
    unsigned char _pad_47c[0x4cd - 0x47c];
    signed char mMuteki_flag;      // +0x4cd
    unsigned char _pad_4ce[0x5a8 - 0x4ce];
    unsigned short mCheck_need_item[4]; // +0x5a8
    unsigned char _pad_5b0[0x780 - 0x5b0];
    unsigned char mOm_free[32];    // +0x780
};

extern classACT_ATR DAT_004e8080;
extern classSCENARIO DAT_00551c00;
extern classMESSAGE DAT_004f0830;
extern unsigned int DAT_00437550[];
extern unsigned int DAT_00552230[];
extern classLOCKON_MAN DAT_004e7080;
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));
extern unsigned short DAT_004be338;
extern unsigned char DAT_0055140f;
extern unsigned short DAT_004be2e8;
extern void *DAT_004e6e60;
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" ACT_ATR_PARAM * act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" unsigned char item_check(classSCENARIO *, unsigned char, unsigned int);
extern "C" int Item_mess_queue(unsigned char, unsigned int, unsigned int);
extern "C" unsigned char item_sub(classSCENARIO *, unsigned char, unsigned int, unsigned char);
extern "C" void set_parts_disp_control(void *, unsigned char, unsigned char, unsigned char);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, unsigned char, signed char);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
extern "C" int queue(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" int damage_check(classOM *, unsigned int, unsigned int);
extern "C" HIT_WORK * get_hit_work_adr(void *, int);
extern "C" classEFFECT * Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" int lockon_entry(classLOCKON_MAN *, void *, unsigned char);

inline bool game_mode_normal(void)
{
    unsigned short mode = (DAT_004be338 >> 4) & 0xf;
    return mode == 0 || mode == 3;
}

inline unsigned char item_mode(void)
{
    if (game_mode_normal()) return 0;
    return ((DAT_004be338 >> 4) & 0xf) == 1 ? 1 : 2;
}

inline unsigned char mess_type(void)
{
    return DAT_0055140f ? 3 : 0;
}

// Divides a homogeneous position by its w and sets w to 1.
inline void w_div(float *v)
{
    float ratio;
    ratio = 1.0f / v[3];
    v[0] *= ratio;
    v[1] *= ratio;
    v[2] *= ratio;
    v[3] = 1.0f;
}

void om05_gate_wait(classOM * pOm)
{
    OM05_FREE * pOf;
    int damage;
    unsigned char vib_size;
    sceVu0FVECTOR pos;

    pOf = (OM05_FREE *)pOm->mOm_free;
    switch (pOm->mRno3) {
    case 0:
        if (pOf->mpAtr == act_atr_check(&DAT_004e8080, 1, 1, 0, pOm->mFree0 & 3)) {
            if (pOm->mFree1 <= 0) {
                if (item_check(&DAT_00551c00, item_mode(), pOm->mCheck_need_item[0])) {
                    Item_mess_queue(pOm->mCheck_need_item[0], 1, 1);
                    item_sub(&DAT_00551c00, item_mode(), pOm->mCheck_need_item[0], 1);
                    set_parts_disp_control(pOm->mModel, pOm->mGroup, pOm->mId, 0);
                    set_common_vib(&DAT_004b1ba4, 0, 5, 1);
                    pOm->mRno0 = 1;
                    pOm->mRno1 = 1;
                    pOm->mRno2 = 1;
                    pOm->mRno3 = 0;
                    se_call(0x160c00, pOm, pOm->mPos, 0, 0, 0);
                    return;
                }
                queue(&DAT_004f0830, 726, mess_type(), 2);
                queue(&DAT_004f0830, pOm->mCheck_need_item[0], mess_type(), 2);
                queue(&DAT_004f0830, 728, mess_type(), 0);
            } else {
                queue(&DAT_004f0830, 721, mess_type(), 0);
            }
        }
        damage = damage_check(pOm, 0, 3);
        if (damage) {
            pOm->mMuteki_flag = 20;
            sceVu0CopyVector(pos, get_hit_work_adr(pOm->mHit, 0)->mPos);
            w_div(pos);
            Set_all_tbl_efc_pos(46, 2048, pos);
            pOm->mLife -= (short)damage;
            if (pOm->mFree1 == 0 && pOm->mLife < pOm->mLife_max * 2 / 3) {
                pOm->mFree1 = 1;
                set_parts_disp_control(pOm->mModel, pOm->mGroup, pOm->mId, 1);
                vib_size = 4;
            } else if (pOm->mFree1 == 1 && pOm->mLife < pOm->mLife_max / 3) {
                pOm->mFree1 = 2;
                set_parts_disp_control(pOm->mModel, pOm->mGroup, pOm->mId, 2);
                vib_size = 4;
            } else if (pOm->mFree1 == 2 && pOm->mLife < 0) {
                unsigned int no;
                pOm->mFree1 = 0;
                no = DAT_00437550[pOm->mFree0 & 3];
                DAT_00552230[no >> 5] |= 1 << (no & 31);
                pOm->mRno0 = 1;
                pOm->mRno1 = 1;
                pOm->mRno2 = 2;
                pOm->mRno3 = 0;
                Set_all_tbl_efc_pos(43, 2048, pos);
                vib_size = 6;
            } else {
                vib_size = 2;
            }
            if (vib_size >= 6)
                se_call(0x1050b00, pOm, pOm->mPos, 0, 0, 0);
            else
                se_call(0x50b00, pOm, pOm->mPos, 0, 0, 0);
            if (pOm->mpDamage_parent == DAT_004e6e60)
                set_common_vib(&DAT_004b1ba4, 0, 5, vib_size);
        }
        pOf->mSe_timer++;
        if (pOf->mSe_timer > 600) {
            if (DAT_004be2e8 == 135)
                se_call(0x2e120a00, pOm, pOm->mPos, 0, 0, 0);
            else
                se_call(0x2e110a00, pOm, pOm->mPos, 0, 0, 0);
            pOf->mSe_timer = RAND_STEP() % 128;
        }
        break;
    case 1:
        break;
    }
    lockon_entry(&DAT_004e7080, pOm->mLockon, 0);
}

#endif
