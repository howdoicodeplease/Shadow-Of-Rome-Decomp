// Recovered from c_world_map.cpp: classWORLD_MAP::appear_point_info_calc
// at 0x2896c0, 216 bytes.

#ifndef RECOVERED_APPEAR_POINT_INFO_CALC_CPP
#define RECOVERED_APPEAR_POINT_INFO_CALC_CPP

class APPEAR_ENTRY {
public:
    unsigned char m0;
    char pad0[0x10 - 1];
};
class WORLD_ENTRY {
public:
    char pad0[0x44];
    int m44;
    APPEAR_ENTRY *m48;
};
class TABLE_ENTRY {
public:
    int m0;
    char pad0[4];
    WORLD_ENTRY *m8;
    char pad1[0x20 - 0xc];
};
class classWORLD_MAP {
public:
    char pad0[8];
    int m8;
    TABLE_ENTRY *mC;
    APPEAR_ENTRY *appear_point_info_calc(int id, int type);
};

extern "C" unsigned short DAT_004be2e8;

APPEAR_ENTRY *classWORLD_MAP::appear_point_info_calc(int id, int type)
{
    int i;
    if (id == -1)
        id = DAT_004be2e8;
    TABLE_ENTRY *entry = mC;
    WORLD_ENTRY *found;
    APPEAR_ENTRY *p;
    for (i = 0; i < m8; i++, entry++) {
        if (entry->m0 == id) {
            found = entry->m8;
            goto found_label;
        }
    }
    found = 0;
found_label:
    if (found == 0)
        return 0;
    if (found->m44 == 0 || found->m48 == 0)
        return 0;
    p = found->m48;
    i = 0;
    if (0 < found->m44) {
loop:
        if (p->m0 == type)
            return p;
        i++;
        p++;
        if (i < *(volatile int *)&found->m44)
            goto loop;
    }
    return 0;
}

#endif
