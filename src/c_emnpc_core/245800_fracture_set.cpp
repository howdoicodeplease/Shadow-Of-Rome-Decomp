// Recovered from c_emnpc_core.cpp: fracture_set at 0x245800, 532 bytes.
// fracture_set: two switches, wep_no=1 set inside case 1

#ifndef RECOVERED_FRACTURE_SET_CPP
#define RECOVERED_FRACTURE_SET_CPP

// classEMNPC_CORE::fracture_set (0x245800): breaks off an armour part.
// It marks the part broken, frees its chain link, knocks the matching
// weapons out of the hands and counts the career entries for broken
// armour. Returns 0 when there is no chain or the option is off.

class classCHAIN {
public:
    void set_active(unsigned char, bool);
};

class classSAVEDATA {
public:
    void gain_career(int, int);
};

class classCONFIGDATA {
public:
    unsigned char _pad_0[3];
    unsigned char mFlag3;               // +0x03
};

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;                // +0x4e8
};

int Dir_base_get(float (*)[4], int);

class classCHARACTER {
public:
    unsigned char _pad_0[0xe0];
    float (*mpPl)[4];                   // +0xe0
    unsigned char _pad_e4[0x22c - 0xe4];
    classCHAIN *mpChain;                // +0x22c
    unsigned char _pad_230[0x468 - 0x230];
    unsigned short mDir_y;              // +0x468
    unsigned char _pad_46a[0x51c - 0x46a];
    classWEAPON *mpWeapon[2];           // +0x51c
    unsigned char _pad_524[0x760 - 0x524];
    unsigned int mFracture_flag;        // +0x760
    unsigned char _pad_764[0x768 - 0x764];
    unsigned char mChain_no[8];         // +0x768

    void weapon_blow_set(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    int fracture_set(int, int);
};

extern classSAVEDATA Savedata;
extern classCONFIGDATA Configdata;

int classEMNPC_CORE::fracture_set(int parts, int cc_flag)
{
    int wep_no;

    if (!mpChain || (Configdata.mFlag3 & 4)) {
        return 0;
    }
    mFracture_flag |= 1 << parts;
    mpChain->set_active(mChain_no[parts], 1);
    switch (parts) {
    case 0:
        wep_no = 0;
        if (mpWeapon[1] && (mpWeapon[1]->mAttr & 0x200000000000)) {
            weapon_blow_set(1, Dir_base_get(mpPl, mDir_y) ^ 1);
        }
        if (!cc_flag) {
            Savedata.gain_career(0x69, 1);
        }
        break;
    case 1:
        wep_no = 1;
        if (mpWeapon[0] && !mpWeapon[1] && (mpWeapon[0]->mAttr & 3) == 3) {
            wep_no = 0;
        }
        if (!cc_flag) {
            Savedata.gain_career(0x69, 1);
        }
        break;
    case 2:
        wep_no = 8;
        break;
    case 3:
        wep_no = 9;
        break;
    case 4:
        if (!cc_flag) {
            Savedata.gain_career(0x68, 1);
        }
        return 1;
    default:
        return 1;
    }
    weapon_blow_set(wep_no, Dir_base_get(mpPl, mDir_y) ^ 1);
    switch (parts) {
    case 0:
        wep_no = 2;
        break;
    case 1:
        wep_no = 3;
        break;
    default:
        return 1;
    }
    weapon_blow_set(wep_no, Dir_base_get(mpPl, mDir_y) ^ 1);
    return 1;
}

#endif
