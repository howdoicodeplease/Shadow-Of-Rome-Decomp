#ifndef RECOVERED_C_EMNPC_CORE_DURABILITY_CALC_CPP
#define RECOVERED_C_EMNPC_CORE_DURABILITY_CALC_CPP

// Recovered from c_emnpc_core.cpp: Emnpc_damage_durability_calc at 0x24b230,
// 152 bytes.  Only groups 1 and 2 have durability; the weapon type is the
// low nibble of the top byte of the 64-bit mDamage_ex_attr.  The source must
// mask *before* shifting (0x0f00000000000000UL >> 56) - writing
// `(attr >> 56) & 0x0f` emits the shift first and changes the schedule.
// The group test is ordered 2 then 1, giving retail's `li 2; beq; li 1;
// beq` chain.  durability[] lives at +4 of EM_WEP_DURABILITY_TBL, so
// durability[wep_type - 1] is the retail `tbl + wep_type + 3` byte, and the
// final scale is the *100 magic (0x51eb851f, sra 5).

class EM_WEP_DURABILITY_TBL {
public:
    int id;
    unsigned char durability[16];
};

class classEMNPC_CORE {
public:
    unsigned char pad0[1];
    unsigned char mGroup;
    unsigned char pad1[0x460 - 0x2];
    unsigned long mDamage_ex_attr;
    unsigned char pad2[0x7e0 - 0x468];
    EM_WEP_DURABILITY_TBL *mpDurability_tbl;
};

class classCHARACTER : public classEMNPC_CORE {
};

int Emnpc_damage_durability_calc(classCHARACTER *pChr, int dmg)
{
    classEMNPC_CORE *pEm = (classEMNPC_CORE *)pChr;
    if (pEm->mGroup != 2 && pEm->mGroup != 1)
        return dmg;
    if (pEm->mpDurability_tbl == 0)
        return dmg;
    int wep_type = (int)((pEm->mDamage_ex_attr & 0x0f00000000000000UL) >> 56);
    if (wep_type != 0)
        dmg = dmg * pEm->mpDurability_tbl->durability[wep_type - 1] / 100;
    return dmg;
}

#endif
