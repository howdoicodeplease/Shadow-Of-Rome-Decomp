// Recovered from c_world_map.cpp: appear_point_info_entry at 0x28a720, 368 bytes.
// group3 clean C

#ifndef RECOVERED_APPEAR_POINT_INFO_ENTRY_CPP
#define RECOVERED_APPEAR_POINT_INFO_ENTRY_CPP

class classHEAP;

struct LMAP_FILE_APPEAR_POINT_INFO_HEAD {
    int mNum;                      // +0x0
    int m4[3];
};

struct LMAP_FILE_APPEAR_POINT_HEAD {
    unsigned char mId;             // +0x0
    unsigned char _pad_1[7];
    int mNum;                      // +0x8
    int mOfs;                      // +0xc
};

struct LMAP_FILE_APPEAR_POINT {
    float mPos[4];
};

struct LMAP_APPEAR_POINT_INFO {
    unsigned char mId;             // +0x0
    unsigned char _pad_1[7];
    int mNum;                      // +0x8
    LMAP_FILE_APPEAR_POINT *pPoint; // +0xc
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[0x44];
    int mAppear_num;               // +0x44
    LMAP_APPEAR_POINT_INFO *pAppear; // +0x48
};

class classWORLD_MAP {
public:
    int appear_point_info_entry(signed char *pLmap_adr, WMAP_LOCAL_MAP_INFO *pLocal_map_info);
};

extern char DAT_004bd6f0[];

extern "C" unsigned int *malloc(classHEAP *, unsigned int, int);

int classWORLD_MAP::appear_point_info_entry(signed char *pLmap_adr, WMAP_LOCAL_MAP_INFO *pLocal_map_info)
{
    signed char *pAppear_point_info_adr;
    LMAP_FILE_APPEAR_POINT_INFO_HEAD *pFile_appear_point_info_head;
    LMAP_FILE_APPEAR_POINT_HEAD *pFile_appear_point_info;
    LMAP_APPEAR_POINT_INFO *pAppear_point_info;
    LMAP_FILE_APPEAR_POINT *pFile_appear_point;
    LMAP_FILE_APPEAR_POINT *pAppear_point;
    int i;
    int j;

    if (*(int *)(pLmap_adr + 0x4c) == 0)
        return 1;
    pAppear_point_info_adr = pLmap_adr + *(int *)(pLmap_adr + 0x4c);
    pFile_appear_point_info_head = (LMAP_FILE_APPEAR_POINT_INFO_HEAD *)pAppear_point_info_adr;
    pLocal_map_info->mAppear_num = pFile_appear_point_info_head->mNum;
    if (pLocal_map_info->mAppear_num == 0)
        return 1;
    pLocal_map_info->pAppear = (LMAP_APPEAR_POINT_INFO *)malloc((classHEAP *)DAT_004bd6f0, pLocal_map_info->mAppear_num * sizeof(LMAP_APPEAR_POINT_INFO), 16);
    pAppear_point_info = pLocal_map_info->pAppear;
    if (pAppear_point_info == 0)
        return 0;
    pFile_appear_point_info = (LMAP_FILE_APPEAR_POINT_HEAD *)(pFile_appear_point_info_head + 1);
    for (i = 0; i < pLocal_map_info->mAppear_num; i++) {
        pAppear_point_info->mId = pFile_appear_point_info->mId;
        pAppear_point_info->mNum = pFile_appear_point_info->mNum;
        pAppear_point_info->pPoint = (LMAP_FILE_APPEAR_POINT *)malloc((classHEAP *)DAT_004bd6f0, pAppear_point_info->mNum * sizeof(LMAP_FILE_APPEAR_POINT), 16);
        if (pAppear_point_info->pPoint == 0)
            return 0;
        pAppear_point = pAppear_point_info->pPoint;
        pFile_appear_point = (LMAP_FILE_APPEAR_POINT *)(pAppear_point_info_adr + pFile_appear_point_info->mOfs);
        for (j = 0; j < pAppear_point_info->mNum; j++) {
            *pAppear_point++ = *pFile_appear_point++;
        }
        pFile_appear_point_info++;
        pAppear_point_info++;
    }
    return 1;
}

#endif
