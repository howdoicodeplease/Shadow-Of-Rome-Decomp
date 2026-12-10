// Recovered from c_character.cpp: weapon_blow_check at 0x1b7e00, 272 bytes.
// group3 clean C

#ifndef RECOVERED_WEAPON_BLOW_CHECK_CPP
#define RECOVERED_WEAPON_BLOW_CHECK_CPP

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char mGroup;          // +0x1
    unsigned char _pad_2[0x458 - 2];
    unsigned long mCondition2;     // +0x458
    int weapon_blow_check(void);
};

extern unsigned char DAT_004be304;
extern unsigned int DAT_004ec270;
extern unsigned char DAT_004b1ac4[] __attribute__((section(".sdata")));

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

int classCHARACTER::weapon_blow_check(void)
{
    int result;

    if (mCondition2 & 0x800000000000)
        result = 100;
    else if (mCondition2 & 0x400000000000)
        result = 50;
    else if (mCondition2 & 0x200000000000)
        result = 10;
    else
        result = 0;
    if (mGroup)
        result = result * DAT_004b1ac4[DAT_004be304] / 100;
    if (RAND_STEP() % 100 < result)
        return 1;
    return 0;
}

#endif
