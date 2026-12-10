// Recovered from c_emnpc_core.cpp: stand_damage_cancel_check at 0x24a100, 264 bytes.
// stand_damage_cancel_check

#ifndef RECOVERED_STAND_DAMAGE_CANCEL_CHECK_CPP
#define RECOVERED_STAND_DAMAGE_CANCEL_CHECK_CPP

// classEMNPC_CORE::stand_damage_cancel_check at 0x24a100 (264 bytes, c_emnpc_core.cpp).

class classMOTION_SPLINE;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x20];
    unsigned long mStatus0;    // +0x20
    unsigned char _pad_28[0x38 - 0x28];
    unsigned long mStatus2;    // +0x38
    unsigned char _pad_40[540 - 0x40];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x382 - 0x220];
    short mLife;               // +0x382
    unsigned char _pad_384[0x4c8 - 0x384];
    signed char mJump_flag;    // +0x4c8
    unsigned char _pad_4c9[0x710 - 0x4c9];
    unsigned int mCtrl_attr;   // +0x710
    unsigned char _pad_714[0x72c - 0x714];
    signed char mCounter_check_count;     // +0x72c
    signed char mCounter_guard_trg_count; // +0x72d
    unsigned char _pad_72e[0x78b - 0x72e];
    signed char mDamage_cancel_flag;      // +0x78b
    int stand_damage_cancel_check(void);
};

extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);

static inline int counter_ck(classEMNPC_CORE * p)
{
    if (p->mLife >= 0 && !(p->mStatus2 & 8) && !p->mJump_flag && p->mCounter_guard_trg_count
        && !(p->mCounter_check_count < p->mCounter_guard_trg_count))
        return 1;
    return 0;
}

int classEMNPC_CORE::stand_damage_cancel_check(void)
{
    if (mLife >= 0 && !(mStatus0 & 0x20000000000UL)) {
        if ((mCtrl_attr & 1) ? 0 : ((unsigned long)seq_get(mpMotion_spline, 0) & 0x20000)) {
            if (mDamage_cancel_flag)
                return 1;
            if (counter_ck(this))
                return 2;
        }
    }
    return 0;
}

#endif
