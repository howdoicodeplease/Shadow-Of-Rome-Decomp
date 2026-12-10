// Recovered from c_efc23.cpp: Set_scr_splash at 0x3ef770, 428 bytes.
// group3 clean C

#ifndef RECOVERED_SET_SCR_SPLASH_CPP
#define RECOVERED_SET_SCR_SPLASH_CPP

// Set_scr_splash at 0x3ef770 (c_efc23.cpp).

class classEFFECT;

class classEFC_SYS_COMMON {
public:
    classEFFECT *call(unsigned long);
};

class classEFC23;

extern classEFC_SYS_COMMON DAT_004e7490;
extern int DAT_004ec270;

extern "C" void efc2302_scr_splash_init(classEFC23 *pEfc, float *Pos, float *norm, unsigned int rgba,
                                        unsigned short radius, unsigned char kind, unsigned char seq);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

classEFFECT *Set_scr_splash(float *Pos, float *norm, unsigned int rgba, unsigned short radius, unsigned char kind)
{
    classEFC23 *pEfc;
    unsigned char seq;
    unsigned char id;
    unsigned char sub;

    switch (kind) {
    case 0:
        sub = 0;
        if (RAND_STEP() & 1) {
            id = 1;
            seq = (RAND_STEP() & 1) + 1;
        } else {
            id = 3;
            seq = (RAND_STEP() & 1) + 4;
        }
        break;
    case 1:
        id = 1;
        sub = 0;
        seq = 0;
        break;
    case 2:
        sub = 2;
        id = 33;
        seq = 3;
        break;
    }
    if ((pEfc = (classEFC23 *)DAT_004e7490.call((unsigned long)id | (unsigned long)sub << 8 | 0x400002230000UL)) != 0) {
        efc2302_scr_splash_init(pEfc, Pos, norm, rgba, radius, kind, seq);
    }
    return (classEFFECT *)pEfc;
}

#endif
