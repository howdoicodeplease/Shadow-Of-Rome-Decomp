// Recovered from c_character.cpp: weapon_throw_dir_set at 0x1b6040, 372 bytes.
// classCHARACTER::weapon_throw_dir_set(OBJ_MODEL*,WEAPON*,int)

#ifndef RECOVERED_WEAPON_THROW_DIR_SET_CPP
#define RECOVERED_WEAPON_THROW_DIR_SET_CPP

// classCHARACTER::weapon_throw_dir_set  0x1b6040  (372 bytes)
// The classOBJ_MODEL overload of 0x1b5ec0: sets the throw speed toward
// pObj; the throw direction is set at once (dir_alt 0) or turned toward
// the target in 32-unit steps, returning -1 while still turning and 0
// once it faces the target.

extern "C" float atan2f(float y, float x);
int Dir_diff_get(int dir0, int dir1);

#define ABS(x) ((x) < 0 ? -(x) : (x))

class classWEAPON;
class classOBJ_MODEL;

class classCHARACTER {
public:
    unsigned char _pad_0[0x504];
    float mThrow_spd_x;             // +0x504
    float mThrow_spd_z;             // +0x508
    short mThrow_dir;               // +0x50c
    int weapon_throw_spd_set(classOBJ_MODEL *pObj, classWEAPON *pWep, float *pSpd_x, float *pSpd_z);
    int weapon_throw_dir_set(classOBJ_MODEL *pObj, classWEAPON *pWep, int dir_alt);
};

// inline: the function has no DWARF locals and returns through the
// inline's end (b; b); written flat the early return is laid out first
static inline int weapon_throw_dir_turn(classCHARACTER *pChr, int dir_alt)
{
    int dir;
    int diff;

    if (dir_alt == 0) {
        pChr->mThrow_dir = (short)(2048.0f * atan2f(pChr->mThrow_spd_x, pChr->mThrow_spd_z) / 3.1415927f) & 0xfff;
        return 0;
    }
    dir = (short)(2048.0f * atan2f(pChr->mThrow_spd_x, pChr->mThrow_spd_z) / 3.1415927f) & 0xfff;
    if (ABS((diff = Dir_diff_get(pChr->mThrow_dir, dir))) < 32) {
        pChr->mThrow_dir = dir;
        return 0;
    }
    if (diff > 0)
        pChr->mThrow_dir = (pChr->mThrow_dir + 32) & 0xfff;
    else
        pChr->mThrow_dir = (pChr->mThrow_dir - 32) & 0xfff;
    return -1;
}

int classCHARACTER::weapon_throw_dir_set(classOBJ_MODEL *pObj, classWEAPON *pWep, int dir_alt)
{
    if (weapon_throw_spd_set(pObj, pWep, &mThrow_spd_x, &mThrow_spd_z) >= 0)
        return weapon_throw_dir_turn(this, dir_alt);
    return 0;
}

#endif
