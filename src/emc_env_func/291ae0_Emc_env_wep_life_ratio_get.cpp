#ifndef RECOVERED_EMC_ENV_WEP_LIFE_RATIO_GET_CPP
#define RECOVERED_EMC_ENV_WEP_LIFE_RATIO_GET_CPP

// Recovered from emc_env_func.cpp: Emc_env_wep_life_ratio_get at 0x291ae0,
// 268 bytes.  A null target returns 0.  For character types 0/1/2 it reads the
// +0x51c pointer array (parts index) and returns cur(+0x382)*100/max(+0x380);
// for 0x40/0x41/0x42 it returns 100 when EMNPC_UNIT::equip_weapon_id_get(parts)
// is not -1; the +0 byte bit 2 gates both and every other case returns 0.

class classWORK_CORE {
public:
    unsigned char m0;
    unsigned char m1;
};

class CHAR_SUB {
public:
    char pad0[0x380];
    short m380;
    short m382;
};

class classEMNPC_UNIT {
public:
    int equip_weapon_id_get(int parent_no);
};

int Emc_env_wep_life_ratio_get(classWORK_CORE *pTarget, int parts)
{
    if (pTarget == 0)
        return 0;
    switch (pTarget->m1) {
    case 0:
    case 1:
    case 2:
        if (pTarget != 0 && (pTarget->m0 & 4)) {
            CHAR_SUB *p = *(CHAR_SUB **)((char *)(parts * 4) +
                                        (unsigned int)pTarget + 0x51c);
            if (p != 0)
                return (int)p->m382 * 100 / (int)p->m380;
        }
        break;
    case 0x40:
    case 0x41:
    case 0x42:
        if (pTarget != 0 && (pTarget->m0 & 4)) {
            if (((classEMNPC_UNIT *)pTarget)->equip_weapon_id_get(parts) !=
                -1)
                return 100;
        }
        break;
    }
    return 0;
}

#endif
