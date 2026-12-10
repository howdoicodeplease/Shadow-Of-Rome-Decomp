// Recovered from c_character.cpp: weapon_equip at 0x1b7910, 336 bytes.

// Recovered from c_character.cpp: classCHARACTER::weapon_equip at 0x1b7910, 336 bytes.
// Allocates a weapon object from the weapon work manager, registers it with
// the model manager and attaches it to this character. The weapon starts at
// pos (or the character's position) with the given life, clamped to the
// weapon table's maximum.

#ifndef RECOVERED_WEAPON_EQUIP_CPP
#define RECOVERED_WEAPON_EQUIP_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classMDR_MAN {
public:
    int info_get(classOBJ_MODEL *pObj);
};

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int type, unsigned int id, unsigned int a3, unsigned int a4);
    void free(classOBJ_MODEL *pObj);
};

class classCHARACTER;

class classWEAPON {
public:
    unsigned char _pad_0[0x10];
    unsigned char mType;            // +0x10
    unsigned char _pad_11[7];
    unsigned char mMode;            // +0x18
    unsigned char mParent_no;       // +0x19
    unsigned char _pad_1a[0x368];
    short mLife;                    // +0x382
    classCHARACTER *pOwner;         // +0x384
    unsigned char _pad_388[0x38];
    sceVu0FVECTOR mPos;             // +0x3c0
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90

    classWEAPON *weapon_equip(int wep_id, int type, int kind, int parent_no, float *pos, int life);
};

struct WEAPON_DATA {
    short life;
    unsigned char _pad_2[38];
};

extern classWORK_MAN DAT_004e69e0;
extern classMDR_MAN mdr_man __attribute__((section(".sdata")));
extern WEAPON_DATA DAT_00451fc0[];

classWEAPON *classCHARACTER::weapon_equip(int wep_id, int type, int kind, int parent_no, float *pos, int life)
{
    classWEAPON *pWep;

    pWep = (classWEAPON *)DAT_004e69e0.malloc(4, wep_id, 0, kind);
    if (pWep != 0) {
        if (mdr_man.info_get((classOBJ_MODEL *)pWep) == 0) {
            DAT_004e69e0.free((classOBJ_MODEL *)pWep);
            return 0;
        }
        if (pos != 0) {
            sceVu0CopyVector(pWep->mPos, pos);
        } else {
            sceVu0CopyVector(pWep->mPos, mPos);
        }
        if (life < 0 || DAT_00451fc0[wep_id].life < life) {
            life = DAT_00451fc0[wep_id].life;
        }
        pWep->mType = type;
        pWep->pOwner = this;
        pWep->mMode = 2;
        pWep->mParent_no = parent_no;
        pWep->mLife = life;
    }
    return pWep;
}

#endif
