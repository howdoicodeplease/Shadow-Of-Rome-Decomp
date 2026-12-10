// Recovered from em2e.cpp: em2e_atck_arrow_shot at 0x373bd0, 792 bytes.
// group3 clean C

#ifndef RECOVERED_EM2E_ATCK_ARROW_SHOT_CPP
#define RECOVERED_EM2E_ATCK_ARROW_SHOT_CPP

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition;       // +0x30
};

struct EM2E_FREE {
    unsigned char _pad_0[0x31];
    unsigned char mFlag;            // +0x31
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x4b4];
    signed char m4cc;               // +0x4cc
    unsigned char _pad_4cd[0x47];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x114];
    unsigned int m62c;              // +0x62c
    unsigned char _pad_630[0x109];
    unsigned char m739;             // +0x739
    unsigned char _pad_73a[0x266];
    EM2E_FREE mFree;                // +0x9a0
};

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void em_com_attack_prepare(classEMNPC_EX *);
extern "C" void em_com_attack_ctrl_init(classEMNPC_EX *, int, int, int);
extern "C" int em_com_attack_ctrl(classEMNPC_EX *);

static inline unsigned char wep_kind(int id)
{
    if (id < 32) {
        return 0;
    } else if (id < 48) {
        return 1;
    }
    return 2;
}

static inline unsigned char is_kind1(classEMNPC_EX *pEm)
{
    if ((pEm->mpTarget->mCondition & 0x40) && wep_kind(pEm->mRno2) == 1) return 1; return 0;
}

void em2e_atck_arrow_shot(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = &pEm->mFree;
    unsigned char num;
    int lvl;
    signed char old;

    em_com_attack_prepare(pEm);
    switch (pEm->mRno2) {
    case 32:
        lvl = 1;
        num = 1;
        break;
    case 38:
        num = 1;
        lvl = 2;
        break;
    case 33:
        num = 3;
        lvl = 1;
        break;
    case 34:
        num = 5;
        lvl = 1;
        break;
    }
    old = pEm->m4cc;
    switch (pEm->mRno3) {
    case 0:
        pFree->mFlag = 0;
        em_com_attack_ctrl_init(pEm, 19, lvl, 0);
        pEm->mRno3++;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (pEm->mRno3 < num) {
            pEm->m62c |= 0x10000;
        }
        if (em_com_attack_ctrl(pEm)) {
            if (pEm->mRno3 < num && !is_kind1(pEm)) {
                pEm->mRno3++;
                em_com_attack_ctrl_init(pEm, 19, lvl, 0);
            } else {
                pEm->m739 = 1;
            }
        }
        if (old == 3 && pEm->m4cc != 3) {
            switch (pEm->mRno2) {
            case 38:
                if (RAND_STEP() & 1) {
                    se_call(0x162e090a, (unsigned int)pEm, (float *)((char *)pEm + 0x90), 0, 0, 0);
                } else {
                    se_call(0x2e2e090c, (unsigned int)pEm, (float *)((char *)pEm + 0x90), 0, 0, 0);
                }
                break;
            default:
                if (RAND_STEP() & 1) {
                    se_call(0x102e090a, (unsigned int)pEm, (float *)((char *)pEm + 0x90), 0, 0, 0);
                }
                break;
            }
        }
        break;
    }
}

#endif
