// Recovered from c_world_map.cpp: local_map_entry at 0x28b8d0, 540 bytes.

#ifndef RECOVERED_LOCAL_MAP_ENTRY_CPP
#define RECOVERED_LOCAL_MAP_ENTRY_CPP

typedef unsigned int size_t;
extern "C" void *memset(void *dst, int c, size_t n);
extern "C" void *memcpy(void *dst, const void *src, size_t n);

class classHEAP {
public:
    void *malloc(unsigned int size, int align);
};
extern classHEAP DAT_004bd6f0;

struct WMAP_LOCAL_MAP_INFO {
    int id;
    int pad4;
    float pos[4];
    int prm[4];
    float rot[3];
    void *pLayer;
    char pad38[0x60 - 0x38];
};

struct WMAP_LOCAL_MAP_ENTRY_INFO {
    WMAP_LOCAL_MAP_INFO *pInfo;
    WMAP_LOCAL_MAP_ENTRY_INFO *pNext;
};

struct WMAP_FILE {
    char pad0[8];
    int id;
    int padc;
    float pos[4];
    int prm[4];
    float rot[3];
    char pad3c[0x44 - 0x3c];
    int layer_ofs;
};

class classWORLD_MAP {
public:
    char pad0[0x10];
    WMAP_LOCAL_MAP_ENTRY_INFO *mpTop;
    WMAP_LOCAL_MAP_ENTRY_INFO *mpEnd;
    WMAP_LOCAL_MAP_ENTRY_INFO *local_map_entry(signed char *pFile_adr);
    int layer_entry(signed char *pFile_adr, WMAP_LOCAL_MAP_INFO *pInfo);
    int route_info_entry(signed char *pFile_adr, WMAP_LOCAL_MAP_INFO *pInfo);
    int map_link_info_entry(signed char *pFile_adr, WMAP_LOCAL_MAP_INFO *pInfo);
    int appear_point_info_entry(signed char *pFile_adr, WMAP_LOCAL_MAP_INFO *pInfo);
};

static inline int data_alloc_copy(void **ppDst, void *pSrc, int size)
{
    *ppDst = DAT_004bd6f0.malloc(size, 16);
    if (*ppDst == 0) return 0;
    memcpy(*ppDst, pSrc, size);
    return 1;
}

WMAP_LOCAL_MAP_ENTRY_INFO *classWORLD_MAP::local_map_entry(signed char *pFile_adr)
{
    WMAP_FILE *pFile = (WMAP_FILE *)pFile_adr;
    WMAP_LOCAL_MAP_ENTRY_INFO *pEntry;
    WMAP_LOCAL_MAP_INFO *pInfo;

    pEntry = (WMAP_LOCAL_MAP_ENTRY_INFO *)DAT_004bd6f0.malloc(8, 16);
    if (pEntry == 0) return 0;
    memset(pEntry, 0, 8);
    if (mpTop == 0) {
        mpTop = pEntry;
    } else {
        mpEnd->pNext = pEntry;
    }
    mpEnd = pEntry;

    pInfo = (WMAP_LOCAL_MAP_INFO *)DAT_004bd6f0.malloc(96, 16);
    if (pInfo == 0) return 0;
    memset(pInfo, 0, 96);
    pEntry->pInfo = pInfo;
    pInfo->id = pFile->id;
    pInfo->pos[0] = pFile->pos[0];
    pInfo->pos[1] = pFile->pos[1];
    pInfo->pos[2] = pFile->pos[2];
    pInfo->pos[3] = pFile->pos[3];
    pInfo->prm[0] = pFile->prm[0];
    pInfo->prm[1] = pFile->prm[1];
    pInfo->prm[2] = pFile->prm[2];
    pInfo->prm[3] = pFile->prm[3];
    pInfo->rot[0] = pFile->rot[0];
    pInfo->rot[1] = pFile->rot[1];
    pInfo->rot[2] = pFile->rot[2];
    if (!layer_entry(pFile_adr, pInfo)) return 0;
    if (!data_alloc_copy(&pInfo->pLayer, (char *)pFile + pFile->layer_ofs, pInfo->prm[1])) return 0;
    if (!route_info_entry(pFile_adr, pInfo)) return 0;
    if (!map_link_info_entry(pFile_adr, pInfo)) return 0;
    if (!appear_point_info_entry(pFile_adr, pInfo)) return 0;
    return pEntry;
}

#endif
