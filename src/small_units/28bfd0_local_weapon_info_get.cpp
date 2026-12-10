// local_weapon_info_get  0x28bfd0  (156 B)  from emnpc_unit.cpp
// Scans the six-entry .sdata table DAT_004b0dd8; for each weapon slot that
// exists, calls weapon_equip(w+2, w+3, w+4, table_byte) and counts it.
// Returns the count.  The table must be declared as an array in .sdata for
// the gp-relative lb.  Verified byte-exact.

class classCHARACTER;

class classEMNPC_UNIT {
public:
    void weapon_equip(unsigned int, unsigned int, unsigned int, int);
    int local_weapon_info_get(classCHARACTER *);
};

extern signed char DAT_004b0dd8[] __attribute__((section(".sdata")));

int classEMNPC_UNIT::local_weapon_info_get(classCHARACTER *ch)
{
    *(short *)((char *)this + 0xcac) = 0;
    int count = 0;
    for (int i = 0; i < 6; i++) {
        signed char idx = DAT_004b0dd8[i];
        char *w = *(char **)((char *)ch + 0x51c + idx * 4);
        if (w != 0) {
            weapon_equip(*(unsigned char *)(w + 2), *(unsigned char *)(w + 3),
                         *(unsigned char *)(w + 4), idx);
            ++count;
        }
    }
    return count;
}
