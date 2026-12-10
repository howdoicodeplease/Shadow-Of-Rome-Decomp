// Recovered from em_human_func.cpp: Human_wep_attack_possible_check at 0x250e30, 216 bytes.
// from autodraft; switch on parts

// Recovered from em_human_func.cpp: Human_wep_attack_possible_check at
// 0x250e30, 216 bytes. A weapon attack is possible when the arm on the
// given side works and holds a weapon; otherwise the enemy drops back to
// the empty-handed motion, its controller thread is unmasked and the
// controller's retry flag is set.

#ifndef RECOVERED_HUMAN_WEP_ATTACK_POSSIBLE_CHECK_CPP
#define RECOVERED_HUMAN_WEP_ATTACK_POSSIBLE_CHECK_CPP

class classWEAPON;

class classCHARACTER {
public:
    void com_wep_motion_set(void);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    unsigned char _pad_0[0x51c];
    classWEAPON *mpWeapon[2];       // +0x51c
    int arm_enable_check(int parts);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

class classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x698];
    unsigned char m698;             // +0x698
    void thread_unmask(int no);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
};

void Human_motion_set(classEMNPC_EX *pEm, unsigned int a, unsigned int b, unsigned int c);

int Human_wep_attack_possible_check(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl, int parts)
{
    int ok;

    switch (parts) {
    case 0:
        ok = pEm->arm_enable_check(0);
        break;
    case 1:
        ok = pEm->arm_enable_check(1);
        break;
    default:
        ok = 1;
        break;
    }
    if (ok == 0 || pEm->mpWeapon[parts] == 0) {
        pEm->com_wep_motion_set();
        Human_motion_set(pEm, 10, 10, 0);
        pCtrl->thread_unmask(0);
        pCtrl->m698 = 1;
        return 0;
    }
    return 1;
}

#endif
