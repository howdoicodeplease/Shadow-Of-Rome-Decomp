// Recovered from c_em_controller.cpp: coded_func02 at 0x232760, 392 bytes.
// small thread clean C

#ifndef RECOVERED_CODED_FUNC02_CPP
#define RECOVERED_CODED_FUNC02_CPP

// coded_func02  0x232760  (392 bytes)  from c_em_controller.cpp
// Controller condition 02: when the controller is active and its enemy is
// free, looks for a useful weapon around the enemy (search radius by the
// number of living enemies) and targets it.  Returns 1 when one was found.

class classWEAPON;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x51c];
    void *mpWep_r;                  // +0x51c
    void *mpWep_l;                  // +0x520
    unsigned char _pad_524[0x7c0 - 0x524];
    short m7c0;                     // +0x7c0
    classWEAPON *em_useful_weapon_around_search(float rad, unsigned long kind, int mode, unsigned long attr);
};

class classENEMY_MAN {
public:
    int live_num_get(int group);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x63c];
    signed char m63c;               // +0x63c
    unsigned char _pad_63d[3];
    classEMNPC_CORE *mpEm;          // +0x640
    unsigned char _pad_644[0x6a4 - 0x644];
    classWEAPON *mpWeapon;          // +0x6a4
    unsigned char _pad_6a8[0x708 - 0x6a8];
    unsigned short mTarget_lock_flag; // +0x708
};

extern classENEMY_MAN DAT_004e7ce0;

int coded_func02(classEM_CONTROLLER *pCtrl, int, int, int, int)
{
    classEMNPC_CORE *pEm;
    classWEAPON *pWep;
    int live_num;
    float rad;

    if (pCtrl->m63c != 1)
        return 0;
    pEm = pCtrl->mpEm;
    if (pEm->m7c0 > 0)
        return 0;
    live_num = DAT_004e7ce0.live_num_get(-1);
    if (live_num >= 6)
        rad = 1000.0f;
    else if (live_num >= 3 && live_num < 6)
        rad = 2000.0f;
    else
        rad = 0.0f;
    if (pEm->mpWep_r == 0) {
        if (pEm->mpWep_l == 0) {
            if ((pWep = pEm->em_useful_weapon_around_search(rad, 2, 0, 0)) != 0) {
                pCtrl->mpWeapon = pWep;
                pCtrl->mTarget_lock_flag |= 2;
                return 1;
            }
            if ((pWep = pEm->em_useful_weapon_around_search(rad, 1, 1, 0)) != 0) {
                pCtrl->mpWeapon = pWep;
                pCtrl->mTarget_lock_flag |= 2;
                return 1;
            }
        }
        return 0;
    }
    if ((pWep = pEm->em_useful_weapon_around_search(rad, 2, 0, 0)) != 0) {
        pCtrl->mpWeapon = pWep;
        pCtrl->mTarget_lock_flag |= 2;
        return 1;
    }
    return 0;
}

#endif
