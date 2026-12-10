// equip_weapon_id_get  0x28c070  (160 bytes)  from c_emnpc_unit.cpp
// classEMNPC_UNIT::equip_weapon_id_get.  Returns -1 unless the 16-bit equip
// mask at +0xcac has bit `idx` set; otherwise maps indices 0, 1, 6, 7, 10, 11
// to the equip-id bytes at +0xcae, +0xcb1, +0xcb4, +0xcb7, +0xcba and +0xcbd.
//
// The bit test is `mask & (1 << idx)` (MWCC emits `sllv`).  The switch cases are
// listed in ascending order so MDK's reverse dispatch becomes retail's
// 11, 10, 7, 6, 1, 0 chain, and the trailing `return -1` covers the default.

class classEMNPC_UNIT {
public:
    int equip_weapon_id_get(int idx);
};

int classEMNPC_UNIT::equip_weapon_id_get(int idx)
{
    if ((*(unsigned short *)((char *)this + 0xcac) & (1 << idx)) == 0) {
        return -1;
    }
    switch (idx) {
    case 0:
        return *(unsigned char *)((char *)this + 0xcae);
    case 1:
        return *(unsigned char *)((char *)this + 0xcb1);
    case 6:
        return *(unsigned char *)((char *)this + 0xcb4);
    case 7:
        return *(unsigned char *)((char *)this + 0xcb7);
    case 10:
        return *(unsigned char *)((char *)this + 0xcba);
    case 11:
        return *(unsigned char *)((char *)this + 0xcbd);
    }
    return -1;
}
