// Recovered from c_world_map.cpp: map_link_info_entry at 0x28a890, 300 bytes.
// group3 clean C

#ifndef RECOVERED_MAP_LINK_INFO_ENTRY_CPP
#define RECOVERED_MAP_LINK_INFO_ENTRY_CPP

class classHEAP;

struct LMAP_FILE_MAP_LINK_INFO_HEAD {
    int mNum;                      // +0x0
    int m4[3];
};

struct LMAP_FILE_MAP_LINK_INFO {
    unsigned char mMap_no;         // +0x0
    unsigned char mLayer;          // +0x1
    unsigned char _pad_2[4];
    short mPoint;                  // +0x6
    int m8;                        // +0x8
    int mc;                        // +0xc
    float mPos0[3];                // +0x10
    unsigned char _pad_1c[4];
    float mPos1[3];                // +0x20
    unsigned char _pad_2c[4];
};

struct LMAP_LINK_INFO {
    unsigned char mMap_no;         // +0x0
    unsigned char mLayer;          // +0x1
    unsigned char _pad_2[4];
    short mPoint;                  // +0x6
    int m8;                        // +0x8
    int mc;                        // +0xc
    float mPos0[4];                // +0x10
    float mPos1[4];                // +0x20
    unsigned char _pad_30[0x70 - 0x30];
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[0x3c];
    int mLink_num;                 // +0x3c
    LMAP_LINK_INFO *pLink;         // +0x40
};

class classWORLD_MAP {
public:
    int map_link_info_entry(signed char *pLmap_adr, WMAP_LOCAL_MAP_INFO *pLocal_map_info);
};

extern char DAT_004bd6f0[];

extern "C" unsigned int *malloc(classHEAP *, unsigned int, int);

int classWORLD_MAP::map_link_info_entry(signed char *pLmap_adr, WMAP_LOCAL_MAP_INFO *pLocal_map_info)
{
    LMAP_FILE_MAP_LINK_INFO_HEAD *pFile_map_link_head;
    LMAP_FILE_MAP_LINK_INFO *pFile_map_link_info;
    LMAP_LINK_INFO *pMap_link_info;
    int i;

    if (*(int *)(pLmap_adr + 0x48) == 0)
        return 1;
    pFile_map_link_head = (LMAP_FILE_MAP_LINK_INFO_HEAD *)(pLmap_adr + *(int *)(pLmap_adr + 0x48));
    pLocal_map_info->mLink_num = pFile_map_link_head->mNum;
    if (pLocal_map_info->mLink_num == 0)
        return 1;
    pLocal_map_info->pLink = (LMAP_LINK_INFO *)malloc((classHEAP *)DAT_004bd6f0, pLocal_map_info->mLink_num * sizeof(LMAP_LINK_INFO), 16);
    if (pLocal_map_info->pLink == 0)
        return 0;
    pMap_link_info = pLocal_map_info->pLink;
    pFile_map_link_info = (LMAP_FILE_MAP_LINK_INFO *)(pFile_map_link_head + 1);
    for (i = 0; i < pLocal_map_info->mLink_num; i++) {
        pMap_link_info->mMap_no = pFile_map_link_info->mMap_no;
        pMap_link_info->mLayer = pFile_map_link_info->mLayer;
        pMap_link_info->mPoint = pFile_map_link_info->mPoint;
        pMap_link_info->m8 = pFile_map_link_info->m8;
        pMap_link_info->mc = pFile_map_link_info->mc;
        pMap_link_info->mPos0[0] = pFile_map_link_info->mPos0[0];
        pMap_link_info->mPos0[1] = pFile_map_link_info->mPos0[1];
        pMap_link_info->mPos0[2] = pFile_map_link_info->mPos0[2];
        pMap_link_info->mPos0[3] = 1.0f;
        pMap_link_info->mPos1[0] = pFile_map_link_info->mPos1[0];
        pMap_link_info->mPos1[1] = pFile_map_link_info->mPos1[1];
        pMap_link_info->mPos1[2] = pFile_map_link_info->mPos1[2];
        pMap_link_info->mPos1[3] = 1.0f;
        pFile_map_link_info++;
        pMap_link_info++;
    }
    return 1;
}

#endif
