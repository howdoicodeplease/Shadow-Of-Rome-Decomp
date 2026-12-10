// Recovered from c_efc05.cpp: efc0507_blood_pool at 0x197460, 504 bytes.

#ifndef RECOVERED_EFC0507_BLOOD_POOL_CPP
#define RECOVERED_EFC0507_BLOOD_POOL_CPP

#include "include/vu0.h"
class classEFFECT;
class classSCR_BLOOD;

class classEFC05 {
public:
    char pad0[4];
    unsigned int m4;
    char pad8[0x10 - 0x8];
    unsigned short m10;
    char pad12[0x23 - 0x12];
    unsigned char m23;
    unsigned short m24;
    char pad26[0x2c - 0x26];
    unsigned char m2c;
    char pad2d[0x50 - 0x2d];
    sceVu0FVECTOR m50;
    sceVu0FVECTOR m60;
    char pad70[0x90 - 0x70];
    int m90;
    char pad94[4];
    int m98;
    void efc0507_blood_pool(void);
};

extern float DAT_004272f0[64];
extern unsigned int DAT_004ec270;
extern unsigned char DAT_0055f960[];
extern unsigned char DAT_004e7490[];
extern "C" unsigned char entry(void *, classEFFECT *, unsigned char);
extern "C" classEFC05 * call(void *, unsigned long);
extern "C" void efc0502_blood_earth_init(classEFC05 *, classEFC05 *);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void classEFC05::efc0507_blood_pool(void)
{
    classEFC05 * pEfc_child;
    float * pFrnd = DAT_004272f0;

    switch (m2c) {
    case 0:
        m24 += 96;
        if (++m90 == 8) {
            m2c = 1;
            m2c = 2;
            entry(DAT_0055f960, (classEFFECT *)this, 0);
        }
        if ((pEfc_child = call(DAT_004e7490, ((unsigned long)m4 & 0xffffffffUL) << 32)) != 0) {
            efc0502_blood_earth_init(pEfc_child, this);
            pEfc_child->m50[0] += 150.0f * (pFrnd[RAND_STEP() & 0x3f] - 0.5f);
            pEfc_child->m50[2] += 100.0f * (pFrnd[RAND_STEP() & 0x3f] - 0.5f);
            sceVu0CopyVector(pEfc_child->m60, pEfc_child->m50);
        }
        break;
    case 1:
        if (m98 != 0)
            m2c = 2;
        break;
    case 2:
        if (--m23 == 0)
            m2c = 3;
        break;
    case 3:
        m10 |= 0x8000;
        break;
    }
}

#endif
