// Recovered from em_human_func.cpp: Human_init_last at 0x256490, 276 bytes.
// single-case switch on the 64-bit kind

// Recovered from em_human_func.cpp: Human_init_last at 0x256490, 276 bytes.

#ifndef RECOVERED_HUMAN_INIT_LAST_CPP
#define RECOVERED_HUMAN_INIT_LAST_CPP

class classADJ_SCR {
public:
    float rad_get(int);
};
struct EM_UNIT {
    char pad0[0x668];
    float m668;
};
class classEMNPC_CORE {
public:
    void dead_set_check();
};
class classEMNPC_EX {
public:
    char pad0[0x15];
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    char pad18[0x20 - 0x18];
    unsigned long long m20;
    unsigned long long m28;
    unsigned long long m30;
    unsigned long long m38;
    char pad40[0x3b0 - 0x40];
    classADJ_SCR mAdj;
    char pad3b1[0x450 - 0x3b1];
    unsigned char m450;
    char pad451[0x662 - 0x451];
    short m662;
    char pad664[0x700 - 0x664];
    unsigned long long m700;
    unsigned long long m708;
    unsigned int m710;
    unsigned int m714;
    char pad718[0xa00 - 0x718];
    EM_UNIT *mpUnit;
};
extern unsigned char DAT_004b1ad0[];
extern unsigned char DAT_004be304;

void Human_init_last(classEMNPC_EX *pEm)
{
    EM_UNIT *pUnit = pEm->mpUnit;
    pEm->m15 = 1;
    pEm->m16 = 0;
    pEm->m17 = 0;
    switch (pEm->m708) {
    case 0x1000000000ULL:
        pEm->m710 |= 0x800000;
        break;
    }
    pEm->m20 = pEm->m28 = pEm->m700;
    pEm->m30 = pEm->m38 = pEm->m708;
    pUnit->m668 = 2.0f * pEm->mAdj.rad_get(0) + 30.0f;
    ((classEMNPC_CORE *)pEm)->dead_set_check();
    if ((pEm->m714 & 0x40) != 0 && pEm->m450 == 1) {
        pEm->m662 = (DAT_004b1ad0[DAT_004be304] << 8) / 100;
    }
}

#endif
