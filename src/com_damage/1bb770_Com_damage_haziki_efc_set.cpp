// Recovered from com_damage.cpp: Com_damage_haziki_efc_set at 0x1bb770, 920 bytes.
// guard spark effect for a hit by weapon or fist

// Recovered from com_damage.cpp: Com_damage_haziki_efc_set at 0x1bb770, 920 bytes.
// Effects for a parried (haziki) blow.  The direction picks the right-hand
// (1) or left-hand (2) weapon; the effect point is the weapon (or its tip
// for an extended blade) or, unarmed, the hit's own point with the bare-hand
// sound id 47.  The guard material against the hit's kind then picks sparks,
// the clash effect or a punch smoke, and the guard sound.

#ifndef RECOVERED_COM_DAMAGE_HAZIKI_EFC_SET_CPP
#define RECOVERED_COM_DAMAGE_HAZIKI_EFC_SET_CPP

#include "include/vu0.h"

class classHIT;
class classEFFECT;

struct HIT_WORK {
    unsigned char _pad_0[32];
    float m20[4] __attribute__((aligned(16))); // +0x20
    unsigned char _pad_30[96];
    float m90[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[24];
    unsigned long mb8; // +0xb8
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId; // +0x2
    unsigned char _pad_3[141];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[26];
    unsigned short mba; // +0xba
    unsigned char _pad_bc[36];
    char *me0; // +0xe0
    unsigned char _pad_e4[972];
    unsigned char mHit[56]; // +0x4b0
    unsigned long m4e8; // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[1072];
    unsigned char mHit[236]; // +0x430
    classWEAPON *mpWeapon; // +0x51c
    classWEAPON *m520; // +0x520
    unsigned char _pad_524[281];
    unsigned char mCom_attack_work_no; // +0x63d
};

extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" unsigned long guard_material_get(classCHARACTER *, int);
extern "C" void Set_hit_particle(float *);
extern "C" void guard_se_call_main(classCHARACTER *, unsigned char, unsigned char);
extern "C" classEFFECT *Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" unsigned int Set_punch_smoke(float *, unsigned int);

void Com_damage_haziki_efc_set(classCHARACTER *pCom, int haziki_dir_flag)
{
    classWEAPON *pWep0 = pCom->mpWeapon;
    classWEAPON *pWep1 = pCom->m520;
    HIT_WORK *pHit;
    int id;
    unsigned long kind;
    sceVu0FVECTOR pos;

    switch (haziki_dir_flag) {
    case 1:
        if (pWep0 != 0) {
            if ((pHit = get_hit_work_adr((classHIT *)pWep0->mHit, pCom->mCom_attack_work_no)) != 0) {
            if ((pWep0->m4e8 & 0x400000) || pWep0->mba < 3)
                sceVu0CopyVector(pos, pWep0->mPos);
            else
                sceVu0CopyVector(pos, (float *)(pWep0->me0 + 240));
            id = pWep0->mId;
            } else {
                return;
            }
        } else {
            pHit = get_hit_work_adr((classHIT *)pCom->mHit, pCom->mCom_attack_work_no);
            id = 47;
            sceVu0CopyVector(pos, pHit->m20);
        }
        break;
    case 2:
        if (pWep1 != 0) {
            if ((pHit = get_hit_work_adr((classHIT *)pWep1->mHit, pCom->mCom_attack_work_no)) != 0) {
            sceVu0CopyVector(pos, pWep1->mPos);
            id = pWep1->mId;
            } else {
                return;
            }
        } else {
            pHit = get_hit_work_adr((classHIT *)pCom->mHit, pCom->mCom_attack_work_no);
            id = 47;
            sceVu0CopyVector(pos, pHit->m20);
        }
        break;
    default:
        return;
    }
    kind = pHit->mb8 & (7UL << 32);
    switch (guard_material_get(pCom, haziki_dir_flag)) {
    case 1UL << 32:
        if (kind == (4UL << 32))
            Set_hit_particle(pos);
        if (kind == (1UL << 32) || kind == (4UL << 32))
            guard_se_call_main(pCom, id, 1);
        break;
    case 2UL << 32:
        if (kind == (1UL << 32) || kind == (5UL << 32)) {
            guard_se_call_main(pCom, id, 1);
        } else if (kind == (4UL << 32)) {
            Set_all_tbl_efc_pos(11, 1024, pos);
            guard_se_call_main(pCom, id, 1);
        }
        break;
    case 3UL << 32:
        if (kind == (4UL << 32))
            Set_all_tbl_efc_pos(11, 1024, pos);
        if (kind != (3UL << 32)) {
            if (pCom->mCom_attack_work_no < 4)
                Set_punch_smoke(pHit->m90, 1);
            else
                Set_punch_smoke(pHit->m90, 2);
            guard_se_call_main(pCom, 47, 1);
        }
        break;
    case 4UL << 32:
        if (kind == (1UL << 32) || kind == (5UL << 32)) {
            Set_all_tbl_efc_pos(11, 1024, pos);
            guard_se_call_main(pCom, id, 1);
        }
        break;
    case 5UL << 32:
        if (kind == (1UL << 32) || kind == (4UL << 32)) {
            Set_all_tbl_efc_pos(11, 1024, pos);
            guard_se_call_main(pCom, id, 1);
        }
        break;
    }
}

#endif
