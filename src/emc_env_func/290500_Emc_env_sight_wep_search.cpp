#ifndef RECOVERED_EMC_ENV_SIGHT_WEP_SEARCH_CPP
#define RECOVERED_EMC_ENV_SIGHT_WEP_SEARCH_CPP

// Recovered from emc_env_func.cpp: Emc_env_sight_wep_search at 0x290500,
// 220 bytes.  State 1 of the controller (+0x63c) rejects a positive +0x7c0
// short on the model, builds oc_flag = !(controller +0xbaf & 2), obtains
// sight_dir from neck_dir_calc(model, -1), and runs
// classEMNPC_CORE::em_useful_weapon_sight_search with radius +0x64c, angles
// +0x656/+0x654, the equip_type/search_opt/search_arg arguments, sight_dir
// and oc_flag.  State 0/default return 0.
//
// The result must be a case-local `int ret = 0;` that the call overwrites,
// returned through `return ret;`.  Then MWCC loads the +0x7c0 short into v1,
// puts `move v0,zero` in the guard's branch delay and funnels both exits
// through the shared return; returning 0 directly is three words off.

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
    char pad4[0xbaf - 0x658];
    unsigned char mbaf;
};

class classEMNPC_CORE {
public:
    char pad0[0x7c0];
    short m7c0;

    int neck_dir_calc(int neck_no);
    int em_useful_weapon_sight_search(float sight_rad, short sight_ang,
                                      short sight_ang_x,
                                      unsigned long equip_type,
                                      int search_opt,
                                      unsigned long search_arg,
                                      int sight_dir, int oc_flag);
};

int Emc_env_sight_wep_search(classEM_CONTROLLER *pCtrl,
                             unsigned long equip_type, int search_opt,
                             unsigned long search_arg)
{
    classEMNPC_CORE *pObj;
    int sight_dir;
    int oc_flag;

    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1:
        pObj = (classEMNPC_CORE *)pCtrl->mpObj;
        {
            int ret = 0;
            if (pObj->m7c0 <= 0) {
                oc_flag = !(pCtrl->mbaf & 2);
                sight_dir = pObj->neck_dir_calc(-1);
                ret = pObj->em_useful_weapon_sight_search(
                    pCtrl->m64c, pCtrl->m656, pCtrl->m654, equip_type,
                    search_opt, search_arg, sight_dir, oc_flag);
            }
            return ret;
        }
    }
    return 0;
}

#endif
