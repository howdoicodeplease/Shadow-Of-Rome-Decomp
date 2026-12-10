// Recovered from c_em_controller.cpp: coded_func00 at 0x232c00, 504 bytes.
// weapon search controller code; no helpers

// coded_func00  0x232c00  (504 bytes)
// Controller code 00: an unarmed (or poorly armed) enemy looks for a useful
// weapon nearby, searching wider the fewer enemies are left. On a find it
// targets the weapon and returns 1 or 2 (the kind of weapon), else 0.

#ifndef RECOVERED_CODED_FUNC00_CPP
#define RECOVERED_CODED_FUNC00_CPP

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;            // +0x4e8
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x51c];
    classWEAPON *mpWep;             // +0x51c
    unsigned char _pad_520[0x7c0 - 0x520];
    short m7c0;                     // +0x7c0

    classWEAPON *em_useful_weapon_around_search(float rad, unsigned long type, int mode, unsigned long attr);
};

class classENEMY_MAN {
public:
    int live_num_get(int group);
};

extern classENEMY_MAN DAT_004e7ce0;

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x63c];
    signed char mCtrl_env_type;     // +0x63c
    unsigned char _pad_63d[3];
    classEMNPC_CORE *mpCtrl_env_class; // +0x640
    unsigned char _pad_644[0x6a4 - 0x644];
    classWEAPON *mpWeapon_target;   // +0x6a4
    unsigned char _pad_6a8[0x708 - 0x6a8];
    unsigned short mTarget_lock_flag; // +0x708
};

int coded_func00(classEM_CONTROLLER *pCtrl, int, int, int, int)
{
    classEMNPC_CORE *pEm;
    classWEAPON *pWep;
    int live_num;
    float rad;

    if (pCtrl->mCtrl_env_type != 1)
        return 0;
    pEm = pCtrl->mpCtrl_env_class;
    if (pEm->m7c0 > 0)
        return 0;
    live_num = DAT_004e7ce0.live_num_get(-1);
    if (live_num >= 6) {
        rad = 1000.0f;
    } else if (live_num >= 3 && live_num < 6) {
        rad = 2000.0f;
    } else {
        rad = 0.0f;
    }
    if (!pEm->mpWep) {
        if ((pWep = pEm->em_useful_weapon_around_search(rad, 3, 2, 0x40000000)) != 0) {
            pCtrl->mpWeapon_target = pWep;
            pCtrl->mTarget_lock_flag |= 2;
            return 1;
        }
        if ((pWep = pEm->em_useful_weapon_around_search(rad, 0, 1, 0x40000000)) != 0) {
            pCtrl->mpWeapon_target = pWep;
            pCtrl->mTarget_lock_flag |= 2;
            return 2;
        }
        if ((pWep = pEm->em_useful_weapon_around_search(rad, 1, 0, 0)) != 0) {
            pCtrl->mpWeapon_target = pWep;
            pCtrl->mTarget_lock_flag |= 2;
            return 1;
        }
        return 0;
    }
    if (!(pEm->mpWep->mAttr & 0x40000000)) {
        if ((pWep = pEm->em_useful_weapon_around_search(rad, 3, 2, 0x40000000)) != 0) {
            pCtrl->mpWeapon_target = pWep;
            pCtrl->mTarget_lock_flag |= 2;
            return 1;
        }
        if ((pWep = pEm->em_useful_weapon_around_search(rad, 0, 1, 0x40000000)) != 0) {
            pCtrl->mpWeapon_target = pWep;
            pCtrl->mTarget_lock_flag |= 2;
            return 2;
        }
    }
    return 0;
}

#endif
