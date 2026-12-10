// Recovered from c_emnpc_core.cpp: die_start at 0x249d10, 520 bytes.

#ifndef RECOVERED_DIE_START_CPP
#define RECOVERED_DIE_START_CPP

class classEMNPC_CORE;
class classENEMY_MAN {
public:
    void die_cnt_set(classEMNPC_CORE *pEm);
};
extern classENEMY_MAN DAT_004e7ce0;

class classEMNPC_CORE {
public:
    char pad0[0x15];
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    char pad1[0x20 - 0x18];
    unsigned long m20;
    unsigned long m28;
    unsigned long m30;
    char pad2[0x28c - 0x38];
    unsigned int m28c;
    char pad3[0x4c9 - 0x290];
    unsigned char m4c9;
    char pad4[0x4cc - 0x4ca];
    signed char m4cc;
    unsigned char m4cd;
    char pad5[0x514 - 0x4ce];
    int m514;
    char pad6[0x524 - 0x518];
    int m524;
    char pad7[0x5d6 - 0x528];
    signed char m5d6;
    char pad8[0x6c8 - 0x5d7];
    void (*m6c8)(classEMNPC_CORE *pEm, int id);
    char pad9[0x732 - 0x6cc];
    unsigned char m732;
    char pad10[0x74e - 0x733];
    signed char m74e;
    signed char m74f;
    char pad11[0x75d - 0x750];
    signed char m75d;
    signed char m75e;
    char pad12[0x77c - 0x75f];
    signed char m77c;
    char pad13[0x781 - 0x77d];
    signed char m781;
    signed char m782;
    char pad14[0x78c - 0x783];
    int m78c;
    char pad15[0x7ce - 0x790];
    signed char m7ce;
    char pad16[0x7d5 - 0x7cf];
    signed char m7d5;

    void die_start(int type);
    void damage_wep_blow(void);
    void die_type_check(void);
};

void classEMNPC_CORE::die_start(int type)
{
    m15 = 3;
    m16 = 0;
    m17 = 0;
    m4c9 = 0;
    m28c |= 0x1000;
    m78c = m514;
    m514 = 0;
    m4cd = 10;
    m732 = 0;
    m74e = -1;
    if (m75d != -1) {
        m75e = m75d;
    }
    if (type == 0 && m6c8) {
        m6c8(this, 128);
    }
    if (m77c == 0 && m4cc > 1) {
        if (m524) {
            m4cc = 2;
        } else {
            m4cc = 1;
            m5d6++;
        }
    }
    if (((m20 | m28) & 0x20000000000ULL) && m781 == 0) {
        m781 = 1;
        m781 = 1;
        m782 = 127;
    }
    DAT_004e7ce0.die_cnt_set(this);
    switch (m74f) {
    case 0:
    case 48:
        m7d5 = m7ce;
        m74f = 16;
        m30 |= 0x2000000000ULL;
        damage_wep_blow();
        die_type_check();
        break;
    case 16:
    case 17:
    case 24:
    case 25:
        m74f = 17;
        break;
    case 20:
        m74f = 24;
        break;
    case 21:
        m74f = 25;
        break;
    case 33:
        m74f = 32;
        break;
    }
}

#endif
