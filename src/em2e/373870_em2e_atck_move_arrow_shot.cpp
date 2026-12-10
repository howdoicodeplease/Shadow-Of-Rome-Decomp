// Recovered from em2e.cpp: em2e_atck_move_arrow_shot at 0x373870, 852 bytes.
// group3 clean C

#ifndef RECOVERED_EM2E_ATCK_MOVE_ARROW_SHOT_CPP
#define RECOVERED_EM2E_ATCK_MOVE_ARROW_SHOT_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
};

class classWEAPON {
public:
    unsigned char _pad_0[0x395];
    unsigned char m395;             // +0x395
};

struct EM2E_FREE {
    unsigned char _pad_0[0x31];
    unsigned char mFlag;            // +0x31
    unsigned char _pad_32[8];
    unsigned char m3a;              // +0x3a
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x168];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x2ac];
    signed char m4cc;               // +0x4cc
    unsigned char _pad_4cd[0x47];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWep51c;          // +0x51c
    classWEAPON *mpWep520;          // +0x520
    unsigned char _pad_524[0xb2];
    signed char m5d6;               // +0x5d6
    unsigned char _pad_5d7[0x162];
    unsigned char m739;             // +0x739
    unsigned char _pad_73a[0x266];
    EM2E_FREE mFree;                // +0x9a0
};

extern unsigned int DAT_004ec270;
extern unsigned char DAT_004ff610[];
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void Wp0b_param_set(int, classEMNPC_EX *);
extern "C" void motion_id_set(classWEAPON *, int);
extern "C" void get_item(void *, unsigned int, unsigned int);
extern "C" void weapon_throw_dir_set(classEMNPC_EX *, classOBJ_MODEL *, classWEAPON *, int);
extern "C" int Dir_get(float, float, float, float);
extern "C" void Dir_move(short *, short, short);

void em2e_atck_move_arrow_shot(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = &pEm->mFree;

    switch (pEm->mRno3) {
    case 0:
        pFree->m3a = 0;
        pFree->mFlag = 0;
        if (pEm->m4cc == 3) {
            pEm->mCondition |= 0x80000000UL;
            if (pEm->m5d6 > 0) {
                pEm->m4cc = 1;
            } else {
                pEm->m4cc = -1;
            }
            com_wep_ex_motion_set(pEm, 4, 111);
            switch (pEm->mRno2) {
            case 35:
                pEm->mpMotion->set(1495, 64);
                break;
            case 36:
                pEm->mpMotion->set(1496, 64);
                break;
            case 37:
                pEm->mpMotion->set(1497, 64);
                break;
            }
            frame_add_set(pEm->mpMotion, 320, 0);
            Wp0b_param_set(1, pEm);
            if (RAND_STEP() & 1) {
                se_call(0x102e090a, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
            }
            pEm->mRno3 = 5;
            break;
        }
        pEm->mpMotion->set(1518, 64);
        frame_add_set(pEm->mpMotion, 320, 0);
        pEm->mRno3++;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) >= 8) {
            classWEAPON *pWep = pEm->mpWep51c;
            if (pWep) {
                motion_id_set(pWep, -1);
                pWep->m395 = 2;
                get_item(DAT_004ff610, 0x20200000, (unsigned int)pWep);
            }
            pEm->mRno3++;
        }
        pEm->mCondition &= ~0x40000000;
        pEm->mCondition |= 0x2000000000000UL;
        break;
    case 2:
        pEm->m4cc = 2;
        pEm->m5d6--;
        pEm->mRno3++;
    case 3:
        weapon_throw_dir_set(pEm, pEm->mpTarget, pEm->mpWep520, 32);
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->m4cc = 3;
            pEm->mRno3 = 0;
        }
        break;
    case 5:
        if (pEm->mpMotion->end_check(0)) {
            pEm->m739 = 1;
        }
        break;
    }
    if (pEm->mpTarget) {
        Dir_move(&pEm->mDir_y, (short)Dir_get(pEm->mPos[0], pEm->mPos[2], pEm->mpTarget->mPos[0], pEm->mpTarget->mPos[2]), 128);
    }
}

#endif
