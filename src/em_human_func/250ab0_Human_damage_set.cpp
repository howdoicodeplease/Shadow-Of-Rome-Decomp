// Recovered from em_human_func.cpp: Human_damage_set at 0x250ab0, 884 bytes.
// tooling clean C

#ifndef RECOVERED_HUMAN_DAMAGE_SET_CPP
#define RECOVERED_HUMAN_DAMAGE_SET_CPP

// Human_damage_set at 0x250ab0 (884 bytes): damage reaction of a human enemy
// for a damage id. It suspends the controller's threads, then starts the
// damage motion for the side the hit came from; the knock-down ids let the
// controller decide (through its system thread) whether the enemy keeps its
// guard.

class classEM_CTRLCODE {
public:
    void thread_unmask(int no);
    void thread_all_suspend();
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x698];
    unsigned char m698;             // +0x698
    void sensor_suspend();
    int sys_call_thread_exec(int no);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long m4e8;             // +0x4e8
};

class classCHARACTER {
public:
    void com_damage_init(int id, int type, int timer, int muteki_flag, signed char kind);
};

class classEMNPC_EX : public classCHARACTER {
public:
    unsigned char _pad_0[0xe0];
    float (*mpWmat)[4];             // +0xe0
    unsigned char _pad_e4[0x468 - 0xe4];
    unsigned short mDamage_dir;     // +0x468
    unsigned char _pad_46a[0x46e - 0x46a];
    unsigned char m46e;             // +0x46e
    unsigned char _pad_46f[0x51c - 0x46f];
    classWEAPON *mpWeapon;          // +0x51c
    unsigned char _pad_520[0x665 - 0x520];
    signed char m665;               // +0x665
    unsigned char _pad_666[0x66c - 0x666];
    unsigned char m66c;             // +0x66c
    unsigned char _pad_66d[0x71e - 0x66d];
    signed char m71e;               // +0x71e
    unsigned char _pad_71f[0x738 - 0x71f];
    int m738;                       // +0x738
    unsigned char _pad_73c[0x780 - 0x73c];
    signed char m780;               // +0x780
    unsigned char _pad_781[0xa00 - 0x781];
    classEM_CONTROLLER *mpController; // +0xa00
};

int Dir_base_get(float (*)[4], int);
int Dir_base_get2(float (*)[4], int, int);

static inline void guard_keep_check(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController;

    if (pCtrl) {
        pEm->m66c = 0;
        if (pCtrl->sys_call_thread_exec(1) == 1)
            pEm->m66c = 1;
        if (pEm->mpWeapon && !(pEm->mpWeapon->m4e8 & 0x8000000))
            pEm->m66c = 0;
    }
}

int Human_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController;

    if (pCtrl) {
        pCtrl->thread_unmask(0);
        pCtrl->m698 = 1;
        pCtrl->thread_all_suspend();
        pCtrl->sensor_suspend();
    }
    switch (dmg_id) {
    case 0:
        pEm->com_damage_init(0, Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 1:
        pEm->com_damage_init(1, Dir_base_get2(pEm->mpWmat, pEm->mDamage_dir, pEm->m46e) ^ 1, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 2:
        pEm->m71e = 3;
        guard_keep_check(pEm);
        pEm->com_damage_init(2, Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1, 60, -1, 0);
        pEm->m738 = 0;
        break;
    case 3:
        pEm->m71e = 3;
        guard_keep_check(pEm);
        break;
    case 4:
        pEm->m71e = 3;
        guard_keep_check(pEm);
        break;
    case 5:
        pEm->m71e = 3;
        pEm->com_damage_init(6, pEm->m665, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 15:
        pEm->m71e = 3;
        guard_keep_check(pEm);
        break;
    case 16:
        break;
    case 8:
        pEm->com_damage_init(16, pEm->m780, 0, 0, 0);
        pEm->m738 = 0;
        break;
    case 9:
        pEm->com_damage_init(17, (Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1) | 0x80, 0, 10, 0);
        pEm->m738 = 0;
        break;
    case 6:
        pEm->m738 = 0x1000002;
        break;
    case 7:
        pEm->m738 = 2;
        break;
    case 128:
        break;
    }
    return 1;
}

#endif
