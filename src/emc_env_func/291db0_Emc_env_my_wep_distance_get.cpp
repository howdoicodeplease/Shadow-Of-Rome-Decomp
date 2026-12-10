// Recovered from emc_env_func.cpp: Emc_env_my_wep_distance_get at 0x291db0, 444 bytes.
// inlines the real Emc_env_target_wep_distance_get (0x291ce0) twice, as retail does

// Emc_env_my_wep_distance_get  0x291db0  (444 bytes)
// Reach of the controlled body's weapon: the controller's own character (or
// unit) is passed to Emc_env_target_wep_distance_get, which retail inlines
// here once per controller type.

#ifndef RECOVERED_EMC_ENV_MY_WEP_DISTANCE_GET_CPP
#define RECOVERED_EMC_ENV_MY_WEP_DISTANCE_GET_CPP

class classWORK_CORE {
public:
    unsigned char m0;
    unsigned char m1;
};

class classCHARACTER {
public:
    float weapon_base_distance_get(int parts);
};

class classEMNPC_CORE;

class classEMNPC_UNIT {
public:
    float weapon_base_distance_get(int parts);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x63c];
    signed char mCtrl_type;         // +0x63c
    unsigned char _pad_63d[3];
    void *mpBody;                   // +0x640
};

// Same body as Emc_env_target_wep_distance_get (0x291ce0); inlined twice here.
inline float Emc_env_target_wep_distance_get(classWORK_CORE *pTarget, int parts)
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
            return ((classEMNPC_UNIT *)pTarget)->weapon_base_distance_get(parts);
        break;
    }
    return 0.0f;
}

float Emc_env_my_wep_distance_get(classEM_CONTROLLER *pCtrl, int parts)
{
    classEMNPC_UNIT *pUnit;
    classEMNPC_CORE *pEm;

    switch (pCtrl->mCtrl_type) {
    case 0:
        pEm = (classEMNPC_CORE *)pCtrl->mpBody;
        return Emc_env_target_wep_distance_get((classWORK_CORE *)pEm, parts);
    case 1:
        pUnit = (classEMNPC_UNIT *)pCtrl->mpBody;
        return Emc_env_target_wep_distance_get((classWORK_CORE *)pUnit, parts);
    }
    return 0.0f;
}

#endif
