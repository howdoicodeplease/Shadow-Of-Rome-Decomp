// Recovered from c_character.cpp: com_attack_param_init at 0x1b9b10, 1004 bytes.
// big10 clean C

#ifndef RECOVERED_COM_ATTACK_PARAM_INIT_CPP
#define RECOVERED_COM_ATTACK_PARAM_INIT_CPP

// classCHARACTER::com_attack_param_init at 0x1b9b10: pick the attack table
// for the body or the weapon in hand, copy the attack's parameters and set
// up its hit work (one entry, or every hit work for a multi-hit attack).

struct WEP_ATTACK_PARAM_INIT_TBL {
    unsigned short mDamage;     // +0x0
    unsigned short mDamage2;    // +0x2
    unsigned short mDestroy;    // +0x4
    unsigned short mBlow;       // +0x6
    unsigned char m8;           // +0x8
    unsigned char m9;           // +0x9
    unsigned char m10;          // +0xa
    unsigned char m11;          // +0xb
    int mWork_no;               // +0xc
    int m10_;                   // +0x10
    int m14;                    // +0x14
    unsigned long mAttr;        // +0x18
    unsigned char _pad_20[8];
    unsigned long mAttr2;       // +0x28
    unsigned char _pad_30[8];
};

struct ATTACK_TBL {
    unsigned long mAttr;                    // +0x0
    WEP_ATTACK_PARAM_INIT_TBL *mpParam;     // +0x8
    unsigned char _pad_c[28];
};

struct HIT_WORK {
    unsigned char _pad_0[0x68];
    unsigned short mDamage;     // +0x68
    unsigned char _pad_6a[2];
    unsigned short mDamage2;    // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;        // +0x70
    unsigned char _pad_78[8];
    unsigned char m80;          // +0x80
    unsigned char _pad_81[5];
    unsigned char m86;          // +0x86
    unsigned char _pad_87[5];
    short mBlow;                // +0x8c
    unsigned char _pad_8e[0xb0 - 0x8e];
    unsigned long mAttr2;       // +0xb0
};

class classHIT {
public:
    int mNum;
    HIT_WORK *get_hit_work_adr(int id);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mKind;        // +0x2
    unsigned char _pad_3[0x4b0 - 3];
    classHIT mHit;              // +0x4b0
};

class classCHARACTER {
public:
    unsigned char _pad_0;
    unsigned char mRno1;                    // +0x1
    unsigned char mKind;                    // +0x2
    unsigned char _pad_3[0x430 - 3];
    classHIT mHit;                          // +0x430
    unsigned char _pad_434[0x51c - 0x434];
    classWEAPON *mpWeapon[2];               // +0x51c
    unsigned char _pad_524[0x634 - 0x524];
    WEP_ATTACK_PARAM_INIT_TBL *mpWep_param; // +0x634
    classHIT *mpHit;                        // +0x638
    unsigned char mCom_attack_mode;         // +0x63c
    unsigned char mCom_attack_work_no;      // +0x63d
    unsigned short mCom_attack_destroy;     // +0x63e
    unsigned char m640;                     // +0x640
    unsigned char m641;                     // +0x641
    unsigned short m642;                    // +0x642
    int m644;                               // +0x644
    int m648;                               // +0x648
    unsigned char _pad_64c[5];
    unsigned char m651;                     // +0x651
    unsigned char m652;                     // +0x652
    unsigned char _pad_653;
    unsigned short m654;                    // +0x654
    unsigned short m656;                    // +0x656
    unsigned short m658;                    // +0x658
    unsigned short m65a;                    // +0x65a
    int m65c;                               // +0x65c
    unsigned char _pad_660[2];
    short mAttack_ratio;                    // +0x662
    void com_attack_param_init(int mode, int type);
};

extern ATTACK_TBL DAT_0044f118[];
extern ATTACK_TBL DAT_0044f4d8[];
extern ATTACK_TBL DAT_0044f7d8[];
extern ATTACK_TBL DAT_00451fd8[];

#define HIT_PARAM_SET(no)     mpHit->get_hit_work_adr(no)->mAttr = pWep_param->mAttr;     mpHit->get_hit_work_adr(no)->mAttr2 = pWep_param->mAttr2 | wep_ex_attr;     mpHit->get_hit_work_adr(no)->mDamage = pWep_param->mDamage * ratio >> 8;     mpHit->get_hit_work_adr(no)->mDamage2 = pWep_param->mDamage2;     mpHit->get_hit_work_adr(no)->mBlow = pWep_param->mBlow;     mpHit->get_hit_work_adr(no)->m80 = pWep_param->m8;     mpHit->get_hit_work_adr(no)->m86 = pWep_param->m9;

void classCHARACTER::com_attack_param_init(int mode, int type)
{
    WEP_ATTACK_PARAM_INIT_TBL *pWep_param;
    unsigned long wep_ex_attr;
    int count;
    unsigned int ratio;

    wep_ex_attr = 0;
    ratio = 256;
    switch (mRno1) {
    case 1:
    case 2:
        ratio = mAttack_ratio;
        break;
    }
    if (type == -1) {
        mCom_attack_mode = mode;
        mCom_attack_work_no = 0;
        mCom_attack_destroy = 0;
        m640 = 0;
        m641 = 0;
        m642 = 0;
        m644 = 0;
        m648 = 0;
        return;
    }
    switch (mode) {
    case 0:
        mpHit = &mHit;
        wep_ex_attr = 3UL << 32;
        if (mRno1 == 0) {
            pWep_param = DAT_0044f118[mKind].mpParam;
        } else if (mRno1 == 1) {
            pWep_param = DAT_0044f4d8[mKind].mpParam;
        } else if (mRno1 == 2) {
            pWep_param = DAT_0044f7d8[mKind].mpParam;
        } else {
            return;
        }
        break;
    case 1:
        mpHit = &mpWeapon[0]->mHit;
        pWep_param = DAT_00451fd8[mpWeapon[0]->mKind].mpParam;
        wep_ex_attr = DAT_00451fd8[mpWeapon[0]->mKind].mAttr;
        break;
    case 2:
        mpHit = &mpWeapon[1]->mHit;
        pWep_param = DAT_00451fd8[mpWeapon[1]->mKind].mpParam;
        wep_ex_attr = DAT_00451fd8[mpWeapon[1]->mKind].mAttr;
        break;
    }
    pWep_param += type;
    mpWep_param = pWep_param;
    mCom_attack_mode = mode;
    mCom_attack_work_no = pWep_param->mWork_no;
    mCom_attack_destroy = pWep_param->mDestroy;
    m640 = pWep_param->m9;
    m641 = pWep_param->m10;
    m642 = pWep_param->m11;
    m644 = pWep_param->m10_;
    m648 = pWep_param->m14;
    m651 = 0;
    m652 = 0;
    m654 = 0;
    m656 = 0;
    m658 = 0;
    m65a = 0;
    m65c = 0;

    if (!(pWep_param->mAttr & 0x2000000000000000UL)) {
        HIT_PARAM_SET(mCom_attack_work_no)
    } else {
        for (count = 0; count < mpHit->mNum; count++) {
            HIT_PARAM_SET(count)
        }
    }
}

#endif
