// Recovered from c_emnpc_core.cpp: live_status_change_A at 0x24cd40, 284 bytes.
// live_status_change_A

#ifndef RECOVERED_LIVE_STATUS_CHANGE_A_CPP
#define RECOVERED_LIVE_STATUS_CHANGE_A_CPP

// classEMNPC_CORE::live_status_change_A at 0x24cd40 (284 bytes, c_emnpc_core.cpp).

class classEMNPC_CORE {
public:
    unsigned char _pad_0[48];
    unsigned long mCondition2; // +0x30
    unsigned long mCondition3; // +0x38
    unsigned char _pad_40[0x74f - 0x40];
    signed char mLive_status;  // +0x74f
    unsigned char _pad_750[45];
    signed char mDie_recover_flag; // +0x77d
    unsigned char mDie_cnt;    // +0x77e
    unsigned char _pad_77f[79];
    signed char mAttack_char_group; // +0x7ce
    unsigned char _pad_7cf[6];
    signed char mKill_char_group; // +0x7d5
    void live_status_change_A(void);
};

extern "C" void die_type_check(classEMNPC_CORE *);

void classEMNPC_CORE::live_status_change_A(void)
{
    if (mDie_cnt > 0) {
        if (mCondition3 & 0x400000000UL) {
            mDie_recover_flag = 1;
            if (mDie_cnt < 255)
                mDie_cnt++;
        }
    } else {
        mDie_cnt = 1;
    }
    switch (mLive_status) {
    case 0:
    case 48:
        mKill_char_group = mAttack_char_group;
        mCondition2 |= 0x2000000000UL;
        mLive_status = 20;
        die_type_check(this);
        break;
    case 16:
    case 17:
    case 20:
    case 21:
    case 24:
    case 25:
        mLive_status = 21;
        break;
    case 32:
    case 33:
        mLive_status = 33;
        break;
    }
}

#endif
