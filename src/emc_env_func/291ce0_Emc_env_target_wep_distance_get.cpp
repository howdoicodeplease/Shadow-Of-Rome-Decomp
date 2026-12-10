#ifndef RECOVERED_EMC_ENV_TARGET_WEP_DISTANCE_GET_CPP
#define RECOVERED_EMC_ENV_TARGET_WEP_DISTANCE_GET_CPP

// Recovered from emc_env_func.cpp: Emc_env_target_wep_distance_get at
// 0x291ce0, 196 bytes.  A null target returns 0.0f.  The +1 type byte
// dispatches 0/1/2 to classCHARACTER::weapon_base_distance_get and 0x40/0x41/
// 0x42 to classEMNPC_UNIT::weapon_base_distance_get, but only when bit 2 of the
// +0 target byte is set; every other case returns 0.0f.

class classWORK_CORE {
public:
    unsigned char m0;
    unsigned char m1;
};

class classCHARACTER {
public:
    float weapon_base_distance_get(int parts);
};

class classEMNPC_UNIT {
public:
    float weapon_base_distance_get(int parts);
};

float Emc_env_target_wep_distance_get(classWORK_CORE *pTarget, int parts)
{
    if (pTarget == 0)
        return 0.0f;
    switch (pTarget->m1) {
    case 0:
    case 1:
    case 2:
        if (pTarget != 0 && (pTarget->m0 & 4))
            return ((classCHARACTER *)pTarget)->weapon_base_distance_get(parts);
        break;
    case 0x40:
    case 0x41:
    case 0x42:
        if (pTarget != 0 && (pTarget->m0 & 4))
            return ((classEMNPC_UNIT *)pTarget)->weapon_base_distance_get(
                parts);
        break;
    }
    return 0.0f;
}

#endif
