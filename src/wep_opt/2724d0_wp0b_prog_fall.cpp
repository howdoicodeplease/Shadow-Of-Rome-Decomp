// Recovered from wep_opt.cpp: wp0b_prog_fall at 0x2724d0, 2892 bytes.
// group3 clean C

#ifndef RECOVERED_WP0B_PROG_FALL_CPP
#define RECOVERED_WP0B_PROG_FALL_CPP

// wp0b_prog_fall at 0x2724d0, 2888 bytes: weapon 0b thrown or dropped and
// falling, built like wpb7_prog_fall (0x26cc60). Step 0 sets up the adjust
// line, the torch fire and the throw sound (or a burning drop straight to
// step 3); step 1 arms the hit works; step 2 checks what hit work 0 struck
// (a solid result ends the throw, anything else deflects it); step 3
// moves the weapon while airborne or lays it down, with water splashes.

#include "include/vu0.h"

class classEFFECT;
class classOBJ_MODEL;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x5f];
    void *mpOwner;                  // +0x60
    short mDir;                     // +0x64
    unsigned char _pad_66[2];
    unsigned short mDamage;         // +0x68
    unsigned char _pad_6a[2];
    short mPower;                   // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;            // +0x70
    unsigned long mHit_attr;        // +0x78
    unsigned char mHit_type;        // +0x80
    unsigned char _pad_81[7];
    struct classWEAPON *mpHit_work; // +0x88
    short m8c;                      // +0x8c
    unsigned char _pad_8e[0x22];
    unsigned long mAttr2;           // +0xb0
};

struct WEP_ATTACK_PARAM_INIT_INDEX {
    unsigned char _pad_0[2];
    short m2;                       // +0x2
    unsigned char _pad_4[8];
    short mc;                       // +0xc
    unsigned char _pad_e[2];
    unsigned long m10;              // +0x10
    unsigned long m18;              // +0x18
    unsigned char _pad_20[8];
};

struct WEP_HIT_INIT_TBL {
    signed char mGroup;             // +0x0
    signed char mHit_num;           // +0x1
    signed char mTime_div;          // +0x2
    unsigned char _pad_3[5];
    float mRad0;                    // +0x8
    float mRad1;                    // +0xc
    sceVu0FVECTOR mPos0;            // +0x10
    sceVu0FVECTOR mPos1;            // +0x20
};

struct WEP_HIT_INIT_INDEX {
    int mNum;                       // +0x0
    WEP_HIT_INIT_TBL *mpTbl;        // +0x4
};

struct classWEAPON {
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x15 - 3];
    unsigned char mRno1;            // +0x15
    unsigned char _pad_16[0x19 - 0x16];
    unsigned char mSe_no;           // +0x19
    unsigned char mFire;            // +0x1a
    unsigned char _pad_1b[0x30 - 0x1b];
    unsigned long m30;              // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4] __attribute__((aligned(16)));     // +0x90
    float mOld_pos[4] __attribute__((aligned(16))); // +0xa0
    short mb0;                      // +0xb0
    short mb2;                      // +0xb2
    unsigned char _pad_b4[0x1c];
    char *md0;                      // +0xd0
    unsigned char _pad_d4[0xc];
    sceVu0FMATRIX *mpMat;           // +0xe0
    unsigned char _pad_e4[0x240 - 0xe4];
    float m240;                     // +0x240
    float m244;                     // +0x244
    float m248;                     // +0x248
    unsigned char _pad_24c[8];
    float m254;                     // +0x254
    float m258;                     // +0x258
    unsigned char _pad_25c[0x384 - 0x25c];
    classWEAPON *m384;              // +0x384
    classWEAPON *m388;              // +0x388
    unsigned char _pad_38c[0x399 - 0x38c];
    signed char m399;               // +0x399
    unsigned char _pad_39a[0x46];
    signed char m3e0;               // +0x3e0
    signed char m3e1;               // +0x3e1
    unsigned char _pad_3e2;
    unsigned char m3e3;             // +0x3e3
    unsigned char _pad_3e4[0xc];
    unsigned char mAdj_line[0xc0];  // +0x3f0
    unsigned char mHit[0x31];       // +0x4b0
    signed char mJump_flag;         // +0x4e1
    unsigned char _pad_4e2[6];
    unsigned long m4e8;             // +0x4e8
    unsigned char _pad_4f0[9];
    unsigned char mWep_blur_status; // +0x4f9
    unsigned char mWep_blur_flag;   // +0x4fa
    unsigned char _pad_4fb[0x55];
    signed char mWater_check;       // +0x550
};

extern WEP_ATTACK_PARAM_INIT_INDEX DAT_00451fc0[];
extern WEP_HIT_INIT_INDEX DAT_0042cdb0[];
extern unsigned char DAT_004c8ad0[];
extern float DAT_004c8b40[4];
extern float DAT_004594a0[];
extern unsigned char DAT_004b1c08[] __attribute__((section(".sdata")));
extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" float sqrtf(float);
extern "C" void init_indirect(void *, void *, void *, void *, void *);
extern "C" void all_param_clear(void *);
extern "C" HIT_WORK *hit_work_set(void *, int, int, int, void *, void *, void *, float, float, int, float);
extern "C" HIT_WORK *get_hit_work_adr(void *, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" int Effect_get_water_height(float *, float *);
extern "C" int Attack_result_check(unsigned long, unsigned long, unsigned int);
extern "C" int Get_sndatr_id(void *, float *, float);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" classEFFECT *Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);
extern "C" void Pos_set(classOBJ_MODEL *, float, float, float);
extern "C" float Vu0_distance(float *, float *);
extern "C" int hit_entry(void *, void *);
extern "C" void throw_dir_x_set(classWEAPON *);
extern "C" void status_set(classWEAPON *, int);
extern "C" void wp0b_scr_hit_param_set(classWEAPON *);
extern "C" unsigned int Set_torch_fire(float *ofs, classWEAPON *pPtr, unsigned char mat_no, unsigned char wait,
                                       unsigned char seq, short z_ofs, unsigned short radius, unsigned char seq2,
                                       float y_ofs);

void wp0b_prog_fall(classWEAPON *pWep)
{
    WEP_ATTACK_PARAM_INIT_INDEX *pWep_param;
    WEP_HIT_INIT_INDEX *pHit_index;
    WEP_HIT_INIT_TBL *pHit_tbl;
    HIT_WORK *pHit_wk;
    classWEAPON *pOther;
    unsigned long attr0;
    unsigned long attr1;
    int count;
    float water_height;
    sceVu0FVECTOR wep_pos;
    unsigned char req_no;
    unsigned char sndatr[4] __attribute__((aligned(16)));

    pWep_param = &DAT_00451fc0[pWep->mId];
    switch (pWep->mRno1) {
    case 0:
        init_indirect(pWep->mAdj_line, DAT_004c8ad0, (char *)pWep->mpMat + 112, pWep->mOld_pos, 0);
        switch (pWep->mFire & 0xf) {
        case 0:
            break;
        case 1:
        case 3:
            Set_torch_fire(DAT_004594a0, pWep, 0, 2, 7, -15, 4096, 0, 0.0f);
            break;
        case 2:
            break;
        }
        pWep->mWep_blur_status = 1;
        pWep->mWep_blur_flag = 3;
        pWep->mJump_flag = 1;
        if (pWep->m384) {
            pWep->m388 = pWep->m384;
        } else {
            pWep->m388 = pWep;
        }
        pWep->m384 = pWep;
        pWep->mOld_pos[0] -= pWep->m240 / 100.0f;
        pWep->mOld_pos[1] -= pWep->m244 / 100.0f;
        pWep->mOld_pos[2] -= pWep->m248 / 100.0f;
        throw_dir_x_set(pWep);
        switch (pWep->m388->mGroup) {
        case 0:
            se_call_setid_com(0x0c0c0600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
            break;
        case 2:
        case 1:
            se_call_setid_com(0x2a0c0600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
            break;
        }
        if (pWep->mFire & 0xf0) {
            pWep->m3e0 = -1;
            pWep->mRno1 = 3;
            pWep->mSe_no = (RAND_STEP() & 3) + 1;
            se_call((pWep->mSe_no << 24) | 0x180c00, (unsigned int)pWep, pWep->mPos, 0, 0, 0);
            break;
        }
        pWep->mRno1++;
    case 1:
        pHit_index = &DAT_0042cdb0[pWep->mId];
        if (pHit_index) {
            pHit_tbl = pHit_index->mpTbl;
            if (pHit_tbl) {
                for (count = 0; count < pHit_index->mNum; pHit_tbl++, count++) {
                    hit_work_set(pWep->mHit, count, pHit_tbl->mGroup, (int)pWep->m388, pWep->mpMat,
                                 pHit_tbl->mPos0, pHit_tbl->mPos1, pHit_tbl->mRad0, pHit_tbl->mRad1,
                                 pHit_tbl->mHit_num, pHit_tbl->mTime_div);
                }
            }
        }
        get_hit_work_adr(pWep->mHit, 0)->mpOwner = pWep->m388;
        get_hit_work_adr(pWep->mHit, 0)->mDamage = pWep_param->m2;
        get_hit_work_adr(pWep->mHit, 0)->mPower = 300;
        get_hit_work_adr(pWep->mHit, 0)->mHit_type = 8;
        get_hit_work_adr(pWep->mHit, 0)->mDir = pWep->mb2;
        get_hit_work_adr(pWep->mHit, 0)->mAttr = pWep_param->m10;
        get_hit_work_adr(pWep->mHit, 0)->mAttr2 = pWep_param->m18;
        get_hit_work_adr(pWep->mHit, 0)->m8c = pWep_param->mc;
        pWep->mWater_check = Effect_get_water_height(pWep->mPos, &water_height);
        pWep->mRno1++;
        break;
    case 2:
        if (pWep != get_hit_work_adr(pWep->mHit, 0)->mpOwner) {
            if ((pWep->m388->m30 & 0x1400000000UL) || Vu0_distance(pWep->mPos, pWep->m388->mpMat[8][3]) > 150.0f) {
                get_hit_work_adr(pWep->mHit, 0)->mpOwner = pWep;
            }
        }
        if ((pHit_wk = get_hit_work_adr(pWep->mHit, 0)) != 0 && pHit_wk->mFlag) {
            attr1 = pHit_wk->mHit_attr;
            attr0 = pHit_wk->mAttr;
            if ((attr1 & ((unsigned long)0x80000000 << 32)) && (attr1 & ((unsigned long)0xf00000 << 32))) {
                if (Attack_result_check(attr0, attr1, 0) > 1) {
                    pOther = pHit_wk->mpHit_work;
                    if (pOther->mGroup != 4 || !(pOther->m4e8 & 0x20000000)) {
                        pWep->m244 /= 100.0f;
                        pWep->m248 /= 100.0f;
                        pWep->m384 = pHit_wk->mpHit_work;
                        pWep->m3e0 = -1;
                        if (pOther->mGroup != 8 && !(pOther->mGroup == 2 && pOther->mId == 15)) {
                            if (pWep->m384->mGroup < 4) {
                                se_call_setid_com(0x180c0600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
                            } else {
                                se_call_setid_com(0x110c0600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
                            }
                        }
                        pWep->m399 = 8;
                        pWep->mJump_flag = 2;
                        pWep->mRno1 = 0;
                    } else {
                        get_hit_work_adr(pWep->mHit, 0)->mDamage = pWep_param->m2 / 4;
                        pWep->mb2 = (pWep->mb2 + ((RAND_STEP() & 0x3ff) + 1536)) & 0xfff;
                        pWep->m248 /= 4.0f;
                        pWep->m3e0 = 1;
                        pWep->mRno1++;
                        if (pOther->mGroup != 8 && !(pOther->mGroup == 2 && pOther->mId == 15)) {
                            se_call_setid_com(0x180c0600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
                        }
                    }
                } else {
                    get_hit_work_adr(pWep->mHit, 0)->mDamage = pWep_param->m2 / 4;
                    pWep->mb2 = (pWep->mb2 + ((RAND_STEP() & 0x3ff) + 1536)) & 0xfff;
                    pWep->m248 /= 4.0f;
                    pWep->m3e0 = 1;
                    pWep->mRno1++;
                }
            }
        }
    case 3:
        if (pWep->mJump_flag == 0) {
            if (pWep->mWater_check == 1) {
                sceVu0ApplyMatrix(wep_pos, *pWep->mpMat, (float *)(pWep->md0 + 272));
                if (wep_pos[1] > pWep->mPos[1]) {
                    sceVu0CopyVector(wep_pos, pWep->mPos);
                }
                Get_sndatr_id(sndatr, wep_pos, 5.0f);
                if (sndatr[0] == 5 || sndatr[0] == 6) {
                    req_no = 22;
                    se_call((req_no << 24) | (sndatr[0] << 16) | 0x800, (unsigned int)pWep, wep_pos, 0, 0, 0);
                    if (sndatr[0] == 5) {
                        pWep->mWater_check = -1;
                    } else {
                        pWep->mWater_check = -2;
                    }
                }
                pWep->mWater_check = Effect_get_water_height(pWep->mPos, &water_height);
                if (pWep->mWater_check == 1) {
                    wep_pos[1] = water_height;
                }
                Set_tbl_efc_pos(1, 5, 0x8000, wep_pos);
            }
            wp0b_scr_hit_param_set(pWep);
        } else {
            Pos_set((classOBJ_MODEL *)pWep, 0.0f, pWep->m244, pWep->m248);
            pWep->m244 -= pWep->m254;
            pWep->m248 -= pWep->m258;
            if (pWep->m248 < 0.0f) {
                pWep->m248 = 0.0f;
            }
            throw_dir_x_set(pWep);
            if ((pWep->m388 == 0 || pWep->m388->mGroup != 0) && !pWep->m3e3) {
                if (sqrtf((DAT_004c8b40[0] - pWep->mPos[0]) * (DAT_004c8b40[0] - pWep->mPos[0])
                        + (DAT_004c8b40[1] - pWep->mPos[1]) * (DAT_004c8b40[1] - pWep->mPos[1])
                        + (DAT_004c8b40[2] - pWep->mPos[2]) * (DAT_004c8b40[2] - pWep->mPos[2])) < 700.0f) {
                    se_call_setid_com(0x090c0600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
                    pWep->m3e3 = 1;
                }
            }
            if (pWep->mPos[1] < -1000.0f) {
                status_set(pWep, 13);
            }
        }
        if (pWep->mFire & 0xf0) {
            se_call((pWep->mSe_no << 24) | 0x180c00, (unsigned int)pWep, pWep->mPos, 4, 0, 0);
        }
        if (pWep->mWater_check >= 0) {
            sceVu0ApplyMatrix(wep_pos, *pWep->mpMat, (float *)(pWep->md0 + 272));
            if (wep_pos[1] > pWep->mPos[1]) {
                sceVu0CopyVector(wep_pos, pWep->mPos);
            }
            pWep->mWater_check = Effect_get_water_height(wep_pos, &water_height);
            if (pWep->mWater_check && wep_pos[1] < water_height) {
                req_no = 22;
                Get_sndatr_id(sndatr, wep_pos, 5.0f);
                se_call((req_no << 24) | (sndatr[0] << 16) | 0x800, (unsigned int)pWep, wep_pos, 0, 0, 0);
                if (sndatr[0] == 5) {
                    pWep->mWater_check = -1;
                } else {
                    pWep->mWater_check = -2;
                }
                wep_pos[1] = water_height;
                Set_tbl_efc_pos(1, 5, 0x8000, wep_pos);
            }
        }
        se_call_setid_com(0x090c0600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 4, 0, 0);
        break;
    }
    all_param_clear(pWep->mHit);
    {
        int c = pWep->m3e0;
        if (c != 0) {
            if ((signed char)c > 0) {
                pWep->m3e0 = c - 1;
            }
        } else {
            hit_entry(DAT_004b1c08, pWep->mHit);
        }
    }
    pWep->m3e1 = 0;
}

#endif
