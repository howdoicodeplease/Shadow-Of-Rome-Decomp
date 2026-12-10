// Recovered from om42.cpp: om42_init at 0x2f3720, 188 bytes.
// local vector initializers in .data at 0x466470; ActAtr.hit_set

#ifndef RECOVERED_OM42_INIT_CPP
#define RECOVERED_OM42_INIT_CPP

// Recovered from om42.cpp: om42_init at 0x2f3720, 188 bytes.
// Resets the routine numbers and registers the object's hit volume.

#include "include/vu0.h"

struct ACT_ATR_PARAM;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
};

class classOM : public classOBJ_MODEL {
public:
    unsigned char _pad_18[0x270 - 0x18];
    short mTimer0; // +0x270
    unsigned char _pad_272[0x304 - 0x272];
    short mWeight; // +0x304
};

struct OM42_FREE {
    ACT_ATR_PARAM* pHit; // +0
    short mode;          // +4
    short count;         // +6
};

class classACT_ATR {
public:
    ACT_ATR_PARAM* hit_set(unsigned char id, unsigned char type, classOBJ_MODEL* pOya,
                           float* pos1, float (*pOfs)[4], short dir, short hit_dir,
                           short hit_fan, unsigned short flags);
};

extern classACT_ATR ActAtr;
extern char DAT_004a0b00[];
extern "C" void FUN_00126f60(char*, ...);

void om42_init(classOM * pOm)
{
    OM42_FREE * pOf;

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    sceVu0FVECTOR size0 = {100.0f, 50.0f, 50.0f, 0.0f};
    sceVu0FVECTOR ofs = {0.0f, 50.0f, 0.0f, 0.0f};
    pOf = (OM42_FREE*)((char*)pOm + 0x780);
    pOf->pHit = ActAtr.hit_set(5, 1, pOm, size0, (float (*)[4])ofs, 0, 0, 0, 0);
    if (!pOf->pHit) {
        FUN_00126f60(DAT_004a0b00);
    }
    pOm->mWeight = 0;
    pOf->mode = 0;
    pOf->count = 2;
}

#endif
