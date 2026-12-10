// Recovered from c_character.cpp: com_damage_buttobi_hit_param_set at 0x1b7f10, 444 bytes.
// buttobi hit arm; needs bool guard_off + u8 buttobi_check inlines (no andi / daddiu 1); mNum > 6 not >= 7 for slti at

// classCHARACTER::com_damage_buttobi_hit_param_set  0x1b7f10  (444 bytes)
// While a character is knocked flying (buttobi), arms hit work 6 so its body
// can strike others; the hit is disarmed once the flight is over.

#ifndef RECOVERED_COM_DAMAGE_BUTTOBI_HIT_PARAM_SET_CPP
#define RECOVERED_COM_DAMAGE_BUTTOBI_HIT_PARAM_SET_CPP

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x68 - 1];
    unsigned short mPower;          // +0x68
    unsigned char _pad_6a[0x70 - 0x6a];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[0x80 - 0x78];
    unsigned char mType;            // +0x80
    unsigned char _pad_81[0xb0 - 0x81];
    unsigned long mHit_attr;        // +0xb0
};

class classHIT {
public:
    int mNum;                       // +0x0
    HIT_WORK *get_hit_work_adr(int id);
};

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char mChr_type;        // +0x1
    unsigned char _pad_2[0x30 - 2];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x304 - 0x38];
    short mPower;                   // +0x304
    unsigned char _pad_306[0x430 - 0x306];
    classHIT mHit;                  // +0x430
    unsigned char _pad_434[0x448 - 0x434];
    unsigned long mDamage_attr;     // +0x448
    unsigned char _pad_450[0x47c - 0x450];
    void *mp47c;                    // +0x47c
    void *mp480;                    // +0x480
    unsigned char _pad_484[0x660 - 0x484];
    unsigned char m660;             // +0x660
    unsigned char m661;             // +0x661
    unsigned char _pad_662[0x671 - 0x662];
    signed char m671;               // +0x671

    // inlines: retail tests a bool (no andi) and builds the result in a u8
    bool guard_off() { return !(mCondition2 & 0x20000); }
    unsigned char buttobi_check() { unsigned char ret = 0; if ((mCondition2 & 4) && guard_off()) ret = 1; return ret; }
    void com_damage_buttobi_hit_param_set();
};

void classCHARACTER::com_damage_buttobi_hit_param_set()
{
    int flag;

    flag = 0;
    if ((mDamage_attr & 7) < 4 && mHit.mNum > 6) {
        if (mChr_type) {
            flag = buttobi_check();
        }
        if (flag && !m661) {
            if (m671) {
                m671--;
                mHit.get_hit_work_adr(6)->mFlag = 0;
                return;
            }
            mHit.get_hit_work_adr(6)->mFlag = 1;
            mHit.get_hit_work_adr(6)->mAttr = 0x30000000008UL;
            mHit.get_hit_work_adr(6)->mPower = mPower / 2;
            mHit.get_hit_work_adr(6)->mType = 5;
            if (mp47c || mp480) {
                mHit.get_hit_work_adr(6)->mHit_attr = 0x800000000000UL;
            } else {
                mHit.get_hit_work_adr(6)->mHit_attr = 0x400000000000UL;
            }
            if (m660) {
                m661 = 1;
            }
        } else {
            m671 = 5;
            mHit.get_hit_work_adr(6)->mFlag = 0;
        }
    }
}

#endif
