// Recovered from com_damage.cpp: Com_damage_silent_kill at 0x1c60d0, 1612 bytes.
// silent kill victim: grip, follow and kill effects

// Recovered from com_damage.cpp: Com_damage_silent_kill at 0x1c60d0, 1612 bytes.
// Victim side of the silent kill.  State 0 drops both weapons, picks the
// grip by kind and sets up a 4-step hold; state 1 steps into the grip and
// state 2 follows the killer (com_damage_silent_kill_sub00).  State 3 plays
// the kill effects at frames from the per-grip tables at 0x4b0b68 and
// 0x4b0b60, and returns 1 once the motion ends.

#ifndef RECOVERED_COM_DAMAGE_SILENT_KILL_CPP
#define RECOVERED_COM_DAMAGE_SILENT_KILL_CPP

#include "include/vu0.h"

class classEFFECT;
class classOBJ_MODEL;
class classWEAPON;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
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
    char *me0; // +0xe0
    unsigned char _pad_e4[312];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[390];
    short mSecall_check; // +0x3a6
    unsigned char _pad_3a8[160];
    unsigned long m448; // +0x448
    unsigned char _pad_450[52];
    classCHARACTER *m484; // +0x484
    short mHold_count; // +0x488
    short mHold_count_max; // +0x48a
    unsigned char _pad_48c[2];
    signed char mHold_disable_flag; // +0x48e
    unsigned char _pad_48f[33];
    float m4b0[4] __attribute__((aligned(16))); // +0x4b0
    unsigned char _pad_4c0[8];
    signed char mJump_flag; // +0x4c8
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[78];
    classWEAPON *m51c; // +0x51c
    classWEAPON *m520; // +0x520
    unsigned char _pad_524[320];
    signed char mCom_damage_id; // +0x664
    signed char mCom_damage_type; // +0x665
    unsigned char _pad_666[2];
    signed char mCom_damage_rno0; // +0x668
};

extern sceVu0FVECTOR DAT_00437ab0[];
extern unsigned short DAT_004b0b68[];
extern unsigned short DAT_004b0b60[] __attribute__((section(".sdata")));

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void hold_pos_init(classCHARACTER *, classCHARACTER *, float *);
extern "C" int com_damage_silent_kill_sub00(classCHARACTER *, classCHARACTER *);
extern "C" void hold_pos_set(classCHARACTER *, classCHARACTER *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern "C" classEFFECT *Set_all_tbl_efc_dir(unsigned short, unsigned int, float *, unsigned short, unsigned short);
extern "C" classEFFECT *Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" unsigned int Set_SOR_blood(classCHARACTER *, classWEAPON *, unsigned int, float *, unsigned short);
extern "C" classEFFECT *Set_all_tbl_efc_obj(unsigned short, classOBJ_MODEL *, float *, unsigned char, unsigned char, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

int Com_damage_silent_kill(classCHARACTER *pCom)
{
    classCHARACTER *pHold_char = pCom->m484;
    unsigned int motion0;
    int flag;
    unsigned int ret_flag = 0;

    switch (pCom->mCom_damage_rno0) {
    case 0:
        switch (pCom->m448 & 7) {
        case 0:
            com_wep_ex_motion_set(pCom, 4, 48);
            pCom->mCom_damage_type = 0;
            motion0 = 115;
            break;
        case 1:
            com_wep_ex_motion_set(pCom, 4, 6);
            pCom->mCom_damage_type = 1;
            motion0 = 246;
            break;
        case 2:
            com_wep_ex_motion_set(pCom, 4, 16);
            pCom->mCom_damage_type = 2;
            motion0 = 115;
            break;
        case 3:
            com_wep_ex_motion_set(pCom, 4, 96);
            pCom->mCom_damage_type = 3;
            motion0 = 115;
            break;
        }
        if (pCom->m51c != 0)
            throw_param_set(pCom->m51c, 3, 0);
        if (pCom->m520 != 0)
            throw_param_set(pCom->m520, 4, 0);
        pCom->mpMotion_spline->frame_set(motion0 | 0xa00, 64);
        sceVu0CopyVector(pCom->m4b0, pCom->mPos);
        pCom->mHold_disable_flag = 1;
        pCom->mHold_count = 0;
        pCom->mHold_count_max = 4;
        pCom->mMuteki_flag = -1;
        pCom->mJump_flag = 3;
        hold_pos_init(pCom, pHold_char, DAT_00437ab0[pCom->mCom_damage_type]);
        pCom->mCondition2 |= 1;
        pCom->mCom_damage_rno0++;
        break;
    case 1:
        pCom->mHold_count++;
        if (pCom->mHold_count >= pCom->mHold_count_max) {
            pCom->mHold_count = pCom->mHold_count_max;
            pCom->mCom_damage_rno0++;
        }
    case 2:
        flag = com_damage_silent_kill_sub00(pCom, pHold_char);
        if (flag == 0) {
            pCom->mb2 = pHold_char->mb2;
            hold_pos_set(pCom, pHold_char);
        } else if (flag > 0) {
            break;
        }
    case 3:
        switch (pCom->m448 & 7) {
        case 2:
            if (frame_no_get(pCom->mpMotion_spline, 0) == 75) {
                sceVu0FVECTOR pos = { 0.0f, -15.0f, -15.0f, 1.0f };
                sceVu0ApplyMatrix(pos, (float (*)[4])(pCom->me0 + 1024), pos);
                Set_all_tbl_efc_dir(87, 16384, pos, 0, pCom->mb2 + 2048);
            } else if (frame_no_get(pCom->mpMotion_spline, 0) == 115) {
                sceVu0FVECTOR pos = { 0.0f, -45.0f, -15.0f, 1.0f };
                sceVu0ApplyMatrix(pos, (float (*)[4])(pCom->me0 + 1024), pos);
                Set_all_tbl_efc_dir(87, 16384, pos, 0, pCom->mb2 + 2048);
            }
            break;
        case 0:
            if (DAT_004b0b68[pCom->mCom_damage_type] == frame_no_get(pCom->mpMotion_spline, 0))
                Set_all_tbl_efc_pos(85, 16384, (float *)(pCom->me0 + 560));
            break;
        case 1:
            if (DAT_004b0b68[pCom->mCom_damage_type] == frame_no_get(pCom->mpMotion_spline, 0))
                Set_SOR_blood(pCom, pHold_char->m51c, 0x201459, 0, pCom->mb2);
            if (DAT_004b0b68[pCom->mCom_damage_type] + 34 == frame_no_get(pCom->mpMotion_spline, 0))
                Set_all_tbl_efc_obj(86, (classOBJ_MODEL *)pCom, 0, 9, 9, 16384);
            if (DAT_004b0b68[pCom->mCom_damage_type] + 54 == frame_no_get(pCom->mpMotion_spline, 0))
                se_call(0xb000400, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
            break;
        default:
            if (DAT_004b0b68[pCom->mCom_damage_type] == frame_no_get(pCom->mpMotion_spline, 0))
                Set_SOR_blood(pCom, pHold_char->m51c, 0x201059, 0, 0xffff);
            if (DAT_004b0b68[pCom->mCom_damage_type] + 30 == frame_no_get(pCom->mpMotion_spline, 0)) {
                sceVu0FVECTOR pos = { 0.0f, 10.0f, 0.0f, 1.0f };
                Set_all_tbl_efc_obj(86, (classOBJ_MODEL *)pCom, pos, 8, 9, 16384);
            }
            if (DAT_004b0b68[pCom->mCom_damage_type] + 46 == frame_no_get(pCom->mpMotion_spline, 0))
                se_call(0xd000400, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
            break;
        }
        if (DAT_004b0b60[pCom->mCom_damage_type] == frame_no_get(pCom->mpMotion_spline, 0) && !(pCom->mSecall_check & 0x8000)) {
            se_call_setid_com(0x0100090f, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
            pCom->mSecall_check |= 0x8000;
        }
        if (pCom->mpMotion_spline->v1(0) != 0) {
            pCom->mCondition2 |= (36UL << 32) | 136;
            return 1;
        }
        break;
    }
    if (pCom->mCom_damage_id == 24 && pCom->mCom_damage_rno0 < 3)
        pCom->mCondition2 |= 0x80;
    return ret_flag;
}

#endif
