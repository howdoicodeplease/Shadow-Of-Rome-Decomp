// Recovered from c_efc05.cpp: efc0500_blood_normal at 0x1982c0, 312 bytes.
// Sibling of efc050d_blood_whip (0x196fb0): same classEFC05 body with m24 += 1 instead of +4; cloned and layout-corrected.

#ifndef RECOVERED_EFC0500_BLOOD_NORMAL_CPP
#define RECOVERED_EFC0500_BLOOD_NORMAL_CPP

// Recovered from c_efc05.cpp: efc0500_blood_normal at 0x196fb0, 312 bytes.
// classEFC05 method: state 0 advances to state 1; state 1 adds 1 to m24, decrements m90 and, at zero, advances the 0x4ec270 seed (seed*2 + (unsigned)seed>>31 + 1, xor 0x873ca9e5), reloads m90 from seed&0xf + 1 and sets state 2, then scales m70 and m80 by 0.97f; state 2 advances to 3 when m90 expires; state 3 raises m10 bit 15 when m23 reaches zero.

#ifndef RECOVERED_EFC050D_BLOOD_WHIP_CPP
#define RECOVERED_EFC050D_BLOOD_WHIP_CPP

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

    void efc0500_blood_normal();
};

extern int DAT_004ec270 __attribute__((section(".data")));
extern "C" void func_103268(float *, float *, float);

void classEFC05::efc0500_blood_normal()
{
    switch (m2c) {
    case 0:
        m2c = 1;
    case 1:
        m24 += 1;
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

#endif
