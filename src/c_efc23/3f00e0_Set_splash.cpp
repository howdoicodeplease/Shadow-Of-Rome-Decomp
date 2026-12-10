// Recovered from c_efc23.cpp: Set_splash at 0x3f00e0, 416 bytes.
// splash spawner; assignment inside the if tests the call result before the copy

// Set_splash  0x3f00e0  (416 bytes)
// Spawns a water splash effect (efc23): type 0 picks one of four random
// splash variants, type 1 the plain one. Nothing is spawned while the
// effect-off bit of the save flags is set.

#ifndef RECOVERED_SET_SPLASH_CPP
#define RECOVERED_SET_SPLASH_CPP

class classEFFECT;

class classEFC_SYS_COMMON {
public:
    classEFFECT *call(unsigned long);
};

class classEFC23 {
public:
    void efc2301_splash_init(float *Pos, float *Spd, float grav, unsigned short rad,
                             unsigned char type, unsigned char seq);
};

extern unsigned char DAT_00551403;
extern classEFC_SYS_COMMON DAT_004e7490;
extern int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

classEFFECT *Set_splash(float *Pos, float *Spd, float grav, unsigned short rad, unsigned char type)
{
    classEFC23 *pEfc;
    unsigned char seq;
    unsigned char id;

    if (DAT_00551403 & 1) {
        return 0;
    }
    switch (type) {
    case 0:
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
        seq = 0;
        break;
    }
    if ((pEfc = (classEFC23 *)DAT_004e7490.call((unsigned long)id | 0x400001230000UL)) != 0) {
        pEfc->efc2301_splash_init(Pos, Spd, grav, rad, type, seq);
    }
    return (classEFFECT *)pEfc;
}

#endif
