// Recovered from wep_opt.cpp: wp0b_prog_hold at 0x2721e0, 752 bytes.
// wp0b prog hold

// Recovered from wep_opt.cpp: wp0b_prog_hold at 0x2721e0, 752 bytes.
// Weapon 0b "held" program. Step 0 attaches the weapon to its holder's
// hand (or, with no other holder, waits 1 or 256 frames depending on bit 9
// of 0x4e483c). Steps 1-2 play its effect by thrown type: effect 17 at
// joint 1 for types 1 and 3, or for type 2 a controller 8 dropped on the
// floor under it. A failed attach kills it. Step 3 counts down the two
// timers (removing it once its holder vanishes), and step 4 fades it out
// over 128 frames before killing it.

#ifndef RECOVERED_WP0B_PROG_HOLD_CPP
#define RECOVERED_WP0B_PROG_HOLD_CPP

#include "include/vu0.h"

class classEFFECT;
class classOBJ_MODEL;

class classADJ_SCR_LINE {
public:
    unsigned char _pad_0[1];
    int floor_check_pos(float *pos, float *pHeight);
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[1];
    void set_parts_all_semi(unsigned long Alpha, unsigned int Alpha_level);
};

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int group, unsigned int id, unsigned int type, unsigned int kind);
};

class classWORK_CORE {
public:
    unsigned char mFlag;            // +0x0
};

class classOM {
public:
    unsigned char _pad_0[0x18];
    unsigned char mEvent;           // +0x18
    unsigned char _pad_19[0x77];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x1d0];
    short mTimer0;                  // +0x270
    short mTimer1;                  // +0x272
    unsigned char _pad_274[0x10c];
    int mParam;                     // +0x380
};

class classWEAPON {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;            // +0x15
    unsigned char _pad_16[4];
    unsigned char mRno2;            // +0x1a
    unsigned char mFlag1b;          // +0x1b
    unsigned char _pad_1c[0x34];
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_51[0x3f];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x40];
    sceVu0FMATRIX *mpMat;           // +0xe0
    unsigned char _pad_e4[0x18c];
    short mTimer0;                  // +0x270
    short mTimer1;                  // +0x272
    unsigned char _pad_274[0x110];
    classWORK_CORE *mpOwner;        // +0x384
    unsigned char _pad_388[0x68];
    classADJ_SCR_LINE mLine;        // +0x3f0
    unsigned char _pad_3f1[0x109];
    unsigned char mAlpha;           // +0x4fa

    int hold_pos_set(int jnt_no);
    void weapon_move_kill(void);
};

extern classWORK_MAN DAT_004e69e0;

classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);

void wp0b_prog_hold(classWEAPON *pWep)
{
    sceVu0FVECTOR pos;
    float height;
    classOM *pOm;

    pWep->mFlag1b = 1;
    switch (pWep->mRno1) {
    case 0:
        if (pWep->mpOwner != 0 && pWep != (classWEAPON *)pWep->mpOwner) {
            if (pWep->hold_pos_set(1)) {
                pWep->mTimer0 = 128;
                pWep->mRno1 = 2;
            } else {
                pWep->mRno1 = 1;
            }
        } else {
            if (*(unsigned int *)0x4e483c & 0x200) {
                pWep->mTimer0 = 1;
            } else {
                pWep->mTimer0 = 256;
            }
            pWep->mRno1 = 2;
        }
        pWep->mTimer1 = 3;
        break;
    case 1:
    case 2:
        switch (pWep->mRno2 & 0xf) {
        case 0:
            break;
        case 1:
        case 3:
            Set_all_tbl_efc_pos(17, 2048, pWep->mpMat[1][3]);
            break;
        case 2:
            sceVu0CopyVector(pos, pWep->mPos);
            pos[1] += 20.0f;
            if (pWep->mLine.floor_check_pos(pos, &height)) {
                pOm = (classOM *)DAT_004e69e0.malloc(12, 8, 2, 0);
                if (pOm != 0) {
                    Vu0CopyVector(pOm->mPos, pWep->mPos);
                    pOm->mPos[1] = height;
                    pOm->mTimer0 = 200;
                    pOm->mTimer1 = 1800;
                    pOm->mEvent = 0;
                    pOm->mParam = 0;
                }
            }
            break;
        }
        if (pWep->mRno1 == 1) {
            pWep->weapon_move_kill();
            break;
        }
        pWep->mRno1 = 3;
    case 3:
        if (pWep->mpOwner != 0 && (pWep->mpOwner->mFlag & 8)) {
            pWep->weapon_move_kill();
            break;
        }
        if (pWep->mTimer1 > 0) {
            if (--pWep->mTimer1 == 0) {
                pWep->mAlpha = 255;
            }
        } else if (pWep->mTimer0 > 0) {
            if (--pWep->mTimer0 == 0) {
                pWep->mTimer0 = 128;
                pWep->mRno1 = 4;
            }
        }
        break;
    case 4:
        if (pWep->mpOwner != 0 && (pWep->mpOwner->mFlag & 8)) {
            pWep->weapon_move_kill();
            break;
        }
        pWep->mModel.set_parts_all_semi(((unsigned long)pWep->mTimer0 << 32) | 100, 32);
        if (pWep->mTimer0-- == 0) {
            pWep->weapon_move_kill();
        }
        break;
    }
}

#endif
