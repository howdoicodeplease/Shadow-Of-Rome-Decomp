// Recovered from em03.cpp: em03_die_chop00 at 0x34b0c0, 1928 bytes.
// Fable clean C

#ifndef RECOVERED_EM03_DIE_CHOP00_CPP
#define RECOVERED_EM03_DIE_CHOP00_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int blend);
};

class classEMNPC_EX {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char _pad_3[0x17 - 3];
    unsigned char mDie_rno;         // +0x17
    unsigned char _pad_18[0x30 - 0x18];
    unsigned long mCondition2;      // +0x30
    unsigned long m38;              // +0x38
    unsigned char _pad_40[0x90 - 0x40];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    float (*mpBase)[4][4];          // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x3a6 - 0x220];
    short m3a6;                     // +0x3a6
    unsigned char _pad_3a8[0x468 - 0x3a8];
    unsigned short mDam_dir;        // +0x468
    unsigned char _pad_46a[0x4c8 - 0x46a];
    signed char m4c8;               // +0x4c8
    unsigned char _pad_4c9[0x6e8 - 0x4c9];
    unsigned int m6e8;              // +0x6e8
    unsigned char _pad_6ec[0x71e - 0x6ec];
    unsigned char mDie_flag;        // +0x71e
    unsigned char _pad_71f[0x75d - 0x71f];
    signed char mChop;              // +0x75d
};

extern unsigned char DAT_00551410;

extern "C" int Dir_base_get(void *, int);
extern "C" void com_damage_init(void *, int, int, int, int, signed char);
extern "C" int com_damage_move(void *);
extern "C" void chop_body_set(void *, int);
extern "C" void weapon_break(void *, int);
extern "C" void Set_section_blood(void *, unsigned char, float *, unsigned short);
extern "C" unsigned int Set_blood_neck(void *, float *, unsigned int, unsigned int);
extern "C" unsigned int Set_blood_neck2(void *, float *, unsigned int, unsigned int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);

static inline void die_voice(classEMNPC_EX *pEm)
{
    if (!(pEm->m3a6 & 0x8000) && ((pEm->m6e8 & 4) || DAT_00551410)) {
        se_call_setid_com(0x100090f, (unsigned int)pEm, pEm->m1, pEm->m2, pEm->mPos, 0, 0, 0);
        pEm->m3a6 |= 0x8000;
    }
}

static inline void die_voice_force(classEMNPC_EX *pEm)
{
    if (!(pEm->m3a6 & 0x8000)) {
        se_call_setid_com(0x100090f, (unsigned int)pEm, pEm->m1, pEm->m2, pEm->mPos, 0, 0, 0);
        pEm->m3a6 |= 0x8000;
    }
}

static inline unsigned int *chop_r_arm(classEMNPC_EX *pEm, unsigned int *pFlag)
{
    if (*pFlag & 1) {
        float vec[4];
        unsigned int n;
        pEm->mCondition2 |= 0x4000000000ULL;
        chop_body_set(pEm, 1);
        vec[0] = -22.0f;
        vec[2] = 0.0f;
        vec[1] = 0.0f;
        vec[3] = 1.0f;
        n = DAT_00551410 ? 380 : 150;
        Set_blood_neck(pEm, vec, n, 76);
        Set_blood_neck2(pEm, vec, n, 76);
        vec[0] = -10.0f;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
        Set_section_blood(pEm, 12, vec, 10);
        pFlag = &pEm->m6e8;
    }
    return pFlag;
}

static inline void chop_l_arm(classEMNPC_EX *pEm, unsigned int *pFlag)
{
    if (*pFlag & 2) {
        float vec[4];
        unsigned int n;
        pEm->mCondition2 |= 0x4000000000ULL;
        chop_body_set(pEm, 2);
        vec[0] = 22.0f;
        vec[2] = 0.0f;
        vec[1] = 0.0f;
        vec[3] = 1.0f;
        n = DAT_00551410 ? 420 : 180;
        Set_blood_neck(pEm, vec, n, 80);
        Set_blood_neck2(pEm, vec, n, 80);
        vec[0] = 10.0f;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
        Set_section_blood(pEm, 16, vec, 10);
    }
}

static inline void chop_body(classEMNPC_EX *pEm, unsigned int *pFlag)
{
    if (*pFlag & 8) {
        float vec[4];
        pEm->mCondition2 |= 0x4000000000ULL;
        chop_body_set(pEm, 3);
        vec[0] = 0.0f;
        vec[1] = 20.0f;
        vec[2] = 0.0f;
        vec[3] = 1.0f;
        Set_blood_neck(pEm, vec, 150, 128);
        Set_blood_neck2(pEm, vec, 150, 128);
    }
}

int em03_die_chop00(classEMNPC_EX *pEm)
{
    switch (pEm->mDie_rno) {
    case 0:
        switch (pEm->mChop) {
        case 0:
            if (pEm->m6e8 & 4) {
                float vec[4];
                pEm->mCondition2 |= 0x4000000000ULL;
                chop_body_set(pEm, 0);
                vec[0] = 0.0f;
                vec[1] = 45.0f;
                vec[2] = 0.0f;
                vec[3] = 1.0f;
                Set_blood_neck(pEm, vec, 180, 8);
                Set_blood_neck2(pEm, vec, 180, 8);
            }
            die_voice_force(pEm);
            break;
        case 1:
            chop_r_arm(pEm, &pEm->m6e8);
            die_voice(pEm);
            break;
        case 2:
            chop_l_arm(pEm, &pEm->m6e8);
            die_voice(pEm);
            break;
        case 3:
            chop_body(pEm, &pEm->m6e8);
            die_voice_force(pEm);
            break;
        case 5:
            weapon_break(pEm, 6);
            weapon_break(pEm, 7);
            weapon_break(pEm, 11);
            {
                unsigned int *pFlag = &pEm->m6e8;
                pFlag = chop_r_arm(pEm, pFlag);
                chop_l_arm(pEm, pFlag);
                chop_body(pEm, pFlag);
            }
            die_voice(pEm);
            break;
        }
        pEm->mpMotion->set((pEm->mDie_flag == 0 ? 118 : 227) | 0xa00, 0x40040);
        pEm->mDie_rno = 1;
        if (pEm->m4c8) {
            com_damage_init(pEm, 52, Dir_base_get(pEm->mpBase, pEm->mDam_dir) ^ 1, 0, -1, 0);
            pEm->mDie_rno = 2;
        }
        break;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            return 1;
        }
        break;
    case 2:
        if (com_damage_move(pEm)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            return 1;
        }
        break;
    }
    return 0;
}

#endif
