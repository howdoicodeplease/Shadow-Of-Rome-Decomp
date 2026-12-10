// Recovered from wep_opt.cpp: Wpe5_prog at 0x26bce0, 400 bytes.
// Wpe5 prog

// Recovered from wep_opt.cpp: Wpe5_prog at 0x26bce0, 400 bytes.
// Weapon e5 program. While the weapon still has durability left, it picks the
// damage look (+0x4) from how much remains: type 229 switches at half, every
// other type at two thirds and one third. Once it is used up, type 229 (unless
// already in mode 13) switches to mode 13, spawns object 98 at its holder's
// position and plays effect 38; other types play effect 38 when in mode 9 and
// the second mode is not 9.

#ifndef RECOVERED_WPE5_PROG_CPP
#define RECOVERED_WPE5_PROG_CPP

#include "include/vu0.h"

class classEFFECT;
class classOBJ_MODEL;

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int kind, unsigned int type, unsigned int arg0, unsigned int arg1);
};

class classWORK_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classOM {
public:
    unsigned char _pad_0[0x390];
    sceVu0FVECTOR mSet_pos;         // +0x390
    unsigned char _pad_3a0[0x2f0];
    classWORK_CORE *mpParent;       // +0x690
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mType;            // +0x2
    unsigned char _pad_3;
    unsigned char mDamage_disp;     // +0x4
    unsigned char _pad_5[0x8b];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x2e0];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    classWORK_CORE *mpOwner;        // +0x384
    unsigned char _pad_388[0xf];
    signed char mMode;              // +0x397
    signed char mMode2;             // +0x398

    void status_set(int mode);
};

extern classWORK_MAN DAT_004e69e0;

classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);

void Wpe5_prog(classWEAPON *pWep)
{
    classOM *pOm;

    if (pWep->mLife <= 0) {
        if (pWep->mType != 229) {
            if (pWep->mMode != 9) {
                return;
            }
            if (pWep->mMode2 == 9) {
                return;
            }
            Set_all_tbl_efc_pos(38, 1024, pWep->mPos);
        } else {
            if (pWep->mMode == 13) {
                return;
            }
            pWep->status_set(13);
            pOm = (classOM *)DAT_004e69e0.malloc(8, 98, 0, 0);
            if (pOm != 0) {
                pOm->mpParent = pWep->mpOwner;
                sceVu0CopyVector(pOm->mSet_pos, pWep->mpOwner->mPos);
            }
            Set_all_tbl_efc_pos(38, 1024, pWep->mPos);
        }
    } else {
        if (pWep->mType != 229) {
            if (pWep->mLife > pWep->mLife_max * 2 / 3) {
                pWep->mDamage_disp = 0;
            } else if (pWep->mLife > pWep->mLife_max / 3) {
                pWep->mDamage_disp = 1;
            } else if (pWep->mLife > 0) {
                pWep->mDamage_disp = 2;
            }
        } else {
            if (pWep->mLife > pWep->mLife_max / 2) {
                pWep->mDamage_disp = 0;
            } else {
                pWep->mDamage_disp = 1;
            }
        }
    }
}

#endif
