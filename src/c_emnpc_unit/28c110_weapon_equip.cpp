// Recovered from c_emnpc_unit.cpp: weapon_equip at 0x28c110, 208 bytes.
// group1 clean C

#ifndef RECOVERED_WEAPON_EQUIP_CPP
#define RECOVERED_WEAPON_EQUIP_CPP

// Recovered from c_emnpc_unit.cpp: classEMNPC_UNIT::weapon_equip at 0x28c110, 208 bytes.
// Records the weapon held at one of the six attach points (parent nodes
// 0, 1, 6, 7, 10, 11) and sets that node's bit in the equip mask.

struct UNIT_EQUIP {
    unsigned char mId;
    unsigned char mType;
    unsigned char mKind;
};

class classEMNPC_UNIT {
public:
    char pad0[0xcac];
    unsigned short mEquip_mask;     // +0xcac
    UNIT_EQUIP mEquip[6];           // +0xcae
    int weapon_equip(unsigned int wep_id, unsigned int wep_type, unsigned int wep_kind, int parent_no);
};

int classEMNPC_UNIT::weapon_equip(unsigned int wep_id, unsigned int wep_type, unsigned int wep_kind, int parent_no)
{
    switch (parent_no) {
    case 0:
        mEquip[0].mId = wep_id;
        mEquip[0].mType = wep_type;
        mEquip[0].mKind = wep_kind;
        break;
    case 1:
        mEquip[1].mId = wep_id;
        mEquip[1].mType = wep_type;
        mEquip[1].mKind = wep_kind;
        break;
    case 6:
        mEquip[2].mId = wep_id;
        mEquip[2].mType = wep_type;
        mEquip[2].mKind = wep_kind;
        break;
    case 7:
        mEquip[3].mId = wep_id;
        mEquip[3].mType = wep_type;
        mEquip[3].mKind = wep_kind;
        break;
    case 10:
        mEquip[4].mId = wep_id;
        mEquip[4].mType = wep_type;
        mEquip[4].mKind = wep_kind;
        break;
    case 11:
        mEquip[5].mId = wep_id;
        mEquip[5].mType = wep_type;
        mEquip[5].mKind = wep_kind;
        break;
    default:
        return 0;
    }
    mEquip_mask |= (unsigned short)(1 << parent_no);
    return 1;
}

#endif
