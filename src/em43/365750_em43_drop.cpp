// Recovered from em43.cpp: em43_drop at 0x365750, 668 bytes.
// big10 clean C

#ifndef RECOVERED_EM43_DROP_CPP
#define RECOVERED_EM43_DROP_CPP

// em43_drop  0x365750  (668 bytes)
// from em43.cpp.  em43 drops from its perch: with a weapon in hand it
// throws it at the target, turns round and lands; without one it throws
// the second weapon if it has it and lands.

class classCHARACTER;
class classEMNPC_CORE;
class classOBJ_MODEL;
class classWEAPON;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

struct EM43_FREE {
    unsigned char pad0[0x40];
    unsigned char m40;             // +0x40
    unsigned char pad41[0x60 - 0x41];
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x504 - 0x220];
    float mSpd_y_throw;                    // +0x504
    float mSpd_z_throw;                    // +0x508
    unsigned char _pad_50c[0x514 - 0x50c];
    classOBJ_MODEL * mpTarget;             // +0x514
    unsigned char _pad_518[4];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x739 - 0x524];
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM43_FREE mEmnpc_free;                 // +0x9a0
};

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" int weapon_throw_dir_set(classCHARACTER *, classOBJ_MODEL *, classWEAPON *, int);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void em_com_attack_horming(classEMNPC_CORE *, classOBJ_MODEL *, int);

unsigned char em43_drop(classEMNPC_EX * pEm)
{
    classWEAPON * pWep;

    pEm->mEmnpc_free.m40 = 3;
    switch (pEm->mEmnpc_rno1) {
    case 0:
        se_call(0x1643090d, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        pEm->mCondition |= 0x80000000;
        if (pEm->mpWeapon[0]) {
            pEm->mpMotion_spline->set(2566, 64);
            pEm->mEmnpc_rno1 = 10;
        } else {
            pEm->mpMotion_spline->set(2577, 64);
            pEm->mEmnpc_rno1 = 20;
        }
        break;
    case 10:
        if (frame_no_get(pEm->mpMotion_spline, 0) > 36) {
            pWep = pEm->mpWeapon[0];
            if (pWep) {
                weapon_throw_dir_set((classCHARACTER *)pEm, pEm->mpTarget, pWep, 0);
                pEm->mSpd_y_throw = 0.0f;
                pEm->mSpd_z_throw = 15.0f;
                throw_param_set(pWep, 0, pEm->mpTarget);
            }
            pEm->mEmnpc_rno1++;
        }
        em_com_attack_horming((classEMNPC_CORE *)pEm, pEm->mpTarget, 64);
        break;
    case 11:
        if (pEm->mpMotion_spline->end_check(0)) {
            pEm->mpMotion_spline->set(2, 80);
            pEm->mDir_y += 2048;
            pEm->mDir_y &= 0xfff;
            pEm->mEmnpc_rno1++;
        }
        break;
    case 12:
        if (pEm->mpMotion_spline->end_check(0))
            return 1;
        break;
    case 20:
        if (frame_no_get(pEm->mpMotion_spline, 0) > 24) {
            if (pEm->mpWeapon[1]) {
                throw_param_set(pEm->mpWeapon[1], -1, 0);
                pEm->mEmnpc_rno1++;
            }
        }
        em_com_attack_horming((classEMNPC_CORE *)pEm, pEm->mpTarget, 64);
        break;
    case 21:
        if (pEm->mpMotion_spline->end_check(0))
            return 1;
        break;
    }
    pEm->mCondition |= 0x800000000;
    return 0;
}

#endif
