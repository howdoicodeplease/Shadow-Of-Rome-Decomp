// Recovered from c_map.cpp: main at 0x2fd610, 348 bytes.
// classMAP::main

#ifndef RECOVERED_MAIN_CPP
#define RECOVERED_MAIN_CPP

// classMAP::main at 0x2fd610 (c_map.cpp).

class classMAP {
public:
    unsigned char _pad_0[8];
    unsigned char mRno0;           // +0x8
    unsigned char _pad_9[3];
    unsigned char mc;              // +0xc
    unsigned char mFlag;           // +0xd
    unsigned char _pad_e[6];
    short m14;                     // +0x14
    int main(void);
    int exit_check(void);
};

extern unsigned int DAT_004bd318;
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

int classMAP::main(void)
{
    int ret;
    unsigned char flag_tmp;
    unsigned int key;

    key = DAT_004bd318;
    ret = 0;
    flag_tmp = mFlag & 1;
    switch (mRno0) {
    case 0:
        mRno0++;
        mc = 1;
    case 1:
        if (key & 0x40000) {
            se_call(0x9000400, (unsigned int)this, 0, 0, 0, 0);
            flag_tmp = (flag_tmp == 0);
        }
        if (mFlag & 1) {
            m14 += (short)((36 - m14) >> 2);
            if (m14 > 36) {
                m14 = 36;
            }
        } else {
            m14 += (short)((-160 - m14) >> 2);
            if (m14 < -160) {
                m14 = -160;
            }
        }
        mFlag &= ~1;
        mFlag |= flag_tmp;
        if (exit_check() != 0) {
            ret = -1;
        }
        break;
    }
    return ret;
}

#endif
