// Recovered from c_character.cpp: com_attack_param_change at 0x1b9800, 276 bytes.
// small thread: com_attack_param_change

#ifndef RECOVERED_COM_ATTACK_PARAM_CHANGE_CPP
#define RECOVERED_COM_ATTACK_PARAM_CHANGE_CPP

// classCHARACTER::com_attack_param_change  0x1b9800  (276 bytes)  from c_character.cpp
// Powers up the current attack: doubles its destroy value and rewrites
// its hit work from the weapon's attack table with half again the
// damage values, twice the knock-back and the power-hit attribute.

struct WEP_ATTACK_PARAM_INIT_TBL {
    unsigned short mDamage;     // +0x0
    unsigned short mDamage2;    // +0x2
    unsigned char _pad_4[2];
    unsigned short mBlow;       // +0x6
    unsigned char _pad_8[0x20 - 0x8];
    unsigned long mAttr;        // +0x20
    unsigned char _pad_28[8];
    unsigned long mAttr2;       // +0x30
};

struct HIT_WORK {
    unsigned char _pad_0[0x68];
    unsigned short mDamage;     // +0x68
    unsigned char _pad_6a[2];
    unsigned short mDamage2;    // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;        // +0x70
    unsigned char _pad_78[0x8c - 0x78];
    short mBlow;                // +0x8c
    unsigned char _pad_8e[0xb0 - 0x8e];
    unsigned long mAttr2;       // +0xb0
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int id);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x634];
    WEP_ATTACK_PARAM_INIT_TBL *mpWep_param; // +0x634
    classHIT *mpHit; // +0x638
    unsigned char _pad_63c[1];
    unsigned char mCom_attack_work_no; // +0x63d
    unsigned short mCom_attack_destroy; // +0x63e
    void com_attack_param_change(void);
};

void classCHARACTER::com_attack_param_change(void)
{
    WEP_ATTACK_PARAM_INIT_TBL *pWep_param = mpWep_param;

    mCom_attack_destroy *= 2;
    mpHit->get_hit_work_adr(mCom_attack_work_no)->mAttr = pWep_param->mAttr | 0x40000000000;
    mpHit->get_hit_work_adr(mCom_attack_work_no)->mAttr2 =
        pWep_param->mAttr2 | (mpHit->get_hit_work_adr(mCom_attack_work_no)->mAttr2 & 0x700000000);
    mpHit->get_hit_work_adr(mCom_attack_work_no)->mDamage = pWep_param->mDamage * 3 / 2;
    mpHit->get_hit_work_adr(mCom_attack_work_no)->mDamage2 = pWep_param->mDamage2 * 3 / 2;
    mpHit->get_hit_work_adr(mCom_attack_work_no)->mBlow = pWep_param->mBlow * 2;
}

#endif
