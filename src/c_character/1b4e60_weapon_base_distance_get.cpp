// Recovered from c_character.cpp: weapon_base_distance_get at 0x1b4e60, 256 bytes.
// group3 clean C

#ifndef RECOVERED_WEAPON_BASE_DISTANCE_GET_CPP
#define RECOVERED_WEAPON_BASE_DISTANCE_GET_CPP

class classWEAPON {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char mKind;           // +0x2
};

struct RIDE_INFO {
    unsigned char _pad_0[0x10];
    float mHeight;                 // +0x10
};

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char mGroup;          // +0x1
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x280 - 3];
    signed char mRide_flag;        // +0x280
    unsigned char _pad_281[3];
    RIDE_INFO *pRide;              // +0x284
    unsigned char _pad_288[0x51c - 0x288];
    classWEAPON *mpWeapon[4];      // +0x51c
    float weapon_base_distance_get(int parts);
};

extern float DAT_00454bc0[];
extern float DAT_00454c40[];
extern float DAT_00455040[];
extern float DAT_004547c0[];

float classCHARACTER::weapon_base_distance_get(int parts)
{
    classWEAPON *pWep;
    float dis;

    pWep = mpWeapon[parts];
    if (!pWep) {
        switch (mGroup) {
        case 0:
            dis = DAT_00454bc0[mId];
            break;
        case 2:
            dis = DAT_00454c40[mId];
            break;
        case 1:
            dis = DAT_00455040[mId];
            break;
        default:
            return 0.0f;
        }
    } else {
        dis = DAT_004547c0[pWep->mKind];
    }
    if (mRide_flag && pRide)
        dis += 10.0f + pRide->mHeight;
    return dis;
}

#endif
