// Recovered from c_character.cpp: guard_se_call at 0x1b3cd0, 236 bytes.
// small thread: guard_se_call

#ifndef RECOVERED_GUARD_SE_CALL_CPP
#define RECOVERED_GUARD_SE_CALL_CPP

// classCHARACTER::guard_se_call  0x1b3cd0  (236 bytes)  from c_character.cpp
// Plays the guard sound when the guarding weapon's material and this
// character's material form a pair the material table marks as audible.

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[0x90 - 0x2];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0x460 - 0xa0];
    unsigned long mMaterial; // +0x460
    unsigned long guard_material_get(int guard_flag);
    void guard_se_call(unsigned char wep_id, int guard_flag);
};

extern signed char DAT_00437840[][8];

void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void classCHARACTER::guard_se_call(unsigned char wep_id, int guard_flag)
{
    unsigned long flag0;
    unsigned long flag1;

    if (guard_flag >= 0) {
        flag0 = guard_material_get(guard_flag) >> 32;
        flag1 = (mMaterial & 0x700000000) >> 32;
        if (!flag0 || !flag1)
            return;
        if (!(DAT_00437840[flag0 - 1][flag1 - 1] & 2))
            return;
    }
    se_call_setid_com((mGroup == 0) ? 0x14000600L : 0x32000600L, (unsigned int)this, 4, wep_id, mPos, 0, 0, 0);
}

#endif
