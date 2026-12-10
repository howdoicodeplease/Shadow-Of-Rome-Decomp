// Recovered from c_world_map.cpp: layer_entry at 0x28b500, 968 bytes.

// Recovered from c_world_map.cpp: classWORLD_MAP::layer_entry at 0x28b500, 968 bytes.
// Builds the layer table of a local map from its file: for each layer it
// copies the extents, expands the 16-bit form image to bytes and builds a
// one-bit-per-cell hit image (rows padded to whole bytes). When the file
// has range data it copies each layer's min/max box and makes the max
// extents positive. Returns 0 when an allocation fails, otherwise 1.

#ifndef RECOVERED_LAYER_ENTRY_CPP
#define RECOVERED_LAYER_ENTRY_CPP

#include "include/vu0.h"

class classHEAP;

struct WMAP_LMAP_LAYER_INFO {
    short x;                        // +0x00
    short y;                        // +0x02
    short z;                        // +0x04
    short w;                        // +0x06
    short h;                        // +0x08
    short pad;                      // +0x0a
    unsigned char * pForm_img;      // +0x0c
    unsigned char * pHit_img;       // +0x10
    unsigned char _pad_14[0x20 - 0x14];
    sceVu0FVECTOR min;              // +0x20
    sceVu0FVECTOR max;              // +0x30
};

struct LMAP_FILE_LAYER_INFO {
    short x;                        // +0x00
    short y;                        // +0x02
    short z;                        // +0x04
    short w;                        // +0x06
    short h;                        // +0x08
    short pad;                      // +0x0a
    int form_ofs;                   // +0x0c
    int info_ofs;                   // +0x10
};

struct LMAP_FILE_LAYER_RANGE_INFO {
    sceVu0FVECTOR min;              // +0x00
    sceVu0FVECTOR max;              // +0x10
};

struct LMAP_FILE_HEAD {
    unsigned char _pad_0[0x40];
    int layer_info_ofs;             // +0x40
    unsigned char _pad_44[0x58 - 0x44];
    int range_info_ofs;             // +0x58
};

struct WMAP_LOCAL_MAP_INFO {
    unsigned char _pad_0[0x24];
    int layer_num;                  // +0x24
    unsigned char _pad_28[0x38 - 0x28];
    WMAP_LMAP_LAYER_INFO * pLayer_info; // +0x38
    unsigned char _pad_3c[0x5c - 0x3c];
    unsigned char range_flag;       // +0x5c
};

class classWORLD_MAP {
public:
    int layer_entry(signed char * pLmap_adr, WMAP_LOCAL_MAP_INFO * pLocal_map_info);
};

extern classHEAP DAT_004bd6f0;

extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
extern "C" void FUN_00125d58(void *, int, int);

int classWORLD_MAP::layer_entry(signed char * pLmap_adr, WMAP_LOCAL_MAP_INFO * pLocal_map_info)
{
    int layer;
    int size;
    int i;
    WMAP_LMAP_LAYER_INFO * pLayer_info;
    LMAP_FILE_LAYER_INFO * pFile_layer_info;
    LMAP_FILE_LAYER_RANGE_INFO * pFile_layer_range_info;
    LMAP_FILE_HEAD * pLmap_head;
    unsigned short * pInfo_img;
    unsigned char * pForm_img;
    unsigned char * pDst_img;
    int x;
    int z;

    pLocal_map_info->pLayer_info = (WMAP_LMAP_LAYER_INFO *)malloc(&DAT_004bd6f0, pLocal_map_info->layer_num << 6, 16);
    if (pLocal_map_info->pLayer_info == 0) {
        return 0;
    }
    FUN_00125d58(pLocal_map_info->pLayer_info, 0, pLocal_map_info->layer_num << 6);
    pLmap_head = (LMAP_FILE_HEAD *)pLmap_adr;
    pFile_layer_info = (LMAP_FILE_LAYER_INFO *)(pLmap_adr + pLmap_head->layer_info_ofs);
    pLayer_info = pLocal_map_info->pLayer_info;
    for (layer = 0; layer < pLocal_map_info->layer_num; layer++, pLayer_info++, pFile_layer_info++) {
        pLayer_info->x = pFile_layer_info->x;
        pLayer_info->y = pFile_layer_info->y;
        pLayer_info->z = pFile_layer_info->z;
        pLayer_info->w = pFile_layer_info->w;
        pLayer_info->h = pFile_layer_info->h;
        size = pFile_layer_info->w * pFile_layer_info->h;
        pLayer_info->pForm_img = (unsigned char *)malloc(&DAT_004bd6f0, size, 16);
        if (pLayer_info->pForm_img == 0) {
            return 0;
        }
        FUN_00125d58(pLayer_info->pForm_img, 0, size);
        pInfo_img = (unsigned short *)(pLmap_adr + pFile_layer_info->info_ofs);
        for (i = 0; i < size; i++) {
            pLayer_info->pForm_img[i] = pInfo_img[i];
        }
        size = pFile_layer_info->h * (pFile_layer_info->w / 8 + (pFile_layer_info->w % 8 ? 1 : 0));
        pLayer_info->pHit_img = (unsigned char *)malloc(&DAT_004bd6f0, size, 16);
        if (pLayer_info->pHit_img == 0) {
            return 0;
        }
        FUN_00125d58(pLayer_info->pHit_img, 0, size);
        pForm_img = (unsigned char *)(pLmap_adr + pFile_layer_info->form_ofs);
        for (z = 0; z < pFile_layer_info->h; z++) {
            pDst_img = pLayer_info->pHit_img + z * (pFile_layer_info->w / 8 + (pFile_layer_info->w % 8 ? 1 : 0));
            for (x = 0; x < pFile_layer_info->w; x++, pForm_img++) {
                if (*pForm_img != 0) {
                    pDst_img[x / 8] |= 1 << (x % 8);
                }
            }
        }
    }
    if (pLmap_head->range_info_ofs == 0) {
        return 1;
    }
    pLocal_map_info->range_flag = 1;
    pFile_layer_range_info = (LMAP_FILE_LAYER_RANGE_INFO *)(pLmap_adr + pLmap_head->range_info_ofs);
    pLayer_info = pLocal_map_info->pLayer_info;
    for (layer = 0; layer < pLocal_map_info->layer_num; layer++, pLayer_info++, pFile_layer_range_info++) {
        Vu0CopyVector(pLayer_info->min, pFile_layer_range_info->min);
        Vu0CopyVectorMove(pLayer_info->max, pFile_layer_range_info->max);
        pLayer_info->max[0] = pLayer_info->max[0] < 0.0f ? -pLayer_info->max[0] : pLayer_info->max[0];
        pLayer_info->max[1] = pLayer_info->max[1] < 0.0f ? -pLayer_info->max[1] : pLayer_info->max[1];
        pLayer_info->max[2] = pLayer_info->max[2] < 0.0f ? -pLayer_info->max[2] : pLayer_info->max[2];
    }
    return 1;
}

#endif
