// Recovered from wep_opt.cpp: Wp1c_prog at 0x26ea90, 856 bytes.
// group3 clean C

#ifndef RECOVERED_WP1C_PROG_CPP
#define RECOVERED_WP1C_PROG_CPP

// Wp1c_prog at 0x26ea90, 856 bytes: weapon 1c per-frame program. Step 0
// loads hit work 0 from the weapon table and sets up hit work 1; then,
// while lying on the ground (status 0), a strong hit on it knocks it
// away (status 6) in a random direction off the attacker.

#include "include/vu0.h"

class classHIT;
class classHIT_MAN;

struct HIT_OWNER {
    unsigned char _pad_0[0x30];
    unsigned long mFlag;            // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                  // +0x90
    float mPos_old[4];              // +0xa0
};

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x60 - 1];
    void *mpOwner;                  // +0x60
    unsigned char _pad_64[4];
    unsigned short mType;           // +0x68
    unsigned char _pad_6a[6];
    unsigned long mAttr;            // +0x70
    unsigned long mStatus;          // +0x78
    unsigned char _pad_80[8];
    HIT_OWNER *mpHit_owner;         // +0x88
    short mPower;                   // +0x8c
};

struct WEP_PARAM {
    unsigned char _pad_0[4];
    short mPower;                   // +0x4
    unsigned long mAttr;            // +0x8
    unsigned char _pad_10[0x28 - 0x10];
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x14 - 3];
    unsigned char mRno0;            // +0x14
    unsigned char _pad_15;
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0xb2 - 0x17];
    short mRot_y;                   // +0xb2
    unsigned char _pad_b4[0x244 - 0xb4];
    float m244;                     // +0x244
    float m248;                     // +0x248
    unsigned char _pad_24c[8];
    float m254;                     // +0x254
    float m258;                     // +0x258
    unsigned char _pad_25c[0x397 - 0x25c];
    signed char mParent_jnt_status; // +0x397
    signed char mParent_jnt_status_old; // +0x398
    unsigned char _pad_399[0x3e0 - 0x399];
    signed char mWep_hit_cancel_flag; // +0x3e0
    signed char mWep_hit_set_flag;  // +0x3e1
    unsigned char _pad_3e2[0x4b0 - 0x3e2];
    int mHit;                       // +0x4b0 (classHIT)
    unsigned char _pad_4b4[0x4e8 - 0x4b4];
    unsigned long m4e8;             // +0x4e8
    unsigned long m4f0;             // +0x4f0
    unsigned char mWep_throw_group; // +0x4f8
};

extern WEP_PARAM DAT_00451fc8[];
extern unsigned int DAT_004ec270;
extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));

extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void all_param_clear(classHIT *);
extern "C" int hit_entry(classHIT_MAN *, classHIT *);
extern "C" int Dir_get(float, float, float, float);
extern "C" void status_set(classWEAPON *, int);

#define HIT(p) ((classHIT *)&(p)->mHit)
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void Wp1c_prog(classWEAPON *pWep)
{
    HIT_WORK *pHit;
    HIT_OWNER *pOwner;
    unsigned long attr;

    if (pWep->mRno0 == 2) {
        return;
    }
    switch (pWep->mRno2) {
    case 0:
        get_hit_work_adr(HIT(pWep), 0)->mAttr = DAT_00451fc8[pWep->mId].mAttr;
        get_hit_work_adr(HIT(pWep), 0)->mPower = DAT_00451fc8[pWep->mId].mPower;
        get_hit_work_adr(HIT(pWep), 1)->mpOwner = pWep;
        get_hit_work_adr(HIT(pWep), 1)->mType = 0;
        get_hit_work_adr(HIT(pWep), 1)->mAttr = 0x10000000000UL;
        get_hit_work_adr(HIT(pWep), 1)->mPower = 0;
        pWep->mWep_hit_cancel_flag = 0;
        pWep->mRno2++;
    case 1:
        switch (pWep->mParent_jnt_status) {
        case 0:
            if (pWep->mParent_jnt_status_old != 0) {
                if (pWep->mParent_jnt_status_old == 4) {
                    pWep->mWep_hit_cancel_flag = 60;
                } else {
                    pWep->mWep_hit_cancel_flag = 0;
                }
            }
            get_hit_work_adr(HIT(pWep), 0)->mFlag = 0;
            get_hit_work_adr(HIT(pWep), 1)->mFlag = 1;
            get_hit_work_adr(HIT(pWep), 1)->mAttr = 0x10000002000UL;
            pHit = get_hit_work_adr(HIT(pWep), 1);
            if (pHit && pHit->mFlag && ((attr = pHit->mStatus) & 0x8000000000000000ULL)) {
                if ((attr & 0xf0000000000000ULL) && ((pOwner = pHit->mpHit_owner)->mFlag & 1)) {
                    pWep->mRot_y = (RAND_STEP() & 0xff) + (short)Dir_get(pOwner->mPos_old[0], pOwner->mPos_old[2], pOwner->mPos[0], pOwner->mPos[2]) + 128;
                    pWep->m244 = 10.0f;
                    pWep->m248 = 6.0f;
                    pWep->m254 = 0.8f;
                    pWep->m258 = 0.0f;
                    pWep->m4f0 = pWep->m4e8 & 0x7000;
                    pWep->mWep_throw_group = 7;
                    pWep->mWep_hit_cancel_flag = 3;
                    status_set(pWep, 6);
                }
                if (!(attr & 0x2000)) {
                    get_hit_work_adr(HIT(pWep), 1)->mAttr = 0x10000000000UL;
                }
            }
            break;
        case 6:
            get_hit_work_adr(HIT(pWep), 0)->mFlag = 1;
            get_hit_work_adr(HIT(pWep), 1)->mFlag = 0;
            break;
        default:
            get_hit_work_adr(HIT(pWep), 0)->mFlag = 0;
            get_hit_work_adr(HIT(pWep), 1)->mFlag = 0;
            break;
        }
    }
    all_param_clear(HIT(pWep));
    if (pWep->mWep_hit_cancel_flag) {
        if (pWep->mWep_hit_cancel_flag > 0) {
            pWep->mWep_hit_cancel_flag--;
        }
    } else {
        hit_entry(&DAT_004b1c08, HIT(pWep));
    }
    pWep->mWep_hit_set_flag = 0;
}

#endif
