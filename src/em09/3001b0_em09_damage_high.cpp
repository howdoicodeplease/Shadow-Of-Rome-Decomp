// Recovered from em09.cpp: em09_damage_high at 0x3001b0, 828 bytes.
// group1 clean C

#ifndef RECOVERED_EM09_DAMAGE_HIGH_CPP
#define RECOVERED_EM09_DAMAGE_HIGH_CPP

// Recovered from em09.cpp: em09_damage_high at 0x3001b0, 828 bytes.
// Knocked into the air: faces away from (0x381) or toward (0x380) the hit,
// sets the fall speed (+0x248) and rise speed (+0x244) from the hit level
// (+0x46e) and the move speed ratio, plays two hit sounds, then rises while
// slowing down by 1 a frame. Once grounded (+0x4c8 cleared) it lands, and
// when the landing motion ends goes to main state 4.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int blend);
    unsigned int frame_no_get(unsigned int no);
    void frame_add_set(int frame, unsigned int blend);
    unsigned char _pad_4[0x34 - 4];
    unsigned int mFlag;             // +0x34
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[3];                  // +0x90
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir;                     // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x244 - 0x220];
    float mSpd_y;                   // +0x244
    float mSpd_z;                   // +0x248
    unsigned char _pad_24c[0x304 - 0x24c];
    short mSpd_div;                 // +0x304
    short mSpd_mul;                 // +0x306
    unsigned char _pad_308[0x468 - 0x308];
    unsigned short mDmg_dir;        // +0x468
    unsigned char _pad_46a[0x46e - 0x46a];
    unsigned char mDmg_level;       // +0x46e
    unsigned char _pad_46f[0x48e - 0x46f];
    unsigned char m48e;             // +0x48e
    unsigned char _pad_48f[0x4c8 - 0x48f];
    signed char mAir;               // +0x4c8
    unsigned char _pad_4c9[0x4cd - 0x4c9];
    signed char m4cd;               // +0x4cd
    unsigned char _pad_4ce[0x738 - 0x4ce];
    unsigned char mRno0;            // +0x738
    unsigned char mRno1;            // +0x739
    unsigned char mRno2;            // +0x73a
    unsigned char mDmg_type;        // +0x73b
};

class classEMNPC_EX : public classOBJ_MODEL {
};

void Pos_set(classOBJ_MODEL *, float, float, float);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void em09_damage_high(classEMNPC_EX *pEm)
{
    unsigned int limit;

    switch (pEm->mRno1) {
    case 0:
        pEm->mCondition2 |= 1;
        if (pEm->mDmg_type == 0) {
            pEm->mpMotion->set(0x381, 64);
            pEm->mDir = (pEm->mDmg_dir + 0x800) & 0xfff;
            pEm->mSpd_z = ((pEm->mDmg_level + 2) / 3 + 1) * (-pEm->mSpd_mul / pEm->mSpd_div);
        } else {
            pEm->mpMotion->set(0x380, 64);
            pEm->mDir = pEm->mDmg_dir & 0xfff;
            pEm->mSpd_z = ((pEm->mDmg_level + 2) / 3 + 1) * (pEm->mSpd_mul / pEm->mSpd_div);
        }
        se_call(0x1f47090a, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        se_call(0x0109090f, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        pEm->mSpd_y = (4 - (pEm->mDmg_level + 2) / 3) * (pEm->mSpd_mul / pEm->mSpd_div);
        pEm->m48e = 1;
        pEm->m4cd = -1;
        pEm->mAir = 1;
        pEm->mRno1++;
    case 1:
        limit = pEm->mDmg_type ? 10 : 9;
        if (pEm->mpMotion->frame_no_get(0) >= limit) {
            pEm->mpMotion->frame_add_set(0, 0);
        }
        if (pEm->mAir == 0) {
            Pos_set(pEm, 0.0f, 0.0f, pEm->mSpd_z);
            pEm->mpMotion->frame_add_set(0x100, 0);
            pEm->mRno1 = 2;
        } else {
            Pos_set(pEm, 0.0f, pEm->mSpd_y, pEm->mSpd_z);
            pEm->mSpd_y -= 1.0f;
        }
        pEm->mCondition2 |= 4;
        pEm->mpMotion->mFlag |= 8;
        break;
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->frame_add_set(0, 0);
            pEm->mRno0 = 4;
            pEm->mRno1 = 0;
        }
        pEm->mpMotion->mFlag |= 8;
        pEm->mCondition2 |= 8;
        break;
    }
}

#endif
