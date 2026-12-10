// Recovered from em02.cpp: em02_die_chop00 at 0x257180, 1240 bytes.

#ifndef RECOVERED_EM02_DIE_CHOP00_CPP
#define RECOVERED_EM02_DIE_CHOP00_CPP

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
    unsigned char _pad_6ec[0x75d - 0x6ec];
    signed char mChop;              // +0x75d
};

extern unsigned char DAT_00551410;

extern "C" int Dir_base_get(void *, int);
extern "C" void com_damage_init(void *, int, int, int, int, signed char);
extern "C" int com_damage_move(void *);
extern "C" void chop_body_set(void *, int);
extern "C" void weapon_break(void *, int);
extern "C" void Em02_chop_r_arm(void *);
extern "C" void Em02_chop_l_arm(void *);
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

int em02_die_chop00(classEMNPC_EX *pEm)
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
            Em02_chop_r_arm(pEm);
            die_voice(pEm);
            break;
        case 2:
            Em02_chop_l_arm(pEm);
            die_voice(pEm);
            break;
        case 3:
            if (pEm->m6e8 & 8) {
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
            die_voice_force(pEm);
            break;
        case 5:
            weapon_break(pEm, 6);
            weapon_break(pEm, 7);
            weapon_break(pEm, 11);
            Em02_chop_r_arm(pEm);
            Em02_chop_l_arm(pEm);
            if (pEm->m6e8 & 8) {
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
            die_voice(pEm);
            break;
        }
        if (!((pEm->mCondition2 | pEm->m38) & 8)) {
            pEm->mpMotion->set(2690, 0x40040);
        }
        pEm->mDie_rno = 1;
        if (pEm->m4c8) {
            com_damage_init(pEm, 44, Dir_base_get(pEm->mpBase, pEm->mDam_dir) ^ 1, 0, -1, 0);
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
