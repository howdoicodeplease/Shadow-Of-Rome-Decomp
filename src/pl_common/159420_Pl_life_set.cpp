// Recovered from pl_common.cpp: Pl_life_set at 0x159420, 616 bytes.
// Pl_life_set: damage scaled in the life param itself, assignment-in-compare

#ifndef RECOVERED_PL_LIFE_SET_CPP
#define RECOVERED_PL_LIFE_SET_CPP

// Pl_life_set (0x159420): changes the player's life. A negative flag sets
// it outright (capped at the maximum); a positive amount heals up to the
// maximum. Damage is ignored while invincible; on foot it is scaled by
// the difficulty rate (separate table in mode 1) and reduced further when
// under half life, never rounding to 0, and a player at exactly 0 dies
// (-1). Returns -1 when dead. Bit 0x800 of DAT_004be564 blocks all changes
// except forced ones (flag < -1).

class classPLAYER {
public:
    unsigned char _pad_0[0x380];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x448 - 0x384];
    unsigned long mCondition2;      // +0x448
    unsigned char _pad_450[0x4cd - 0x450];
    signed char mMuteki_flag;       // +0x4cd
};

extern unsigned int DAT_004be564;
extern unsigned char DAT_004be304;
extern unsigned char DAT_00551401;
extern unsigned char DAT_004b1a88[4] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1a8c[4] __attribute__((section(".sdata")));

int Pl_life_set(classPLAYER * pPl, int life, int flag)
{
    if ((DAT_004be564 & 0x800) && flag > -2) {
        return 0;
    }
    if (flag < 0) {
        if (pPl->mLife_max < (pPl->mLife = life)) {
            pPl->mLife = pPl->mLife_max;
        }
        if (pPl->mLife >= 0) {
            return 0;
        }
        return -1;
    }
    if (life >= 0) {
        if (pPl->mLife_max < (pPl->mLife += life)) {
            pPl->mLife = pPl->mLife_max;
        }
    } else {
        if (pPl->mMuteki_flag) {
            return 0;
        }
        if (pPl->mLife < 0) {
            return -1;
        }
        if (!(pPl->mCondition2 & 0xc0)) {
            if (DAT_00551401 == 1) {
                life = life * DAT_004b1a8c[DAT_004be304] / 100;
            } else {
                life = life * DAT_004b1a88[DAT_004be304] / 100;
            }
            if (pPl->mLife < pPl->mLife_max / 2) {
                life = life * (pPl->mLife * 10 / pPl->mLife_max + 5) / 10;
            }
            if (!life) {
                life = -1;
            }
            if (!pPl->mLife) {
                pPl->mLife = -1;
                return -1;
            }
            if ((pPl->mLife += life) < 0) {
                pPl->mLife = 0;
            }
        } else {
            if ((pPl->mLife += life) < 0) {
                pPl->mLife = -1;
            }
        }
    }
    return 0;
}

#endif
