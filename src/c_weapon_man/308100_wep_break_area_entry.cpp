// Recovered from c_weapon_man.cpp: wep_break_area_entry at 0x308100, 352 bytes.

// Recovered from c_weapon_man.cpp: classWEAPON_MAN::wep_break_area_entry at 0x308100, 352 bytes.
// Loads the weapon-break areas from a file: allocates and clears one work
// per area, copies each area's id, direction, position and size, builds its
// placement matrix, and sets its radius to 1.5 times the largest size axis.
// Returns 0 when the allocation fails.

#ifndef RECOVERED_WEP_BREAK_AREA_ENTRY_CPP
#define RECOVERED_WEP_BREAK_AREA_ENTRY_CPP

#include "include/vu0.h"

extern "C" void *memset(void *p, int c, unsigned int n);

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

struct WBA_FILE_HEAD {
    int mId;
    int mArea_num;                  // +0x4
    unsigned char _pad_8[8];
};

struct WBA_FILE_AREA_DATA {
    int mId;                        // +0x0
    short mDir;                     // +0x4
    unsigned char _pad_6[10];
    sceVu0FVECTOR mPos;             // +0x10
    sceVu0FVECTOR mSize;            // +0x20
};

struct WEP_BREAK_AREA_WORK {
    int mId;                        // +0x0
    short mDir;                     // +0x4
    unsigned char _pad_6[10];
    sceVu0FVECTOR mPos;             // +0x10
    sceVu0FVECTOR mSize;            // +0x20
    sceVu0FMATRIX mMat;             // +0x30
};

class classWEAPON_MAN {
public:
    unsigned char _pad_0[4];
    int mWep_break_area_num;        // +0x4
    WEP_BREAK_AREA_WORK *mpWep_break_area_adr; // +0x8

    int wep_break_area_entry(signed char *pFile_adr);
};

extern classHEAP DAT_004bd6c0;

void Vu0_make_matrix_Y(float (*m)[4], short ang);

int classWEAPON_MAN::wep_break_area_entry(signed char *pFile_adr)
{
    WBA_FILE_HEAD *pFile_head;
    WBA_FILE_AREA_DATA *pFile_area;
    WEP_BREAK_AREA_WORK *pWork;
    int i;
    int size;

    pFile_head = (WBA_FILE_HEAD *)pFile_adr;
    mWep_break_area_num = pFile_head->mArea_num;
    size = mWep_break_area_num * sizeof(WEP_BREAK_AREA_WORK);
    mpWep_break_area_adr = (WEP_BREAK_AREA_WORK *)DAT_004bd6c0.malloc(size, 16);
    if (mpWep_break_area_adr == 0) {
        return 0;
    }
    memset(mpWep_break_area_adr, 0, size);
    pWork = mpWep_break_area_adr;
    pFile_area = (WBA_FILE_AREA_DATA *)(pFile_head + 1);
    for (i = 0; i < mWep_break_area_num; i++, pFile_area++, pWork++) {
        pWork->mId = pFile_area->mId;
        pWork->mDir = pFile_area->mDir;
        Vu0CopyVector(pWork->mPos, pFile_area->mPos);
        Vu0CopyVectorMove(pWork->mSize, pFile_area->mSize);
        Vu0_make_matrix_Y(pWork->mMat, pWork->mDir);
        sceVu0TransMatrix(pWork->mMat, pWork->mMat, pWork->mPos);
        pWork->mSize[3] = pWork->mSize[0];
        if (pWork->mSize[3] < pWork->mSize[1]) {
            pWork->mSize[3] = pWork->mSize[1];
        }
        if (pWork->mSize[3] < pWork->mSize[2]) {
            pWork->mSize[3] = pWork->mSize[2];
        }
        pWork->mSize[3] *= 1.5f;
    }
    return 1;
}

#endif
