// Recovered from wep_opt.cpp: wpb7_prog_fall at 0x26cc60, 1676 bytes.
// Falling weapon b7; hit counter read into an int and compared as (signed char).

// Recovered from wep_opt.cpp: wpb7_prog_fall at 0x26cc60, 1676 bytes.
// Weapon b7 thrown or dropped and falling. Step 0 sets up the screen
// adjust line and the hit works from the weapon's tables, arms hit work 0
// as a falling-object hit and plays the throw sound. Step 1 checks what
// hit work 0 struck: a solid result knocks the speed down and ends the
// fall, anything else deflects it. Step 2 moves the weapon while it is
// airborne (and turns it to its travel direction) or lays it down once it
// landed, with splash sounds and effects for water at the tip and centre.

#ifndef RECOVERED_WPB7_PROG_FALL_CPP
#define RECOVERED_WPB7_PROG_FALL_CPP

#include "include/vu0.h"

class classADJ_SCR_LINE;
class classADJ_SCR_MAN;
class classEFFECT;
class classHIT;
class classHIT_MAN;
class classOBJ_MODEL;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x63];
    short mDir;                     // +0x64
    unsigned char _pad_66[2];
    short mDamage;                  // +0x68
    unsigned char _pad_6a[2];
    short mPower;                   // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;            // +0x70
    unsigned long mHit_attr;        // +0x78
    unsigned char mHit_type;        // +0x80
    unsigned char _pad_81[7];
    void *mpHit_work;               // +0x88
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

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[18];
    unsigned char mRno1;            // +0x15
    unsigned char _pad_16[0x7a];
    float mPos[4] __attribute__((aligned(16)));     // +0x90
    float mOld_pos[4] __attribute__((aligned(16))); // +0xa0
    short mb0;                      // +0xb0
    short mb2;                      // +0xb2
    unsigned char _pad_b4[0x1c];
    char *md0;                      // +0xd0
    unsigned char _pad_d4[0xc];
    sceVu0FMATRIX *mpMat;           // +0xe0
    unsigned char _pad_e4[0x160];
    float m244;                     // +0x244
    float m248;                     // +0x248
    unsigned char _pad_24c[8];
    float m254;                     // +0x254
    float m258;                     // +0x258
    unsigned char _pad_25c[0x128];
    void *m384;                     // +0x384
    unsigned char _pad_388[0x11];
    signed char m399;               // +0x399
    unsigned char _pad_39a[0x46];
    signed char m3e0;               // +0x3e0
    signed char m3e1;               // +0x3e1
    unsigned char _pad_3e2[0xe];
    unsigned char mAdj_line[0xc0];  // +0x3f0
    unsigned char mHit[0x31];       // +0x4b0
    signed char mJump_flag;         // +0x4e1
    unsigned char _pad_4e2[0x17];
    unsigned char mWep_blur_status; // +0x4f9
    unsigned char mWep_blur_flag;   // +0x4fa
    unsigned char _pad_4fb[0x55];
    signed char mWater_check;       // +0x550
};

extern WEP_ATTACK_PARAM_INIT_INDEX DAT_00451fc0[];
extern WEP_HIT_INIT_INDEX DAT_0042cdb0[];
extern unsigned char DAT_004c8ad0[];
extern unsigned char DAT_004b1c08[] __attribute__((section(".sdata")));
extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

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
extern "C" float Vu0_vector_length(float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int hit_entry(void *, void *);

void wpb7_prog_fall(classWEAPON *pWep)
{
    WEP_ATTACK_PARAM_INIT_INDEX *pWep_param;
    WEP_HIT_INIT_INDEX *pHit_index;
    WEP_HIT_INIT_TBL *pHit_tbl;
    HIT_WORK *pHit_wk;
    sceVu0FVECTOR fvec0;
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
        all_param_clear(pWep->mHit);
        pHit_index = &DAT_0042cdb0[pWep->mId];
        if (pHit_index) {
            pHit_tbl = pHit_index->mpTbl;
            if (pHit_tbl) {
                for (count = 0; count < pHit_index->mNum; pHit_tbl++, count++) {
                    hit_work_set(pWep->mHit, count, pHit_tbl->mGroup, (int)pWep, pWep->mpMat,
                                 pHit_tbl->mPos0, pHit_tbl->mPos1, pHit_tbl->mRad0, pHit_tbl->mRad1,
                                 pHit_tbl->mHit_num, pHit_tbl->mTime_div);
                }
            }
        }
        get_hit_work_adr(pWep->mHit, 0)->mDamage = pWep_param->m2;
        get_hit_work_adr(pWep->mHit, 0)->mPower = 300;
        get_hit_work_adr(pWep->mHit, 0)->mHit_type = 5;
        get_hit_work_adr(pWep->mHit, 0)->mDir = pWep->mb2;
        get_hit_work_adr(pWep->mHit, 0)->mAttr = pWep_param->m10;
        get_hit_work_adr(pWep->mHit, 0)->mAttr2 = pWep_param->m18;
        get_hit_work_adr(pWep->mHit, 0)->m8c = pWep_param->mc;
        pWep->mWep_blur_status = 1;
        pWep->mWep_blur_flag = 3;
        pWep->mJump_flag = 1;
        pWep->mRno1++;
        se_call_setid_com(0x0d000600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
        pWep->mWater_check = Effect_get_water_height(pWep->mPos, &water_height);
    case 1:
        if ((pHit_wk = get_hit_work_adr(pWep->mHit, 0)) != 0 && pHit_wk->mFlag) {
            attr1 = pHit_wk->mHit_attr;
            attr0 = pHit_wk->mAttr;
            if ((attr1 & ((unsigned long)0x80000000 << 32)) && (attr1 & ((unsigned long)0xf00000 << 32))) {
                if (Attack_result_check(attr0, attr1, 0) > 1) {
                    pWep->m244 /= 100.0f;
                    pWep->m248 /= 100.0f;
                    pWep->m384 = pHit_wk->mpHit_work;
                    pWep->m399 = 8;
                    pWep->mJump_flag = 2;
                    pWep->mRno1 = 0;
                    se_call_setid_com(0x1c000600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
                } else {
                    pWep->mb2 = (pWep->mb2 + ((RAND_STEP() & 0x3ff) + 1536)) & 0xfff;
                    pWep->m248 /= 4.0f;
                    se_call_setid_com(0x16000600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
                    pWep->mRno1++;
                }
                pWep->m3e0 = -1;
            }
        }
    case 2:
        if (pWep->mJump_flag == 0) {
            if (pWep->mWater_check == 1) {
                sceVu0ApplyMatrix(wep_pos, *pWep->mpMat, (float *)(pWep->md0 + 720));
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
            pWep->m244 = 0.0f;
            pWep->m248 = 0.0f;
            pWep->m384 = pWep;
            pWep->m399 = 8;
            pWep->mRno1 = 0;
        } else {
            Pos_set((classOBJ_MODEL *)pWep, 0.0f, pWep->m244, pWep->m248);
            pWep->m244 -= pWep->m254;
            pWep->m248 -= pWep->m258;
            if (pWep->m248 < 0.0f) {
                pWep->m248 = 0.0f;
            }
            fvec0[0] = pWep->mPos[0] - pWep->mOld_pos[0];
            fvec0[1] = 0.0f;
            fvec0[2] = pWep->mPos[2] - pWep->mOld_pos[2];
            pWep->mb0 = (Dir_get(0.0f, pWep->mOld_pos[1], Vu0_vector_length(fvec0), pWep->mPos[1]) - 1024) & 0xfff;
        }
        if (pWep->mWater_check >= 0) {
            sceVu0ApplyMatrix(wep_pos, *pWep->mpMat, (float *)(pWep->md0 + 720));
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
