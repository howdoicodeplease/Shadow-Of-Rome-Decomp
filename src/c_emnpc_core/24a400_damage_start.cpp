// Recovered from c_emnpc_core.cpp: damage_start at 0x24a400, 400 bytes.
// classEMNPC_CORE::damage_start: single-case switch on throw state, x > 1 for slti at

#ifndef RECOVERED_DAMAGE_START_CPP
#define RECOVERED_DAMAGE_START_CPP

class classOBJ_MODEL;

class classWEAPON {
public:
    unsigned char _pad_0[0x397];
    signed char mType;         // +0x397
    unsigned char _pad_398[0x4e8 - 0x398];
    unsigned long mAttr;       // +0x4e8
    void throw_param_set(int, classOBJ_MODEL *);
};

class classEMNPC_CORE;
typedef int (*DMG_FUNC)(classEMNPC_CORE *, int);

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;       // +0x15
    unsigned char mRno2;       // +0x16
    unsigned char mRno3;       // +0x17
    unsigned char _pad_18[0x4c9 - 0x18];
    unsigned char m4c9;
    unsigned char _pad_4ca[0x4cc - 0x4ca];
    signed char m4cc;
    unsigned char _pad_4cd[0x51c - 0x4cd];
    classWEAPON *mpWeapon_rh;  // +0x51c
    classWEAPON *mpWeapon_lh;  // +0x520
    void *m524;
    unsigned char _pad_528[0x5d6 - 0x528];
    signed char m5d6;
    unsigned char _pad_5d7[0x66c - 0x5d7];
    unsigned char m66c;
    unsigned char _pad_66d[0x673 - 0x66d];
    signed char m673;
    unsigned char _pad_674[0x6c8 - 0x674];
    DMG_FUNC mpDamage_func;    // +0x6c8
    unsigned char _pad_6cc[0x710 - 0x6cc];
    unsigned int mCtrl_attr;   // +0x710
    unsigned char _pad_714[0x71c - 0x714];
    unsigned char m71c;
    unsigned char _pad_71d[0x72e - 0x71d];
    signed char m72e;
    unsigned char _pad_72f[0x732 - 0x72f];
    unsigned char m732;
    unsigned char _pad_733[0x74e - 0x733];
    signed char m74e;
    unsigned char _pad_74f[0x753 - 0x74f];
    signed char m753;
    unsigned char _pad_754[0x755 - 0x754];
    unsigned char m755;
    unsigned char m756;
    unsigned char _pad_757[0x75d - 0x757];
    signed char m75d;
    signed char m75e;
    unsigned char _pad_75f[0x78b - 0x75f];
    unsigned char m78b;
    unsigned char _pad_78c[0x7ca - 0x78c];
    unsigned char m7ca;
    void damage_wep_blow(void);
    void damage_start(int dmg_id, int drop_cancel);
};

void classEMNPC_CORE::damage_start(int dmg_id, int drop_cancel)
{
    if (m75d != -1)
        m75e = m75d;
    m66c = 0;
    m78b = 0;
    m7ca = 1;
    if (mpDamage_func && mpDamage_func(this, dmg_id)) {
        if (drop_cancel == 0 && !(mCtrl_attr & 0x200) && dmg_id != 13 && dmg_id != 8)
            damage_wep_blow();
        switch (m75d) {
        case 2:
            if (mpWeapon_rh && (mpWeapon_rh->mAttr & 3) == 3 && mpWeapon_rh->mType == 2)
                mpWeapon_rh->throw_param_set(3, 0);
            break;
        }
        if (m4cc > 1) {
            if (m524) {
                m4cc = 2;
            } else {
                m4cc = 1;
                m5d6++;
            }
        }
        mRno1 = 2;
        mRno2 = 0;
        mRno3 = 0;
        m4c9 = 0;
        m732 = 0;
        m71c = 1;
        m753 = dmg_id;
        m74e = -1;
        if (m72e < 2)
            m72e = 0;
        m755 = 0;
        m756 = 1;
        m673 = -1;
    }
}

#endif
