#ifndef RECOVERED_EMC_ENV_SIGHT_OM_SEARCH_CPP
#define RECOVERED_EMC_ENV_SIGHT_OM_SEARCH_CPP

// Recovered from emc_env_func.cpp: Emc_env_sight_om_search at 0x2903a0,
// 156 bytes.  State 1 of the controller (+0x63c) runs
// classEMNPC_CORE::em_om_sight_search on the model with radius +0x64c, angles
// +0x656/+0x654, the incoming search_opt/search_arg and neck_dir_calc(model,
// -1); state 0/default return 0.  The plain switch/return shape reproduces
// retail's single return funnel.

class classEMNPC_CORE;

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char m63c;
    char pad1[0x640 - 0x63d];
    classEMNPC_CORE *mpObj;
    char pad2[0x64c - 0x644];
    float m64c;
    char pad3[0x654 - 0x650];
    short m654;
    short m656;
};

class classEMNPC_CORE {
public:
    int neck_dir_calc(int neck_no);
    int em_om_sight_search(float sight_rad, short sight_ang,
                           short sight_ang_x, int search_opt,
                           unsigned long search_arg, int sight_dir);
};

int Emc_env_sight_om_search(classEM_CONTROLLER *pCtrl, int search_opt,
                            unsigned long search_arg)
{
    classEMNPC_CORE *pObj;
    int sight_dir;

    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1:
        pObj = pCtrl->mpObj;
        sight_dir = pObj->neck_dir_calc(-1);
        return pObj->em_om_sight_search(pCtrl->m64c, pCtrl->m656,
                                        pCtrl->m654, search_opt,
                                        search_arg, sight_dir);
    }
    return 0;
}

#endif
