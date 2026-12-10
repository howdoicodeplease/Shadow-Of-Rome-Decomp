// Recovered from c_emnpc_unit.cpp: weapon_base_distance_get at 0x28be20, 336 bytes.
// group3 clean C

#ifndef RECOVERED_WEAPON_BASE_DISTANCE_GET_CPP
#define RECOVERED_WEAPON_BASE_DISTANCE_GET_CPP

class classEMNPC_UNIT {
public:
    unsigned char m0;
    unsigned char mGroup;          // +0x1
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0xcac - 3];
    unsigned short mWeapon_equip_flag;       // +0xcac
    unsigned char mRight_equip_id;           // +0xcae
    unsigned char _pad_caf[2];
    unsigned char mLeft_equip_id;            // +0xcb1
    unsigned char _pad_cb2[2];
    unsigned char mRight_shoulder_equip_id;  // +0xcb4
    unsigned char _pad_cb5[2];
    unsigned char mLeft_shoulder_equip_id;   // +0xcb7
    unsigned char _pad_cb8[2];
    unsigned char mHead_equip_id;            // +0xcba
    unsigned char _pad_cbb[2];
    unsigned char mBody_equip_id;            // +0xcbd
    float weapon_base_distance_get(int parts);
};

extern float DAT_00454bc0[];
extern float DAT_00454c40[];
extern float DAT_00455040[];
extern float DAT_004547c0[];

float classEMNPC_UNIT::weapon_base_distance_get(int parts)
{
    int wep_id;

    if (!(mWeapon_equip_flag & (1 << parts))) {
        switch (mGroup) {
        case 0:
            return DAT_00454bc0[mId];
        case 2:
            return DAT_00454c40[mId];
        case 1:
            return DAT_00455040[mId];
        default:
            return 0.0f;
        }
    }
    switch (parts) {
    case 0:
        wep_id = mRight_equip_id;
        break;
    case 1:
        wep_id = mLeft_equip_id;
        break;
    case 6:
        wep_id = mRight_shoulder_equip_id;
        break;
    case 7:
        wep_id = mLeft_shoulder_equip_id;
        break;
    case 10:
        wep_id = mHead_equip_id;
        break;
    case 11:
        wep_id = mBody_equip_id;
        break;
    default:
        return 0.0f;
    }
    return DAT_004547c0[wep_id];
}

#endif
