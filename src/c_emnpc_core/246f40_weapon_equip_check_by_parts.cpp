// Recovered from c_emnpc_core.cpp: weapon_equip_check_by_parts at 0x246f40, 568 bytes.

#ifndef RECOVERED_WEAPON_EQUIP_CHECK_BY_PARTS_CPP
#define RECOVERED_WEAPON_EQUIP_CHECK_BY_PARTS_CPP

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long m4e8;
};

class classEMNPC_CORE {
public:
    char pad0[0x6e8];
    unsigned int m6e8;
    char pad1[0x760 - 0x6ec];
    unsigned int m760;
    int weapon_equip_check_by_parts(classWEAPON *pWep);
};

static inline int parts_exist(classEMNPC_CORE *pEm, unsigned int bit)
{
    if (!(pEm->m6e8 & bit) || (pEm->m760 & bit)) return 0;
    return 1;
}

int classEMNPC_CORE::weapon_equip_check_by_parts(classWEAPON *pWep)
{
    if (pWep == 0) return 0;
    if (pWep->m4e8 & 0x40) {
        if (!parts_exist(this, 1) || !parts_exist(this, 2)) return 0;
        return 1;
    }
    switch (pWep->m4e8 & 3) {
    case 1:
        if (!parts_exist(this, 1)) return 0;
        break;
    case 2:
        if (!parts_exist(this, 2)) return 0;
        if ((pWep->m4e8 & 0x200000000000ULL) && !parts_exist(this, 1)) return 0;
        break;
    case 3:
        if ((m6e8 & 3) != 3) return 0;
        if (!parts_exist(this, 1) || !parts_exist(this, 2)) return 0;
        break;
    default:
        return 0;
    }
    return 1;
}

#endif
