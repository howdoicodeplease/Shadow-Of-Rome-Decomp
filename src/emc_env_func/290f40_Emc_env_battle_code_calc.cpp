// Recovered from emc_env_func.cpp: Emc_env_battle_code_calc at 0x290f40, 1064 bytes.
// group 3; thunk callees use the DWARF classCHARACTER* signatures

#ifndef RECOVERED_EMC_ENV_BATTLE_CODE_CALC_CPP
#define RECOVERED_EMC_ENV_BATTLE_CODE_CALC_CPP

class classWORK_CORE {
public:
    unsigned char m0;
    unsigned char m1;
    char pad2[0x90 - 2];
    float m90[4];
};

class classCHARACTER {
public:
    float weapon_base_distance_get(int parts);
};

class classEMNPC_UNIT {
public:
    float weapon_base_distance_get(int parts);
};

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char m63c;
    char pad1[0x640 - 0x63d];
    classWORK_CORE *mpObj;
    char pad644[0x69c - 0x644];
    classWORK_CORE *mpTarget;

    int target_condition_check(classCHARACTER *pTarget);
    int target_location_check(classCHARACTER *pTarget, float dist);
};

int Pos_screen_in_check(float *pPos);

static inline float Emc_env_target_wep_distance_get(classWORK_CORE *pTarget, int parts)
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

int Emc_env_battle_code_calc(classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1: {
        unsigned int code = 0;
        classWORK_CORE *pTarget = pCtrl->mpTarget;
        classWORK_CORE *pObj = pCtrl->mpObj;
        float my_dist;
        float tgt_dist;
        int cond;

        if (pTarget != 0) {
            my_dist = Emc_env_target_wep_distance_get(pObj, 0);
            tgt_dist = Emc_env_target_wep_distance_get(pTarget, 0);
            if (my_dist == tgt_dist)
                code = 0x1000;
            if (my_dist < tgt_dist)
                code = 0x2000;
            switch (pCtrl->m63c) {
            case 0:
                my_dist = Emc_env_target_wep_distance_get(pCtrl->mpObj, 0);
                break;
            case 1:
                my_dist = Emc_env_target_wep_distance_get(pCtrl->mpObj, 0);
                break;
            default:
                my_dist = 0.0f;
                break;
            }
            if (pCtrl->target_location_check((classCHARACTER *)pTarget, my_dist + 10.0f) & 1)
                code |= 0x100;
            if (Pos_screen_in_check(pObj->m90) == 0)
                code |= 0x10;
            cond = pCtrl->target_condition_check((classCHARACTER *)pTarget);
            if (cond == 7 || cond == 8)
                cond = 0;
            code |= cond & 0xf;
        }
        return code;
    }
    }
    return 0;
}

#endif
