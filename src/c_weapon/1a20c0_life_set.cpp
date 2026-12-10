// Recovered from c_weapon.cpp: life_set at 0x1a20c0, 216 bytes.
// classWEAPON::life_set matched (group2)

#ifndef RECOVERED_LIFE_SET_CPP
#define RECOVERED_LIFE_SET_CPP

// classWEAPON::life_set at 0x1a20c0 (c_weapon.cpp).

class classWEAPON {
public:
    unsigned char _pad_0[0x382];
    short mLife;                   // +0x382
    unsigned char _pad_384[0x4e8 - 0x384];
    unsigned long mWep_attr;       // +0x4e8
    int life_set(int mode, int dmg);
};

extern unsigned char DAT_004be318;
extern unsigned int DAT_004be564;

extern "C" int Wep_break_able_check(unsigned long);

int classWEAPON::life_set(int mode, int dmg)
{
    if (mode == 0) {
        if (DAT_004be318 == 3) {
            return mLife;
        }
        if ((DAT_004be564 & 0x80) && (mWep_attr & 0x2000000000)) {
            return mLife;
        }
        mLife += (short)dmg;
    } else {
        mLife = dmg;
    }
    if (Wep_break_able_check(mWep_attr)) {
        if (mLife < 0) {
            mLife = 0;
        }
    } else {
        if (mLife <= 0) {
            mLife = 1;
        }
    }
    return mLife;
}

#endif
