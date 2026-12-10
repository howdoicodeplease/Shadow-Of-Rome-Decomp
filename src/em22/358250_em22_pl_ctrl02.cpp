// Recovered from em22.cpp: em22_pl_ctrl02 at 0x358250, 820 bytes.
// em22_pl_ctrl02

#ifndef RECOVERED_EM22_PL_CTRL02_CPP
#define RECOVERED_EM22_PL_CTRL02_CPP

#include "include/vu0.h"

class classHIT;
class classMOTION_SPLINE;
class classPLAYER;
class classSCREEN_EFFECT;
struct VIB_WORK;
struct HIT_WORK;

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
    unsigned char _pad_220[0x430 - 0x220];
    unsigned char mHit[0x51c - 0x430]; // +0x430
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
    unsigned char _pad_220[0x584 - 0x220];
    classEMNPC_CORE *mpAux_control; // +0x584
    unsigned char _pad_588[0x665 - 0x588];
    signed char mCom_damage_type; // +0x665
    unsigned char _pad_666[0x6c2 - 0x666];
    unsigned char m6c2; // +0x6c2
};

extern classSCREEN_EFFECT DAT_004e6980;
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));

extern "C" void com_damage_init(classCHARACTER *, int, int, int, int, signed char);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, signed char);
extern "C" void quake_on(classSCREEN_EFFECT *, unsigned char, unsigned short, unsigned short, unsigned short);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" unsigned int Set_SOR_blood(classCHARACTER *, classWEAPON *, unsigned int, float *, unsigned short);
extern "C" int Pl_life_set(classCHARACTER *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void aux_control_end(classCHARACTER *, int);
extern "C" int com_damage_move(classCHARACTER *);

unsigned int em22_pl_ctrl02(classCHARACTER * pCom)
{
    sceVu0FVECTOR pos;
    classEMNPC_CORE * pEm;
    EM22_FREE * pFree;
    HIT_WORK * pHit;
    unsigned char hit_no;

    pEm = pCom->mpAux_control;
    pFree = &pEm->mFree;
    switch (pCom->mRno2) {
    case 0:
        if (pFree->mDamage_type == 0) {
            com_damage_init(pCom, 71, 0, 0, 0, 0);
        } else {
            com_damage_init(pCom, 71, 1, 0, 0, 0);
        }
        pCom->mRno2++;
    case 1:
        switch (pCom->mCom_damage_type) {
        case 16:
        case 17:
            pFree->mDamage_type = pCom->mCom_damage_type;
        }
        if (seq_get(pEm->mpMotion, 0) & 0xc0000000) {
            if (pCom->mGroup == 0) {
                set_common_vib(&DAT_004b1ba4, pCom->m6c2, 2, 5);
                quake_on(&DAT_004e6980, 0, 0, 800, 20);
            }
            if (seq_get(pEm->mpMotion, 0) & 0x80000000) {
                hit_no = 1;
                if (pEm) {
                    if (pEm->mpWeapon[0] == 0) {
                        se_call(0x362f0600, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
                    } else if (pEm->mpWeapon[0]->m540 == 0) {
                        se_call(0x18bc0600, (unsigned int)pEm->mpWeapon[0], pEm->mpWeapon[0]->mPos, 0, 0, 0);
                    } else {
                        se_call(0x36bc0600, (unsigned int)pEm->mpWeapon[0], pEm->mpWeapon[0]->mPos, 0, 0, 0);
                    }
                }
                sceVu0CopyVector(pos, (float *)(pEm->mpJnt + 0x4f0));
            } else {
                hit_no = 2;
                if (pEm) {
                    if (pEm->mpWeapon[1] == 0) {
                        se_call(0x362f0600, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
                    } else if (pEm->mpWeapon[1]->m540 == 0) {
                        se_call(0x18bc0600, (unsigned int)pEm->mpWeapon[1], pEm->mpWeapon[1]->mPos, 0, 0, 0);
                    } else {
                        se_call(0x36bc0600, (unsigned int)pEm->mpWeapon[1], pEm->mpWeapon[1]->mPos, 0, 0, 0);
                    }
                }
                sceVu0CopyVector(pos, (float *)(pEm->mpJnt + 0x530));
            }
            pHit = get_hit_work_adr((classHIT *)pEm->mHit, hit_no);
            Set_SOR_blood(pCom, (classWEAPON *)pHit, 9, pos, 0xffff);
            if (Pl_life_set(pCom, -30, 0)) {
                frame_add_set(pCom->mpMotion, 0, 0);
                pCom->mCom_damage_type = 0;
                aux_control_end(pCom, 1);
                pFree->m1e = 0;
                return 1;
            }
        }
        if (com_damage_move(pCom)) {
            aux_control_end(pCom, 0);
            pFree->m1e = 0;
        }
        break;
    }
    return 0;
}

#endif
