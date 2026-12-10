// Recovered from c_world_map.cpp: classWORLD_MAP::local_map_pos_calc
// at 0x28a390, 188 bytes.

#ifndef RECOVERED_local_map_pos_calc_CPP
#define RECOVERED_local_map_pos_calc_CPP

class WORLD_ENTRY {
public:
    char pad0[8];
    float m8;
    float mC;
    float m10;
    char pad1[0x28 - 0x14];
    float m28;
    float m2c;
    float m30;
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
    WORLD_ENTRY *local_map_pos_calc(float *out, int id, float *src);
};

extern "C" unsigned short DAT_004be2e8;
extern "C" void func_103220(float *, float *, float *);

WORLD_ENTRY *classWORLD_MAP::local_map_pos_calc(float *out, int id, float *src)
{
    if (id == -1)
        id = DAT_004be2e8;
    TABLE_ENTRY *entry = mC;
    WORLD_ENTRY *found;
    for (int i = 0; i < m8; i++, entry++) {
        if (entry->m0 == id) {
            found = entry->m8;
            goto found_label;
        }
    }
    found = 0;
found_label:
    if (found == 0)
        found = 0;
    else {
        float vec[4];
        vec[0] = found->m28 - found->m8;
        vec[1] = found->m2c - found->mC;
        vec[2] = found->m30 - found->m10;
        vec[3] = 0;
        func_103220(out, src, vec);
    }
    return found;
    return 0;
}

#endif
