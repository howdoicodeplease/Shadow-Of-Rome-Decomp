// Recovered from c_emnpc_core.cpp: damage_wep_blow at 0x24a260, 292 bytes.
// damage_wep_blow

#ifndef RECOVERED_DAMAGE_WEP_BLOW_CPP
#define RECOVERED_DAMAGE_WEP_BLOW_CPP

// classEMNPC_CORE::damage_wep_blow at 0x24a260 (292 bytes, c_emnpc_core.cpp).

class classCHARACTER;

class classWEAPON {
public:
    unsigned char _pad_0[0x397];
    signed char mType;         // +0x397
    unsigned char _pad_398[0x4e8 - 0x398];
    unsigned long mAttr;       // +0x4e8
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0xe0];
    void * mpBase;             // +0xe0
    unsigned char _pad_e4[1112 - 0xe4];
    unsigned long mDamage_attr; // +0x458
    unsigned char _pad_460[8];
    unsigned short mDamage_dir; // +0x468
    unsigned char _pad_46a[0x4ca - 0x46a];
    signed char mCarry_flag;   // +0x4ca
    unsigned char _pad_4cb[0x51c - 0x4cb];
    classWEAPON * mpWeapon_rh; // +0x51c
    classWEAPON * mpWeapon_lh; // +0x520
    unsigned char _pad_524[0x710 - 0x524];
    unsigned int mCtrl_attr;   // +0x710
    unsigned char _pad_714[0x7c0 - 0x714];
    short mWep_chg_disable_timer; // +0x7c0
    void damage_wep_blow(void);
};

extern "C" int Dir_base_get(void *, int);
extern "C" int weapon_blow_check(classCHARACTER *);
extern "C" void weapon_blow_auto_set(classCHARACTER *, int);
extern "C" void weapon_blow_set(classCHARACTER *, int, int);

void classEMNPC_CORE::damage_wep_blow(void)
{
    classWEAPON * pWep_rh;
    classWEAPON * pWep_lh;
    int dmg_dir;

    pWep_rh = mpWeapon_rh;
    pWep_lh = mpWeapon_lh;
    dmg_dir = Dir_base_get(mpBase, mDamage_dir) ^ 1;
    if ((mCtrl_attr & 0x800) && (mDamage_attr & 0xe00000000000UL))
        mDamage_attr |= 0x800000000000UL;
    if (weapon_blow_check((classCHARACTER *)this)) {
        weapon_blow_auto_set((classCHARACTER *)this, dmg_dir);
        mWep_chg_disable_timer = 0;
    }
    if (pWep_rh && pWep_rh->mType == 2 && (pWep_rh->mAttr & 0x800000)) {
        weapon_blow_set((classCHARACTER *)this, 0, dmg_dir);
        mWep_chg_disable_timer = 0;
        mCarry_flag = 0;
    }
    if (pWep_lh && pWep_lh->mType == 2 && (pWep_lh->mAttr & 0x800000)) {
        weapon_blow_set((classCHARACTER *)this, 1, dmg_dir);
        mWep_chg_disable_timer = 0;
    }
}

#endif
