// Recovered from em22.cpp: em22_attack_throw at 0x358c80, 440 bytes.
// em22_attack_throw: switch, case 2 falls into 3

#ifndef RECOVERED_EM22_ATTACK_THROW_CPP
#define RECOVERED_EM22_ATTACK_THROW_CPP

// em22_attack_throw (0x358c80): em22 throws its weapon at the target.
// Step 0 starts the throw motion, step 1 releases the weapon (direction,
// speed and throw parameters) from frame 30, step 2 re-enables guarding
// from frame 80, and step 3 waits for the motion to end. Homes in on the
// target meanwhile; returns 1 when done or when there is no target.

class classCHARACTER;
class classEMNPC_CORE;
class classOBJ_MODEL;
class classWEAPON;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int motion, int blend);
};

class EM22_FREE {
public:
    unsigned char _pad_0[0x19];
    unsigned char guard_flag;       // +0x19
    unsigned char _pad_1a[0x37 - 0x1a];
    unsigned char reaction_allow_flag; // +0x37
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x504 - 0x272];
    float mThrow_spd_xz;            // +0x504
    float mThrow_spd_y;             // +0x508
    unsigned char _pad_50c[0x514 - 0x50c];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x51c - 0x518];
    classWEAPON *mpWeapon;          // +0x51c
    unsigned char _pad_520[0x9a0 - 0x520];
    EM22_FREE mFree;                // +0x9a0
};

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" int weapon_throw_dir_set(classCHARACTER *, classOBJ_MODEL *, classWEAPON *, int);
extern "C" int weapon_throw_spd_set(classCHARACTER *, classOBJ_MODEL *, classWEAPON *, float *, float *);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void em_com_attack_horming(classEMNPC_CORE *, classOBJ_MODEL *, int);

unsigned char em22_attack_throw(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree = &pEm->mFree;
    classOBJ_MODEL * pTarget;
    classWEAPON * pWep;

    pEm->mCondition |= 0x800000000UL;
    pTarget = pEm->mpTarget;
    if (!pTarget) {
        return 1;
    }
    switch (pEm->mRno3) {
    case 0:
        pFree->reaction_allow_flag = 0;
        pFree->guard_flag = 0;
        com_wep_ex_motion_set((classCHARACTER *)pEm, 1, 0);
        pEm->mpMotion->set(0x50a6b, 64);
        pEm->mTimer0 = 0;
        pEm->mRno3++;
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) >= 30) {
            pWep = pEm->mpWeapon;
            if (pWep) {
                weapon_throw_dir_set((classCHARACTER *)pEm, pTarget, pWep, 0);
                weapon_throw_spd_set((classCHARACTER *)pEm, pTarget, pEm->mpWeapon, &pEm->mThrow_spd_xz, &pEm->mThrow_spd_y);
                throw_param_set(pWep, 0, pEm->mpTarget);
            }
            pEm->mRno3++;
        }
        break;
    case 2:
        if (frame_no_get(pEm->mpMotion, 0) >= 80) {
            pFree->guard_flag = 1;
            pEm->mRno3++;
        }
    case 3:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            return 1;
        }
        break;
    }
    em_com_attack_horming((classEMNPC_CORE *)pEm, pEm->mpTarget, 0x60);
    return 0;
}

#endif
