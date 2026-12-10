// Recovered from c_character.cpp: weapon_blow_set at 0x1b7a90, 264 bytes.
// classCHARACTER::weapon_blow_set

#ifndef RECOVERED_WEAPON_BLOW_SET_CPP
#define RECOVERED_WEAPON_BLOW_SET_CPP

// classCHARACTER::weapon_blow_set  0x1b7a90  (264 bytes)
// Knocks the held weapon away: it faces away from the attacker (or a
// random direction behind/ahead of the holder when there is none), is
// thrown, and the character is flagged as having lost it.

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x30];
    unsigned long mFlag;            // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
};

class classWEAPON : public classOBJ_MODEL {
public:
    unsigned char _pad_b8[0x4e8 - 0xb8];
    unsigned long mWep_attr;        // +0x4e8
    int throw_param_set(int type, classOBJ_MODEL *pChr);
};

int Dir_get(float x0, float z0, float x1, float z1);

class classCHARACTER : public classOBJ_MODEL {
public:
    unsigned char _pad_b8[0x478 - 0xb8];
    classOBJ_MODEL *mpDamage_chr;   // +0x478
    unsigned char _pad_47c[0x51c - 0x47c];
    classWEAPON *mpWep[2];          // +0x51c
    void weapon_blow_set(int wep_no, int dmg_dir);
};

void classCHARACTER::weapon_blow_set(int wep_no, int dmg_dir)
{
    classWEAPON *pWep;
    classOBJ_MODEL *pChr;
    int rep;

    pWep = mpWep[wep_no];
    if (pWep) {
        pChr = mpDamage_chr;
        if (pChr) {
            pWep->mDir_y = Dir_get(pChr->mPos[0], pChr->mPos[2], mPos[0], mPos[2]);
        } else {
            pWep->mDir_y = mDir_y + ((int)(RAND_STEP() & 0x3ff) - 511) + ((dmg_dir & 1) ^ 1) * 2048;
        }
        if (mpWep[wep_no]->mWep_attr & 3)
            rep = mpWep[wep_no]->throw_param_set(-1, 0);
        else
            rep = mpWep[wep_no]->throw_param_set(2, 0);
        if (rep)
            mFlag |= 0x100;
    }
}

#endif
