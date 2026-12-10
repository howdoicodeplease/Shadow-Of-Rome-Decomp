// Recovered from c_character.cpp: com_damage_param_get at 0x1b93b0, 288 bytes.
// classCHARACTER::com_damage_param_get

#ifndef RECOVERED_COM_DAMAGE_PARAM_GET_CPP
#define RECOVERED_COM_DAMAGE_PARAM_GET_CPP

// classCHARACTER::com_damage_param_get  0x1b93b0  (288 bytes)
// Copies the damage parameters of hit entry `id` into the character and
// records the attacker; the damage direction faces the attacker (or, for a
// thrown weapon, the character that threw it).

class classOBJ_MODEL {
public:
    unsigned char _pad_0;
    unsigned char mObj_type;        // +0x1
    unsigned char _pad_2[0x90 - 2];
    float mPos[4];                  // +0x90
};

class classWEAPON : public classOBJ_MODEL {
public:
    unsigned char _pad_a0[0x384 - 0xa0];
    classOBJ_MODEL *mpThrow_chr;    // +0x384
    unsigned char _pad_388[0x397 - 0x388];
    signed char mMode;              // +0x397
};

struct HIT_WORK {
    unsigned char _pad_0[0x66];
    unsigned short mDir;            // +0x66
    unsigned char _pad_68[0x6e - 0x68];
    unsigned short mDamage;         // +0x6e
    unsigned char _pad_70[0x78 - 0x70];
    unsigned long mAttr;            // +0x78
    unsigned char _pad_80;
    unsigned char m81;              // +0x81
    unsigned char _pad_82[2];
    short m84;                      // +0x84
    unsigned char _pad_86;
    unsigned char m87;              // +0x87
    classOBJ_MODEL *mpChr;          // +0x88
    unsigned char _pad_8c[2];
    short m8e;                      // +0x8e
    unsigned char _pad_90[0xaa - 0x90];
    short maa;                      // +0xaa
    unsigned char _pad_ac[0xb8 - 0xac];
    unsigned long mb8;              // +0xb8
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int id);
};

int Dir_get(float x0, float z0, float x1, float z1);

class classCHARACTER : public classOBJ_MODEL {
public:
    unsigned char _pad_a0[0x306 - 0xa0];
    short mDamage;                  // +0x306
    unsigned char _pad_308[0x430 - 0x308];
    classHIT mHit;                  // +0x430
    unsigned char _pad_434[0x458 - 0x434];
    unsigned long mDamage_attr;     // +0x458
    unsigned long mDamage_attr2;    // +0x460
    short mDamage_dir;              // +0x468
    short m46a;                     // +0x46a
    short m46c;                     // +0x46c
    unsigned char m46e;             // +0x46e
    unsigned char m46f;             // +0x46f
    short m470;                     // +0x470
    classOBJ_MODEL *mpDamage_obj;   // +0x474
    classOBJ_MODEL *mpDamage_chr;   // +0x478
    void com_damage_param_get(int id);
};

void classCHARACTER::com_damage_param_get(int id)
{
    HIT_WORK *pHit_wk;
    classWEAPON *pWep;

    pHit_wk = mHit.get_hit_work_adr(id);
    mDamage = pHit_wk->mDamage;
    m46e = pHit_wk->m81;
    mDamage_dir = pHit_wk->mDir;
    mDamage_attr = pHit_wk->mAttr;
    mDamage_attr2 = pHit_wk->mb8;
    m46a = pHit_wk->m84;
    m46c = pHit_wk->maa;
    m46f = pHit_wk->m87;
    m470 = pHit_wk->m8e;
    mpDamage_obj = 0;
    mpDamage_chr = 0;
    if (pHit_wk->mpChr) {
        mpDamage_obj = mpDamage_chr = pHit_wk->mpChr;
        if (!(pHit_wk->mAttr & 0x4000000000000000UL)) {
            pWep = (classWEAPON *)pHit_wk->mpChr;
            if (pWep->mObj_type < 4) {
                mDamage_dir = Dir_get(pWep->mPos[0], pWep->mPos[2], mPos[0], mPos[2]);
            } else if (pWep->mObj_type == 4 && pWep->mMode == 2 && pWep->mpThrow_chr) {
                mpDamage_chr = pWep->mpThrow_chr;
                mDamage_dir = Dir_get(pWep->mpThrow_chr->mPos[0], pWep->mpThrow_chr->mPos[2], mPos[0], mPos[2]);
            }
        }
    }
}

#endif
