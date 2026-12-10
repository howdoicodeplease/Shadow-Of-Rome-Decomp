// Recovered from com_damage.cpp: Com_damage_backhold at 0x1c7310, 2444 bytes.
// Backhold damage state machine; switch case order reversed vs compare chain; motion1 != motion2 tested first.

// Recovered from com_damage.cpp: Com_damage_backhold at 0x1c7310, 2444 bytes.
// The character is held from behind. State 0 picks the hold type from the
// holder's kind, plays the caught motion and sets up the grip. State 1
// counts the grip frames; when they run out the weapons are dropped and
// state 2 follows at once. State 2 follows the holder's motion: some of
// the holder's motions map to a damage motion of our own (with sounds and
// blood for the stab ones), others start the throw. State 3 waits for the
// throw motion, takes the damage and launches the character; state 4 lets
// it fall until it lands; state 5 waits for the motion and reports the end.

#ifndef RECOVERED_COM_DAMAGE_BACKHOLD_CPP
#define RECOVERED_COM_DAMAGE_BACKHOLD_CPP

#include "include/vu0.h"

class classEMNPC_CORE;
class classOBJ_MODEL;
class classWEAPON;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(unsigned int motion, unsigned int attr);
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[45];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[88];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[44];
    int me0; // +0xe0
    unsigned char _pad_e4[312];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[36];
    float m244; // +0x244
    float m248; // +0x248
    unsigned char _pad_24c[184];
    short mWeight; // +0x304
    unsigned char _pad_306[124];
    short mLife; // +0x382
    unsigned char _pad_384[196];
    unsigned long m448; // +0x448
    unsigned char _pad_450[52];
    classCHARACTER *mpHold; // +0x484
    short mHold_count; // +0x488
    short mHold_count_max; // +0x48a
    signed char mHold_damage_flag; // +0x48c
    unsigned char _pad_48d[1];
    signed char mHold_disable_flag; // +0x48e
    unsigned char _pad_48f[33];
    float m4b0[4] __attribute__((aligned(16))); // +0x4b0
    unsigned char _pad_4c0[8];
    signed char mJump_flag; // +0x4c8
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[78];
    classWEAPON *mpWeapon_rh; // +0x51c
    classWEAPON *mpWeapon_lh; // +0x520
    unsigned char _pad_524[320];
    signed char mCom_damage_id; // +0x664
    signed char mCom_damage_type; // +0x665
    unsigned char _pad_666[2];
    signed char mCom_damage_rno0; // +0x668
    unsigned char _pad_669[10];
    signed char mCom_damage_last_hold_type; // +0x673
};

extern sceVu0FVECTOR DAT_004379f0[];
extern sceVu0FVECTOR DAT_00437a30[];
extern sceVu0FVECTOR DAT_00437a70[];

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" int com_damage_backhold_sub00(classCHARACTER *, classCHARACTER *);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int attr_get(classMOTION_SPLINE *, unsigned int);
extern "C" void hold_pos_init(classCHARACTER *, classCHARACTER *, float *);
extern "C" unsigned int Set_SOR_blood(classCHARACTER *, classWEAPON *, unsigned int, float *, unsigned short);
extern "C" unsigned int frame_no_org_set(classMOTION_SPLINE *, unsigned int, unsigned int);
extern "C" void hold_pos_move(classCHARACTER *, classOBJ_MODEL *, float *, int, int, int, unsigned char);
extern "C" void hold_pos_set(classCHARACTER *, classCHARACTER *);
extern "C" void com_damage_life_set(classCHARACTER *, int);
extern "C" void live_status_change_A(classEMNPC_CORE *);
extern "C" void Pos_set(classOBJ_MODEL *, float, float, float);
extern "C" void com_damage_change(classCHARACTER *, int, int, int);

int Com_damage_backhold(classCHARACTER *pCom)
{
    classCHARACTER *pHold_char;
    unsigned int ret_flag;
    int motion0;
    int motion1;
    int motion2;
    int frame0;
    unsigned int attr0;
    int flag;

    ret_flag = 0;
    pHold_char = pCom->mpHold;
    switch (pCom->mCom_damage_rno0) {
    case 0:
        switch (pCom->m448 & 7) {
        case 0:
            pCom->mCom_damage_type = 0;
            break;
        case 1:
            pCom->mCom_damage_type = 1;
            break;
        case 2:
            pCom->mCom_damage_type = 2;
            break;
        case 3:
            pCom->mCom_damage_type = 3;
            break;
        }
        com_wep_ex_motion_set(pCom, -1, 0);
        pCom->mpMotion_spline->frame_add_set(1355, 64);
        sceVu0CopyVector(pCom->m4b0, pCom->mPos);
        pCom->mHold_disable_flag = 1;
        pCom->mHold_count = 0;
        pCom->mHold_count_max = 4;
        pCom->mMuteki_flag = -1;
        pCom->mJump_flag = 3;
        pCom->mCom_damage_last_hold_type = 4;
        pCom->mCondition2 |= 1;
        pCom->mCom_damage_rno0++;
        break;
    case 1:
        if (++pCom->mHold_count >= pCom->mHold_count_max) {
            if (pCom->mpWeapon_rh) {
                throw_param_set(pCom->mpWeapon_rh, 3, 0);
            }
            if (pCom->mpWeapon_lh) {
                throw_param_set(pCom->mpWeapon_lh, 4, 0);
            }
            pCom->mCom_damage_rno0++;
            se_call_setid_com(0x0500050c, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
            se_call(0x162f0600, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
        }
    case 2:
        if (com_damage_backhold_sub00(pCom, pHold_char)) {
            break;
        }
        motion0 = motion_no_get(pHold_char->mpMotion_spline, 0);
        motion1 = motion_no_get(pCom->mpMotion_spline, 0);
        motion2 = -1;
        frame0 = frame_no_get(pHold_char->mpMotion_spline, 0);
        frame_no_get(pHold_char->mpMotion_spline, 2);
        attr0 = attr_get(pHold_char->mpMotion_spline, 0);
        attr_get(pHold_char->mpMotion_spline, 2);
        flag = 0;
        switch (motion0) {
        case 59:
        case 74:
        case 56:
            motion2 = 75;
            break;
        case 60:
        case 183:
        case 57:
            motion2 = 184;
            break;
        case 81:
            motion2 = 82;
            break;
        case 161:
            motion2 = 89;
            flag = 2;
            break;
        case 84:
        case 104:
            motion2 = 85;
            flag = 3;
            break;
        case 86:
        case 105:
            motion2 = 87;
            flag = 3;
            break;
        case 208:
        case 172:
            switch (pCom->mCom_damage_type) {
            case 0:
                motion2 = 157;
                break;
            case 1:
                motion2 = 171;
                break;
            case 2:
                motion2 = 157;
                break;
            case 3:
                motion2 = 157;
                break;
            }
            flag = 4;
            break;
        case 130:
            hold_pos_init(pCom, pHold_char, DAT_00437a30[pCom->mCom_damage_type]);
            if (pCom->mCom_damage_type == 0) {
                pCom->m244 = 15.0f;
                pCom->m248 = -18.0f;
                motion2 = 156;
            } else {
                pCom->m244 = 10.0f;
                pCom->m248 = -15.0f;
                motion2 = 113;
            }
            flag = 1;
            pCom->mCom_damage_rno0++;
            break;
        case 107:
            hold_pos_init(pCom, pHold_char, DAT_00437a30[pCom->mCom_damage_type]);
            pCom->m244 = 8.0f;
            pCom->m248 = -8.0f;
            motion2 = 114;
            flag = 1;
            pCom->mCom_damage_rno0++;
            break;
        }
        if (motion2 >= 0) {
            if (motion1 != motion2) {
                switch (flag) {
                case 3:
                    if (motion2 == 85) {
                        se_call_setid_com(0x0500090d, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
                        Set_SOR_blood(pCom, pHold_char->mpWeapon_rh, 0x200018, (float *)(pCom->me0 + 0x2b0), 0xffff);
                        se_call(0x02000400, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
                    }
                    if (motion2 == 87) {
                        se_call_setid_com(0x0700090d, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
                        Set_SOR_blood(pCom, pHold_char->mpWeapon_rh, 0x200019, (float *)(pCom->me0 + 0x2b0), 0xffff);
                        se_call(0x01000400, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
                    }
                case 0:
                case 4:
                    pCom->mpMotion_spline->frame_add_set(motion2 | 0x500 | (frame0 << 16), attr0);
                    break;
                case 1:
                    pCom->mpMotion_spline->frame_add_set(motion2 | 0x500 | (frame0 << 16), attr0 | 0x40800);
                    break;
                case 2:
                    pCom->mpMotion_spline->frame_add_set(motion2 | 0x500 | (frame0 << 16), attr0 | 0x800);
                    break;
                }
            } else {
                frame_no_org_set(pCom->mpMotion_spline, frame0 << 8, 0);
            }
        }
        pCom->mb2 = pHold_char->mb2;
        if (flag < 4) {
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold_char, DAT_004379f0[pCom->mCom_damage_type],
                          pCom->mHold_count_max, pCom->mHold_count, 255, 1);
        } else {
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold_char, DAT_00437a70[pCom->mCom_damage_type],
                          pCom->mHold_count_max, pCom->mHold_count, 255, 1);
        }
        break;
    case 3:
        if (com_damage_backhold_sub00(pCom, pHold_char)) {
            break;
        }
        hold_pos_set(pCom, pHold_char);
        if (pCom->mpMotion_spline->v1(0)) {
            switch (pCom->m448 & 7) {
            case 0:
                motion2 = 124;
                flag = 29;
                break;
            case 1:
            case 3:
                motion2 = 126;
                flag = 18;
                break;
            case 2:
                motion2 = 126;
                flag = 31;
                break;
            }
            pCom->mCom_damage_last_hold_type = 8;
            com_damage_life_set(pCom, pCom->mWeight * 3);
            if (pCom->mGroup == 2 && pCom->mLife < 0) {
                live_status_change_A((classEMNPC_CORE *)pCom);
            }
            pCom->mpMotion_spline->frame_add_set(motion2 | 0x300 | (flag << 16), 0x40840);
            Pos_set((classOBJ_MODEL *)pCom, 0.0f, pCom->m244, pCom->m248);
            pCom->mCom_damage_rno0++;
        }
        break;
    case 4:
        pCom->m244 -= 1.0f;
        Pos_set((classOBJ_MODEL *)pCom, 0.0f, pCom->m244, pCom->m248);
        if (pCom->m244 < 0.0f) {
            pCom->mHold_damage_flag = 0;
            pCom->mHold_disable_flag = 0;
            pCom->mJump_flag = 1;
            if ((pCom->m448 & 7) == 0) {
                pCom->mCom_damage_type = 1;
            } else {
                pCom->mCom_damage_type = 0;
            }
            switch (pCom->m448 & 7) {
            case 2:
                com_damage_change(pCom, 36, 2, -1);
                break;
            default:
                com_damage_change(pCom, 2, 2, 54);
                break;
            }
            pCom->mCom_damage_last_hold_type = 8;
        }
        pCom->mCondition2 |= 4;
        break;
    case 5:
        if (pCom->mpMotion_spline->v1(0)) {
            if (pCom->mLife < 0) {
                pCom->mCondition2 |= (4UL << 32) | 8;
            }
            ret_flag = 1;
        }
        break;
    }
    if (pCom->mCom_damage_id == 22 && pCom->mCom_damage_rno0 < 4) {
        pCom->mCondition2 |= 0x80;
    }
    return ret_flag;
}

#endif
