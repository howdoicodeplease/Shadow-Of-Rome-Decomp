// Recovered from c_emnpc_core.cpp: super_armor_reaction at 0x24ce90, 268 bytes.
// super_armor_reaction

#ifndef RECOVERED_SUPER_ARMOR_REACTION_CPP
#define RECOVERED_SUPER_ARMOR_REACTION_CPP

// classEMNPC_CORE::super_armor_reaction at 0x24ce90 (268 bytes, c_emnpc_core.cpp).

class classHIT;

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char mChar_type;  // +0x1
};

struct HIT_WORK;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];             // +0x90
    unsigned char _pad_a0[0x430 - 0xa0];
    unsigned char mHit[0x460 - 0x430]; // +0x430
    unsigned long mAttr;       // +0x460
    unsigned char _pad_468[0x478 - 0x468];
    classCHARACTER * mpDamage_parent; // +0x478
    unsigned char _pad_47c[0x4cd - 0x47c];
    signed char mMuteki_flag;  // +0x4cd
    int super_armor_reaction(void);
};

extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" void Emnpc_damage_blood_set(classEMNPC_CORE *, HIT_WORK *, int);
extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);

int classEMNPC_CORE::super_armor_reaction(void)
{
    classCHARACTER * pChr;
    HIT_WORK * pHit_wk;

    pHit_wk = get_hit_work_adr((classHIT *)mHit, 0);
    if (!pHit_wk)
        return 0;
    pChr = mpDamage_parent;
    if (pChr) {
        switch (pChr->mChar_type) {
        case 0:
            hit_stop_init(pChr, 2, 15, 0);
            hit_stop_init((classCHARACTER *)this, 2, 15, 0);
        case 1:
        case 2:
            mMuteki_flag = 20;
            Emnpc_damage_blood_set(this, pHit_wk, 1);
            return 1;
        case 8:
            if (mAttr & 2)
                se_call(0x1490b00, this, mPos, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}

#endif
