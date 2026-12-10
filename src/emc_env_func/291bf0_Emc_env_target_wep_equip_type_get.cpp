#ifndef RECOVERED_EMC_ENV_TARGET_WEP_EQUIP_TYPE_GET_CPP
#define RECOVERED_EMC_ENV_TARGET_WEP_EQUIP_TYPE_GET_CPP

// Recovered from emc_env_func.cpp: Emc_env_target_wep_equip_type_get at
// 0x291bf0, 240 bytes.  A null target returns 0.  The +1 type byte dispatches
// 0/1/2 to the CHARACTER +0x51c pointer array (parts index) -> +0x4e8 qword,
// and 0x40/0x41/0x42 to EMNPC_UNIT::equip_weapon_id_get(parts) -> the 0x434570
// qword table (id -1 rejected); both only when bit 2 of target+0 is set.  The
// 64-bit result is masked with 3.  The character pointer must be built as
// `*(CHAR_SUB **)((char *)(parts * 4) + (unsigned int)pTarget + 0x51c)` so the
// add encodes index-first (retail addu v0,v0,a0).

class classWORK_CORE {
public:
    unsigned char m0;
    unsigned char m1;
};

class CHAR_SUB {
public:
    char pad0[0x4e8];
    unsigned long long m4e8;
};

class classCHARACTER {
public:
    char pad0[0x51c];
    CHAR_SUB *m51c[1];
};

class classEMNPC_UNIT {
public:
    int equip_weapon_id_get(int parent_no);
};

extern unsigned long long DAT_00434570[]
    __attribute__((section(".data")));

long Emc_env_target_wep_equip_type_get(classWORK_CORE *pTarget, int parts)
{
    long result = 0;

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
                result = p->m4e8;
        }
        break;
    case 0x40:
    case 0x41:
    case 0x42:
        if (pTarget != 0 && (pTarget->m0 & 4)) {
            int id = ((classEMNPC_UNIT *)pTarget)->equip_weapon_id_get(parts);
            if (id != -1)
                result = DAT_00434570[id];
        }
        break;
    }
    return result & 3;
}

#endif
