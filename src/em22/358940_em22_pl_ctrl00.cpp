// Recovered from em22.cpp: em22_pl_ctrl00 at 0x358940, 832 bytes.
// em22_pl_ctrl00

#ifndef RECOVERED_EM22_PL_CTRL00_CPP
#define RECOVERED_EM22_PL_CTRL00_CPP

#include "include/vu0.h"

struct VIB_WORK;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x540 - 0xa0];
    unsigned char m540;             // +0x540
};

struct EM22_FREE {
    unsigned char _pad_0[0x18];
    unsigned char mDamage_type;     // +0x18
    unsigned char _pad_19[5];
    unsigned char m1e;              // +0x1e
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    unsigned char *mpJnt;           // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x51c - 0x220];
    classWEAPON *mpWeapon[2];       // +0x51c
    unsigned char _pad_524[0x9a0 - 0x524];
    EM22_FREE mFree;                // +0x9a0
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[20];
    unsigned char mRno2; // +0x16
    unsigned char _pad_17[0x21c - 0x17];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    signed char m4cd;               // +0x4cd
    unsigned char _pad_4ce[0x584 - 0x4ce];
    classEMNPC_CORE *mpAux_control; // +0x584
    unsigned char _pad_588[0x665 - 0x588];
    signed char mCom_damage_type; // +0x665
    unsigned char _pad_666[0x6c2 - 0x666];
    unsigned char m6c2; // +0x6c2
};

extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));

extern "C" void com_damage_init(classCHARACTER *, int, int, int, int, signed char);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, signed char);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int Set_SOR_blood(classCHARACTER *, classWEAPON *, unsigned int, float *, unsigned short);
extern "C" int Pl_life_set(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void aux_control_end(classCHARACTER *, int);
extern "C" int com_damage_move(classCHARACTER *);

unsigned int em22_pl_ctrl00(classCHARACTER * pCom)
{
    sceVu0FVECTOR pos;
    classEMNPC_CORE * pEm;
    EM22_FREE * pFree;
    classWEAPON * pWep;

    pEm = pCom->mpAux_control;
    pFree = &pEm->mFree;
    switch (pCom->mRno2) {
    case 0:
        com_damage_init(pCom, 69, 0, 0, 0, 0);
        pCom->mRno2++;
    case 1:
        if (seq_get(pEm->mpMotion, 0) & 0xc0000000) {
            if (pCom->mCom_damage_type) {
                pCom->mCom_damage_type = pFree->mDamage_type;
            }
            if (seq_get(pEm->mpMotion, 0) & 0x80000000) {
                if (pEm) {
                    if (pEm->mpWeapon[0] == 0) {
                        se_call(0x362f0600, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
                    } else if (pEm->mpWeapon[0]->m540 == 0) {
                        se_call(0x18bc0600, (unsigned int)pEm->mpWeapon[0], pEm->mpWeapon[0]->mPos, 0, 0, 0);
                    } else {
                        se_call(0x36bc0600, (unsigned int)pEm->mpWeapon[0], pEm->mpWeapon[0]->mPos, 0, 0, 0);
                    }
                }
                pWep = pEm->mpWeapon[0];
                sceVu0CopyVector(pos, (float *)(pEm->mpJnt + 0x4f0));
            } else {
                if (pEm) {
                    if (pEm->mpWeapon[1] == 0) {
                        se_call(0x362f0600, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
                    } else if (pEm->mpWeapon[1]->m540 == 0) {
                        se_call(0x18bc0600, (unsigned int)pEm->mpWeapon[1], pEm->mpWeapon[1]->mPos, 0, 0, 0);
                    } else {
                        se_call(0x36bc0600, (unsigned int)pEm->mpWeapon[1], pEm->mpWeapon[1]->mPos, 0, 0, 0);
                    }
                }
                pWep = pEm->mpWeapon[1];
                sceVu0CopyVector(pos, (float *)(pEm->mpJnt + 0x530));
            }
            Set_SOR_blood(pCom, pWep, 9, pos, 0xffff);
            if (pCom->mGroup == 0) {
                set_common_vib(&DAT_004b1ba4, pCom->m6c2, 2, 1);
            }
            if (Pl_life_set(pCom, -20, 0)) {
                pCom->m4cd = -1;
                com_wep_ex_motion_set(pCom, 0, 0);
                pCom->mpMotion->set(0x1976, 64);
                pCom->mRno2++;
                return 0;
            }
        }
        if (com_damage_move(pCom)) {
            com_wep_ex_motion_set(pCom, 0, 0);
            aux_control_end(pCom, 0);
            pFree->m1e = 0;
        }
    case 2:
        if (pCom->mpMotion->end_check(0)) {
            frame_add_set(pCom->mpMotion, 0, 0);
            pCom->m4cd = 1;
            pCom->mCom_damage_type = 1;
            aux_control_end(pCom, 1);
            pFree->m1e = 0;
        }
        break;
    }
    return 0;
}

#endif
