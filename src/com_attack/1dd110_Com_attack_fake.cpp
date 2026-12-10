// Recovered from com_attack.cpp: Com_attack_fake at 0x1dd110, 736 bytes.
// frame_no_get first in compare; motion = low | 0xa00

// Recovered from com_attack.cpp: Com_attack_fake at 0x1dd110, 736 bytes.
// Feint: state 0 sets condition bit 31, plays the feint voice (group-dependent
// id) and starts motion 0xa40 (timer 14) or, with a damage type, 0xaa0
// (timer 17), then falls into state 1.  Once the frame passes the timer, an
// effect model is allocated at the m-e0 joint lifted 80 units and its sound
// plays.  State 2 switches to motion 381 when the feint ends, turning the
// character round with a damage type; a crouching player ends the attack
// there.  State 3 returns 1 when the motion ends.

#ifndef RECOVERED_COM_ATTACK_FAKE_CPP
#define RECOVERED_COM_ATTACK_FAKE_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classPLAYER;
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[24];
    unsigned char m18; // +0x18
    unsigned char _pad_19[119];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[736];
    void *m380; // +0x380
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[29];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[88];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[44];
    char *me0; // +0xe0
    unsigned char _pad_e4[312];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[1026];
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[64];
    signed char mCom_damage_type; // +0x665
};

extern char DAT_004e69e0[];

extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" classOBJ_MODEL *malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void null_dir_y_hosei(classMOTION_SPLINE *, short);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);
extern "C" unsigned int Pl_crouch_ck(classPLAYER *);
extern "C" void com_attack_param_set(classCHARACTER *);

int Com_attack_fake(classCHARACTER *pCom)
{
    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        if (pCom->mGroup == 0)
            se_call_setid_com(0x1000050a, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
        else
            se_call_setid_com(0x1000090a, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
        com_attack_param_init(pCom, 0, 6);
        pCom->mCom_attack_rno0++;
        com_wep_ex_motion_set(pCom, 0, 0);
        {
            int mot;
            if (pCom->mCom_damage_type == 0) {
                pCom->mCom_attack_timer = 14;
                mot = 0x40;
            } else {
                pCom->mCom_attack_timer = 17;
                mot = 0xa0;
            }
            pCom->mpMotion_spline->frame_add_set(mot | 0xa00, 64);
        }
    case 1:
        if (frame_no_get(pCom->mpMotion_spline, 0) > (unsigned int)pCom->mCom_attack_timer) {
            classOBJ_MODEL *pObj = malloc((classWORK_MAN *)DAT_004e69e0, 12, 7, 2, 0);
            if (pObj != 0) {
                pObj->m380 = pCom;
                pObj->m18 = 1;
                sceVu0CopyVector(pObj->mPos, (float *)(pCom->me0 + 0x30));
                pObj->mPos[1] += 80.0f;
                se_call(0x0e000400, (unsigned int)pCom, pObj->mPos, 0, 0, 0);
            }
            pCom->mCom_attack_rno0++;
        }
        pCom->mCondition2 |= 8;
        break;
    case 2:
        if (pCom->mpMotion_spline->v1(0) != 0) {
            pCom->mpMotion_spline->frame_add_set(381, 64);
            if (pCom->mCom_damage_type != 0) {
                null_dir_y_hosei(pCom->mpMotion_spline, (pCom->mb2 + 0x800) & 0xfff);
                move_sub_rotate_y(pCom->mpMotion_spline, 0x800, 0);
            }
            if (pCom->mGroup == 0 && Pl_crouch_ck((classPLAYER *)pCom) != 0) {
                pCom->mCondition |= 0x80;
                return 1;
            }
            pCom->mCom_attack_rno0++;
        }
        pCom->mCondition2 |= 8;
        break;
    case 3:
        if (pCom->mpMotion_spline->v1(0) != 0)
            return 1;
        break;
    }
    com_attack_param_set(pCom);
    return 0;
}

#endif
