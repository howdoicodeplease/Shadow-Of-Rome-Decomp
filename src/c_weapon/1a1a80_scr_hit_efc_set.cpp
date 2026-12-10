// Recovered from c_weapon.cpp: scr_hit_efc_set at 0x1a1a80, 736 bytes.
// scr_hit_efc_set

#ifndef RECOVERED_SCR_HIT_EFC_SET_CPP
#define RECOVERED_SCR_HIT_EFC_SET_CPP

// Recovered from weapon.cpp: classWEAPON::scr_hit_efc_set at 0x1a1a80, 736
// bytes. A weapon hitting the scenery. Unless the effects are turned off,
// a small or medium weapon kicks up dust from the ground's sound attribute
// (at its own position for one weapon), and a large weapon sets the hit
// effect at its tip, or for the maul the maul's own effect and a rumble.
// Then it plays the hit sound for the weapon (with extra layers for two
// weapons and a clang for two more), or the landing sound while it is
// jumping.

#include "include/vu0.h"

class classEFFECT;
class classSND_ATR;
class classVIB_WORK;

class classCOM {
public:
    unsigned char _pad_0[0x6c2];
    unsigned char m6c2;            // +0x6c2
};

class classWEAPON {
public:
    unsigned char _pad_0;
    unsigned char mGroup;          // +0x01
    unsigned char mId;             // +0x02
    unsigned char _pad_3[0x90 - 3];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xba - 0xa0];
    unsigned short mJnt_num;       // +0xba
    unsigned char _pad_bc[0xe0 - 0xbc];
    float (*mpMtx)[4][4];          // +0xe0
    unsigned char _pad_e4[0x4e1 - 0xe4];
    signed char mJump_flag;        // +0x4e1
    unsigned char _pad_4e2[0x4e8 - 0x4e2];
    unsigned long mAttr;           // +0x4e8
    void scr_hit_efc_set(signed char disp_mode);
};

extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));
extern classVIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));
extern classCOM * DAT_004e6e60;

extern "C" int get_sndatr_id(classSND_ATR *, void *, float *, float);
extern "C" unsigned int Set_foot_efc(float *, unsigned int, unsigned int);
extern "C" unsigned int Set_maul_efc(float *);
extern "C" signed char set_common_vib(classVIB_WORK *, unsigned char, int, int);
extern "C" classEFFECT * Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void se_call_setid_com(unsigned int, void *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);

void classWEAPON::scr_hit_efc_set(signed char disp_mode)
{
    sceVu0FVECTOR pos;
    unsigned char sndatr[4] __attribute__((aligned(16)));

    if (disp_mode >= -1) {
        switch (mAttr & 0xc00) {
        case 0:
        case 0x400:
            if (!(mAttr & 1) || mJnt_num < 3) {
                sceVu0CopyVector(pos, mPos);
            } else {
                sceVu0CopyVector(pos, mpMtx[3][3]);
            }
            get_sndatr_id(&DAT_004b1f54, sndatr, pos, 5.0f);
            switch (mId) {
            case 25:
                Set_foot_efc(mPos, sndatr[0], 0);
                break;
            default:
                Set_foot_efc(pos, sndatr[0], 1);
                break;
            }
            break;
        case 0x800:
            if ((mAttr & 0x40000000) || mJnt_num < 3) {
                sceVu0CopyVector(pos, mPos);
                pos[1] -= 15.0f;
            } else {
                sceVu0CopyVector(pos, mpMtx[3][3]);
            }
            switch (mId) {
            case 35:
                Set_maul_efc(pos);
                set_common_vib(&DAT_004b1ba4, DAT_004e6e60->m6c2, 5, 7);
                break;
            default:
                Set_all_tbl_efc_pos(8, 0x8000, pos);
                break;
            }
            break;
        }
    }
    if ((mJump_flag != 0) == 0) {
        se_call_setid_com(0x13000600, this, mGroup, mId, mPos, 0, 0, 0);
        if (mId == 14) {
            se_call_setid_com(0x13000600, this, mGroup, 15, mPos, 0, 0, 0);
        }
        if (mId == 40) {
            se_call_setid_com(0x13000600, this, mGroup, 24, mPos, 0, 0, 0);
        }
        if (mId == 9 || mId == 35) {
            se_call(0x82f0600, this, mPos, 0, 0, 0);
        }
    } else {
        se_call_setid_com(0x11000600, this, mGroup, mId, mPos, 0, 0, 0);
    }
}

#endif
