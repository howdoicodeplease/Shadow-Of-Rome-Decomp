// Recovered from emfa.cpp: emfa_move_pick_up at 0x4021e0, 1520 bytes.
// jump speed is sqrt then 'spd -= 440' in place; the rno test uses an unsigned char inline

// Recovered from emfa.cpp: emfa_move_pick_up at 0x4021e0, 1520 bytes.
// emfa walks to a weapon and picks it up. It gives up (returns 1) when the
// weapon is gone or someone else holds it. State 0 picks the approach: a
// running jump when the weapon is close to its route, more than 250 away
// and roughly ahead, otherwise a walk (state 10). States 1 to 3 are the
// jump: a speed from the distance less 440 (clamped, over 27 frames), the flight
// along the facing direction, and the landing. State 10 walks to the weapon
// and, within 70, equips it and starts the pick-up attack; state 11 waits
// for that attack to end.

#ifndef RECOVERED_EMFA_MOVE_PICK_UP_CPP
#define RECOVERED_EMFA_MOVE_PICK_UP_CPP

#include "include/vu0.h"

class classCHARACTER;
class classEMNPC_CORE;
class classOBJ_MODEL;

class classWEAPON {
public:
    char pad0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    char pad1[0x397 - 0xa0];
    signed char mHold;              // +0x397
    char pad2[0x4e8 - 0x398];
    unsigned long mType;            // +0x4e8
};

struct EMFA_FREE {
    classWEAPON *mpWep;             // +0x0
    int m4;
    float mRoute_dist;              // +0x8
    short mc;
    short mRoute_dir;               // +0xe
    float mJump_spd;                // +0x10
    short m14;
    unsigned char m16;
    unsigned char mWalk;            // +0x17
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int);
    virtual void motion_set(int, int);
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad1[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    char pad1b[0xb2 - 0xa0];
    short mB2;                      // +0xb2
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    char pad4[0x73a - 0x220];
    unsigned char mEmnpc_rno2;      // +0x73a
    char pad5[0x9a0 - 0x73b];
    EMFA_FREE mFree;                // +0x9a0
};

extern float DAT_004232f0[];

extern "C" float FUN_0011f840(float, float);
extern "C" short Dir_ck(short, short, short);
extern "C" int com_wep_ex_motion_calc(classCHARACTER *, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" int Dir_move(short *, short, short);
extern "C" int weapon_equip_check(classCHARACTER *, classWEAPON *);
extern "C" void com_attack_init(classCHARACTER *, int, int, int);
extern "C" void em_com_attack_horming(classEMNPC_CORE *, classOBJ_MODEL *, int);
extern "C" int com_attack_move(classCHARACTER *);
extern "C" float sqrtf(float);

inline float SinF(int a)
{
    return DAT_004232f0[a & 0xfff];
}

inline float CosF(int a)
{
    return DAT_004232f0[(a + 1024) & 0xfff];
}

// True while the pick-up is still in its jump states (below 10).
inline int rno_jump(unsigned char rno)
{
    return rno < 10;
}

unsigned char emfa_move_pick_up(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree;
    classWEAPON *pWep;
    float dist;
    short dir;
    unsigned char result;

    pFree = &pEm->mFree;
    pWep = pFree->mpWep;
    if (pWep) {
        if (pWep->mHold && pEm->mEmnpc_rno2 < 10) {
            return 1;
        }
    } else if (!(pEm->mEmnpc_rno2 && rno_jump(pEm->mEmnpc_rno2))) {
        return 1;
    }
    switch (pEm->mEmnpc_rno2) {
    case 0:
        result = 0;
        dist = sqrtf((pEm->mPos[0] - pWep->mPos[0]) * (pEm->mPos[0] - pWep->mPos[0]) +
                     (pEm->mPos[2] - pWep->mPos[2]) * (pEm->mPos[2] - pWep->mPos[2]));
        if (pFree->mRoute_dist < 350.0f) {
            if ((pFree->mRoute_dir < 0 ? -pFree->mRoute_dir : pFree->mRoute_dir) < 256) {
                dir = (short)(FUN_0011f840(pWep->mPos[0] - pEm->mPos[0], pWep->mPos[2] - pEm->mPos[2]) * 651.8986206054688f);
                if (dist > 250.0f && Dir_ck(pEm->mB2, dir, 1536)) {
                    result = 1;
                }
            }
        }
        if (result) {
            com_wep_ex_motion_set((classCHARACTER *)pEm, com_wep_ex_motion_calc((classCHARACTER *)pEm, 0), 0);
            pEm->mpMotion_spline->motion_set(2786, 64);
            frame_add_set(pEm->mpMotion_spline, 288, 0);
            pEm->mEmnpc_rno2 = 1;
        } else {
            pFree->mWalk = 1;
            com_wep_ex_motion_set((classCHARACTER *)pEm, com_wep_ex_motion_calc((classCHARACTER *)pEm, 0), 0);
            pEm->mpMotion_spline->motion_set(2562, 64);
            frame_add_set(pEm->mpMotion_spline, 288, 0);
            pEm->mEmnpc_rno2 = 10;
        }
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 8) {
            float spd = 0.0f;

            if (pWep) {
                spd = sqrtf((pEm->mPos[0] - pWep->mPos[0]) * (pEm->mPos[0] - pWep->mPos[0]) +
                            (pEm->mPos[2] - pWep->mPos[2]) * (pEm->mPos[2] - pWep->mPos[2]));
                spd -= 440.0f;
                if (spd < -290.0f) {
                    spd = -290.0f;
                } else if (spd > 290.0f) {
                    spd = 290.0f;
                }
            }
            pFree->mJump_spd = spd / 27.0f;
            pEm->mEmnpc_rno2++;
        }
        if (pWep) {
            dir = (short)(FUN_0011f840(pWep->mPos[0] - pEm->mPos[0], pWep->mPos[2] - pEm->mPos[2]) * 651.8986206054688f);
            Dir_move(&pEm->mB2, dir + 2048, 64);
        }
        break;
    case 2:
        {
            float spd = pFree->mJump_spd;

            dir = pEm->mB2 + 2048;
            pEm->mPos[0] += spd * SinF(dir);
            pEm->mPos[2] += spd * CosF(dir);
        }
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 35) {
            pEm->mEmnpc_rno2++;
        }
        break;
    case 3:
        if (pEm->mpMotion_spline->end_check(0)) {
            pFree->mWalk = 1;
            com_wep_ex_motion_set((classCHARACTER *)pEm, com_wep_ex_motion_calc((classCHARACTER *)pEm, 0), 0);
            pEm->mpMotion_spline->motion_set(2562, 64);
            frame_add_set(pEm->mpMotion_spline, 336, 0);
            pEm->mEmnpc_rno2 = 10;
        }
        break;
    case 10:
        if (pWep) {
            if (pWep->mHold) {
                return 1;
            }
        } else {
            return 1;
        }
        if (sqrtf((pEm->mPos[0] - pWep->mPos[0]) * (pEm->mPos[0] - pWep->mPos[0]) +
                  (pEm->mPos[2] - pWep->mPos[2]) * (pEm->mPos[2] - pWep->mPos[2])) < 70.0f) {
            if (weapon_equip_check((classCHARACTER *)pEm, pWep)) {
                pEm->mEmnpc_rno2++;
                pEm->mCondition |= 0x2000000000000;
                com_attack_init((classCHARACTER *)pEm, 32, (pWep->mType & 3) == 2, 0);
            }
        }
        if (pEm->mpMotion_spline->end_check(0)) {
            com_wep_ex_motion_set((classCHARACTER *)pEm, com_wep_ex_motion_calc((classCHARACTER *)pEm, 0), 0);
            pEm->mpMotion_spline->motion_set(2562, 64);
            frame_add_set(pEm->mpMotion_spline, 336, 0);
        }
        em_com_attack_horming((classEMNPC_CORE *)pEm, (classOBJ_MODEL *)pWep, 96);
        break;
    case 11:
        if (com_attack_move((classCHARACTER *)pEm)) {
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            return 1;
        }
        break;
    }
    return 0;
}

#endif
