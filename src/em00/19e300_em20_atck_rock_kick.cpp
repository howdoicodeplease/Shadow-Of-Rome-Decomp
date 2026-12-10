// Recovered from em00.cpp: em20_atck_rock_kick at 0x19e300, 1272 bytes.
// fable2 clean C

// Recovered from em00.cpp: em20_atck_rock_kick at 0x19e300, 1272 bytes.
// em20 kicks a rock lying on the ground at the target. If the rock is not
// in line with the target it first steps round (state 10), then kicks: the
// rock is turned into a thrown weapon owned by the kicker.

#ifndef RECOVERED_EM20_ATCK_ROCK_KICK_CPP
#define RECOVERED_EM20_ATCK_ROCK_KICK_CPP

class classEMNPC_EX;
class classENEMY_MAN;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int mot, int blend);
    unsigned char _pad_4[0x34 - 4];
    unsigned int mAttr;                 // +0x34
};

class classHIT {
public:
    int mNum;
};

struct HIT_WORK {
    unsigned char _pad_0[0x70];
    unsigned long attack_attr;          // +0x70
    unsigned char _pad_78[0x8c - 0x78];
    short attack_power;                 // +0x8c
};

struct WEP_KICK_TBL {
    unsigned char _pad_0[4];
    short power;                        // +0x04
    unsigned long attr;                 // +0x08
    unsigned char _pad_10[0x28 - 0x10];
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;                  // +0x02
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                       // +0xb2
    unsigned char _pad_b4[0x244 - 0xb4];
    float mSpd_y;                       // +0x244
    float mSpd_z;                       // +0x248
    unsigned char _pad_24c[0x254 - 0x24c];
    float m254;                         // +0x254
    float m258;                         // +0x258
    unsigned char _pad_25c[0x384 - 0x25c];
    classEMNPC_EX *mpOwner;             // +0x384
    unsigned char _pad_388[0x397 - 0x388];
    signed char mStatus;                // +0x397
    unsigned char _pad_398[0x3e0 - 0x398];
    unsigned char m3e0;                 // +0x3e0
    unsigned char _pad_3e1[0x4b0 - 0x3e1];
    classHIT mHit;                      // +0x4b0
    unsigned char _pad_4b4[0x4e8 - 0x4b4];
    unsigned long mWep_attr;            // +0x4e8
    unsigned long mWep_attr_throw;      // +0x4f0
    unsigned char m4f8;                 // +0x4f8
    unsigned char _pad_4f9[0x551 - 0x4f9];
    unsigned char m551;                 // +0x551
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0x300 - 0xa0];
    float mHeight;                      // +0x300
};

struct PARTS_WORK {
    unsigned char _pad_0[0xf0];
    float mPos[4];                      // +0xf0
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                       // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    PARTS_WORK *mpParts;                // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x294 - 0x220];
    unsigned short m294;                // +0x294
    unsigned short m296;                // +0x296
    unsigned char _pad_298[0x4c4 - 0x298];
    int mScr_adj_flag;                  // +0x4c4
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;           // +0x631
    unsigned char _pad_632[0x69c - 0x632];
    classCHARACTER *mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[4];
    classWEAPON *mpWeapon_target;       // +0x6a4
};

extern classENEMY_MAN DAT_004e7ce0;
extern WEP_KICK_TBL DAT_00451fc8[];

extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void sceVu0SubVector(float *, float *, float *);
extern "C" void sceVu0Normalize(float *, float *);
extern "C" float sceVu0InnerProduct(float *, float *);
extern "C" float FUN_0011f410(float);
extern "C" int Dir_get(float, float, float, float);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" int atck_disable_entry(classENEMY_MAN *, classEMNPC_EX *, int, int);
extern "C" unsigned long em_sequence_ck(classEMNPC_EX *, unsigned long);
extern "C" int Dir_move(short *, short, short);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" int weapon_throw_spd_set(classEMNPC_EX *, classCHARACTER *, float, float, float, float *, float *, float, float);
extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void status_set(classWEAPON *, int);
extern "C" void Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classWEAPON *, int);
extern "C" void com_attack_param_set(classEMNPC_EX *);

void em20_atck_rock_kick(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classWEAPON *pWep;
    classCHARACTER *pChr;
    float vec0[4];
    float vec1[4];
    int tdir;

    pWep = pCtrl->mpWeapon_target;
    pChr = pCtrl->mpCharacter_target;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000UL;
        com_attack_param_init(pEm, 0, 1);
        thread_mask(pCtrl, 0);
        if (pChr && pWep) {
            sceVu0SubVector(vec0, pChr->mPos, pEm->mPos);
            sceVu0Normalize(vec0, vec0);
            sceVu0SubVector(vec1, pWep->mPos, pEm->mPos);
            sceVu0Normalize(vec1, vec1);
            if (sceVu0InnerProduct(vec0, vec1) < FUN_0011f410(1.5707964f)) {
                tdir = Dir_get(pEm->mPos[0], pEm->mPos[2], pWep->mPos[0], pWep->mPos[2]);
                pEm->mpMotion->set(2562, 80);
                pCtrl->mTask_rno1 = 10;
                break;
            }
        }
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->set(2624, 64);
        atck_disable_entry(&DAT_004e7ce0, pEm, 1, 120);
        pCtrl->mTask_rno1++;
    case 1:
        pEm->mCondition |= 0x800000000UL;
        if (!em_sequence_ck(pEm, 0x800000) && pChr) {
            tdir = Dir_get(pEm->mpParts->mPos[0], pEm->mpParts->mPos[2], pChr->mPos[0], pChr->mPos[2]);
            Dir_move(&pEm->mRot_y, tdir, 128);
        }
        if (frame_no_get(pEm->mpMotion, 0) > 22) {
            if (pWep && pWep->mStatus == 0 && pChr) {
                weapon_throw_spd_set(pEm, pChr, 36.0f, 0.8f, 0.4f, &pWep->mSpd_y, &pWep->mSpd_z,
                    0.0f, 2.0f * pChr->mHeight / 3.0f);
                pWep->mRot_y = pEm->mRot_y;
                pWep->m254 = 0.8f;
                pWep->m258 = 0.4f;
                pWep->mpOwner = pEm;
                pWep->mWep_attr_throw = pWep->mWep_attr & 0x7000;
                pWep->m4f8 = 7;
                get_hit_work_adr(&pWep->mHit, 0)->attack_attr = DAT_00451fc8[pWep->mId].attr;
                get_hit_work_adr(&pWep->mHit, 0)->attack_power = DAT_00451fc8[pWep->mId].power;
                pWep->m3e0 = 3;
                status_set(pWep, 6);
                pWep->m551 = 1;
                Set_all_tbl_efc_pos(57, 1024, pEm->mpParts->mPos);
                se_call(0x382f0600, pEm, pWep->mPos, 0, 0, 0);
            }
            pCtrl->mTask_rno1++;
        }
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    case 10:
        if (!pChr || !pWep) {
            frame_add_set(pEm->mpMotion, 0, 0);
            Human_action_end(pEm, pCtrl);
            break;
        }
        sceVu0SubVector(vec0, pChr->mPos, pEm->mPos);
        sceVu0Normalize(vec0, vec0);
        sceVu0SubVector(vec1, pWep->mPos, pEm->mPos);
        sceVu0Normalize(vec1, vec1);
        if (!(sceVu0InnerProduct(vec0, vec1) < FUN_0011f410(1.5707964f)) || pEm->mScr_adj_flag
            || ((pEm->m294 | pEm->m296) & 0xf)) {
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(2624, 64);
            atck_disable_entry(&DAT_004e7ce0, pEm, 1, 120);
            pCtrl->mTask_rno1 = 1;
        }
        em_com_attack_horming(pEm, pWep, 64);
        break;
    }
    com_attack_param_set(pEm);
    pEm->mpMotion->mAttr |= 8;
}

#endif
