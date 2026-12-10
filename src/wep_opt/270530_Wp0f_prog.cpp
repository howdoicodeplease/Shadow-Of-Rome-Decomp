// Recovered from wep_opt.cpp: Wp0f_prog at 0x270530, 716 bytes.
// small clean C

// Wp0f_prog  0x270530  (716 bytes)
// Thrown weapon 0f in flight. On the first frame it sets up its screen
// line check and its attack hit from the weapon's attack table (thrower,
// power, direction, attributes; weapon 15 also stuns for 2000). In flight
// the hit stops counting as the thrower's once the thrower is down or more
// than 150 away, a hit on a breakable target breaks the weapon, and it
// moves with gravity. The hit is re-entered every frame unless cancelled.

#ifndef RECOVERED_WP0F_PROG_CPP
#define RECOVERED_WP0F_PROG_CPP

class classHIT;
class classHIT_MAN;
class classADJ_SCR_MAN;

struct WEP_ATTACK_PARAM_INIT_INDEX {
    char pad0[2];
    short mPower;                   // +0x2
    char pad4[0xc - 0x4];
    short mDamage;                  // +0xc
    char pade[0x10 - 0xe];
    unsigned long mAttr;            // +0x10
    unsigned long mAttr2;           // +0x18
    char pad20[0x28 - 0x20];
};

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x60 - 1];
    void *mpOwner;                  // +0x60
    short mDir;                     // +0x64
    char pad66[2];
    short mPower;                   // +0x68
    char pad6a[0x70 - 0x6a];
    unsigned long mAttr;            // +0x70
    unsigned long mHit_attr;        // +0x78
    unsigned char mType;            // +0x80
    char pad81;
    short mStun;                    // +0x82
    char pad84[0x8c - 0x84];
    short mDamage;                  // +0x8c
    char pad8e[0xb0 - 0x8e];
    unsigned long mAttr2;           // +0xb0
};

class classADJ_SCR_LINE {
public:
    void init_indirect(classADJ_SCR_MAN *pMan, float (*pos)[4], float (*old)[4], void *p);
};

class classCHARACTER {
public:
    char pad0[0x30];
    unsigned long mCondition2;      // +0x30
    char pad38[0xe0 - 0x38];
    float (*mpMtx)[4][4];           // +0xe0
};

class classWEAPON {
public:
    char pad0[2];
    unsigned char mId;              // +0x2
    char pad3[0x15 - 0x3];
    unsigned char mRno;             // +0x15
    char pad16[0x90 - 0x16];
    float mPos[4];                  // +0x90
    float mPos_old[4];              // +0xa0
    char padb0[2];
    short mDir_y;                   // +0xb2
    char padb4[0x244 - 0xb4];
    float mSpd_x;                   // +0x244
    float mSpd_z;                   // +0x248
    char pad24c[0x254 - 0x24c];
    float mGravity;                 // +0x254
    float mSpd_y;                   // +0x258
    char pad25c[0x384 - 0x25c];
    classCHARACTER *mpOwner;        // +0x384
    classCHARACTER *mpParent;       // +0x388
    char pad38c[0x3e0 - 0x38c];
    signed char mWep_hit_cancel_flag; // +0x3e0
    signed char mWep_hit_set_flag;  // +0x3e1
    char pad3e2[0x3f0 - 0x3e2];
    classADJ_SCR_LINE mScr_line;    // +0x3f0
    char pad3f1[0x4b0 - 0x3f1];
    int mHit;                       // +0x4b0 (classHIT)
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int no);
    void all_param_clear();
};

class classHIT_MAN {
public:
    int hit_entry(classHIT *pHit);
};

extern WEP_ATTACK_PARAM_INIT_INDEX DAT_00451fc0[];
extern unsigned char DAT_004c8ad0[];
extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));

float Vu0_distance(float *, float *);
class classOBJ_MODEL;
void Pos_set(classOBJ_MODEL *pObj, float x, float y, float z);
void wp0f_break_param_set(classWEAPON *pWep);

#define HIT(p) ((classHIT *)&(p)->mHit)

void Wp0f_prog(classWEAPON *pWep)
{
    WEP_ATTACK_PARAM_INIT_INDEX *pWep_param;
    HIT_WORK *pHit_wk;
    unsigned long attr0;

    pWep_param = &DAT_00451fc0[pWep->mId];
    switch (pWep->mRno) {
    case 0:
        pWep->mScr_line.init_indirect((classADJ_SCR_MAN *)DAT_004c8ad0, (float (*)[4])pWep->mPos, (float (*)[4])pWep->mPos_old, 0);
        if (pWep->mpOwner)
            pWep->mpParent = pWep->mpOwner;
        else
            pWep->mpParent = (classCHARACTER *)pWep;
        pWep->mpOwner = (classCHARACTER *)pWep;
        HIT(pWep)->get_hit_work_adr(0)->mpOwner = pWep->mpParent;
        HIT(pWep)->get_hit_work_adr(0)->mPower = pWep_param->mPower;
        HIT(pWep)->get_hit_work_adr(0)->mType = 8;
        HIT(pWep)->get_hit_work_adr(0)->mDir = pWep->mDir_y;
        HIT(pWep)->get_hit_work_adr(0)->mAttr = pWep_param->mAttr;
        HIT(pWep)->get_hit_work_adr(0)->mAttr2 = pWep_param->mAttr2;
        HIT(pWep)->get_hit_work_adr(0)->mDamage = pWep_param->mDamage;
        if (pWep->mId == 15)
            HIT(pWep)->get_hit_work_adr(0)->mStun = 2000;
        else
            HIT(pWep)->get_hit_work_adr(0)->mStun = 0;
        pWep->mRno++;
        break;
    case 1:
        if (pWep != HIT(pWep)->get_hit_work_adr(0)->mpOwner) {
            if ((pWep->mpParent->mCondition2 & (20UL << 32)) ||
                Vu0_distance(pWep->mPos, pWep->mpParent->mpMtx[8][3]) > 150.0f)
                HIT(pWep)->get_hit_work_adr(0)->mpOwner = pWep;
        }
        pHit_wk = HIT(pWep)->get_hit_work_adr(0);
        if (pHit_wk && pHit_wk->mFlag) {
            attr0 = pHit_wk->mHit_attr;
            if ((attr0 & 0x8000000000000000UL) && (attr0 & 0x00f0000000000000UL))
                wp0f_break_param_set(pWep);
        }
        Pos_set((classOBJ_MODEL *)pWep, 0.0f, pWep->mSpd_x, pWep->mSpd_z);
        pWep->mSpd_x -= pWep->mGravity;
        pWep->mSpd_z -= pWep->mSpd_y;
        if (pWep->mSpd_z < 0.0f)
            pWep->mSpd_z = 0.0f;
        break;
    }
    HIT(pWep)->all_param_clear();
    if (pWep->mWep_hit_cancel_flag) {
        if (pWep->mWep_hit_cancel_flag > 0)
            pWep->mWep_hit_cancel_flag--;
    } else {
        DAT_004b1c08.hit_entry(HIT(pWep));
    }
    pWep->mWep_hit_set_flag = 0;
}

#endif
