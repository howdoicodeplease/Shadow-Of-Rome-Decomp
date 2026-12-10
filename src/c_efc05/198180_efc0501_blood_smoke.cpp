// Recovered from c_efc05.cpp: efc0501_blood_smoke at 0x198180, 312 bytes.
// Identical body to efc050d_blood_whip (0x196fb0) with the state-1 m24 increment changed from 4 to 8; the two retail methods differ by exactly that immediate.

#ifndef RECOVERED_EFC0501_BLOOD_SMOKE_CPP
#define RECOVERED_EFC0501_BLOOD_SMOKE_CPP

class classEFC05 {
public:
    char pad0[0x10];
    unsigned short m10;
    char pad1[0x23 - 0x12];
    unsigned char m23;
    unsigned short m24;
    char pad2[0x2c - 0x26];
    unsigned char m2c;
    char pad3[0x70 - 0x2d];
    float m70[4];
    float m80[4];
    int m90;

    void efc0501_blood_smoke();
};

extern int DAT_004ec270 __attribute__((section(".data")));
extern "C" void func_103268(float *, float *, float);

void classEFC05::efc0501_blood_smoke()
{
    switch (m2c) {
    case 0:
        m2c = 1;
    case 1:
        m24 += 8;
        if (--m90 == 0) {
            int seed = DAT_004ec270;
            int doubled = seed * 2;
            seed = doubled + ((unsigned int)seed >> 31) + 1;
            seed ^= 0x873ca9e5;
            DAT_004ec270 = seed;
            m90 = (seed & 0xf) + 1;
            m2c = 2;
        }
        func_103268(m70, m70, 0.97f);
        func_103268(m80, m80, 0.97f);
        break;
    case 2:
        if (--m90 == 0)
            m2c = 3;
        break;
    case 3:
        if (--m23 == 0)
            m10 |= 0x8000;
        break;
    }
}

#endif
