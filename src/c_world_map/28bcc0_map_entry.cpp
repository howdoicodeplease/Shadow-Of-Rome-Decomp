// Recovered from c_world_map.cpp: map_entry at 0x28bcc0, 228 bytes.

// Recovered from c_world_map.cpp: classWORLD_MAP::map_entry at 0x28bcc0, 228 bytes.
// Loads a world map file: checks the 0x300 version, allocates the map list
// from the heap and copies each entry (id, parameter and position).

#ifndef RECOVERED_MAP_ENTRY_CPP
#define RECOVERED_MAP_ENTRY_CPP

#include "include/vu0.h"

class classHEAP {
public:
    unsigned int *malloc(unsigned int, int);
};

struct WMAP_FILE_HEAD {
    int mVersion;
    int mMap_list_num;
    int pad[2];
};

struct WMAP_FILE_MAP_LIST {
    int mId;
    int mParam;
    int pad[2];
    sceVu0FVECTOR mPos;
};

struct WMAP_MAP_LIST {
    int mId;
    int mParam;
    int pad[2];
    sceVu0FVECTOR mPos;
};

class classWORLD_MAP {
public:
    unsigned char _pad_0[8];
    int mMap_list_num;          // +0x8
    WMAP_MAP_LIST *mpMap_list;  // +0xc

    int map_entry(signed char *pFile_adr);
};

extern classHEAP DAT_004bd6f0;

int classWORLD_MAP::map_entry(signed char *pFile_adr)
{
    WMAP_FILE_HEAD *pFile_head;
    WMAP_FILE_MAP_LIST *pFile_map_list;
    WMAP_MAP_LIST *pMap_list;
    int i;

    pFile_head = (WMAP_FILE_HEAD *)pFile_adr;
    if (pFile_head->mVersion != 0x300) {
        return 0;
    }
    mMap_list_num = pFile_head->mMap_list_num;
    if (mMap_list_num == 0) {
        return 1;
    }
    mpMap_list = (WMAP_MAP_LIST *)DAT_004bd6f0.malloc(mMap_list_num * sizeof(WMAP_MAP_LIST), 16);
    if (mpMap_list == 0) {
        return 0;
    }
    pFile_map_list = (WMAP_FILE_MAP_LIST *)(pFile_head + 1);
    pMap_list = mpMap_list;
    for (i = 0; i < mMap_list_num; i++, pFile_map_list++, pMap_list++) {
        pMap_list->mId = pFile_map_list->mId;
        pMap_list->mParam = pFile_map_list->mParam;
        sceVu0CopyVector(pMap_list->mPos, pFile_map_list->mPos);
    }
    return 1;
}

#endif
