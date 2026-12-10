// Recovered from c_scrblood.cpp: set_entry_data at 0x3843f0, 752 bytes.
// blood drop quad setup

// Recovered from c_scrblood.cpp: set_entry_data at 0x3843f0, 752 bytes.
// Writes one blood drop as a quad into a chunk at vertex no: the four
// corners lie on a circle of radius size / (8 * sqrt 2) around the drop,
// turned by its z angle in the drop's tilted plane (x and y angles), with the
// drop's uvs and colour (the first two corners flagged 0x2000000 in the
// colour word).

#ifndef RECOVERED_SET_ENTRY_DATA_CPP
#define RECOVERED_SET_ENTRY_DATA_CPP

#include "include/vu0.h"

extern float DAT_004232f0[];
inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }
inline float COS(short a) { return DAT_004232f0[(a + 0x400) & 0xfff]; }

extern void Vu0_make_matrix_XY(sceVu0FMATRIX m, short x, short y);

struct MOD_VERTEX {
    float x;
    float y;
    float z;
};

struct _SCRB_C_WK {
    _SCRB_C_WK *next;               // +0x00
    unsigned char _pad_4[0x10 - 0x4];
    MOD_VERTEX vert[20];            // +0x10
    unsigned short uv[20][2];       // +0x100
    unsigned int rgba[20];          // +0x150
};

struct SCR_BLOOD_ENTRY {
    sceVu0FVECTOR pos;              // +0x00
    unsigned char _pad_10[0x14 - 0x10];
    unsigned short uv[4][2];        // +0x14
    unsigned int rgba;              // +0x24
    unsigned short size;            // +0x28
    short rx;                       // +0x2a
    short ry;                       // +0x2c
    short rz;                       // +0x2e
};

class classSCR_BLOOD {
public:
    void set_entry_data(_SCRB_C_WK *pChank, SCR_BLOOD_ENTRY *pEntry, int no);
};

void classSCR_BLOOD::set_entry_data(_SCRB_C_WK *pChank, SCR_BLOOD_ENTRY *pEntry, int no)
{
    unsigned int rgba;
    sceVu0FMATRIX m0;
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    float ox;
    float oz;

    rgba = pEntry->rgba & 0xfcffffff;
    Vu0_make_matrix_XY(m0, pEntry->rx, pEntry->ry);
    sceVu0CopyVector(m0[3], pEntry->pos);
    ox = 0.0883874968f * (pEntry->size * SIN(pEntry->rz));
    oz = 0.0883874968f * (pEntry->size * COS(pEntry->rz));
    v0[3] = 1.0f;
    v0[1] = 0.0f;
    v0[0] = ox;
    v0[2] = oz;
    sceVu0ApplyMatrix(v1, m0, v0);
    pChank->vert[no].x = v1[0];
    pChank->vert[no].y = v1[1];
    pChank->vert[no].z = v1[2];
    v0[0] = oz;
    v0[2] = -ox;
    sceVu0ApplyMatrix(v1, m0, v0);
    pChank->vert[no + 1].x = v1[0];
    pChank->vert[no + 1].y = v1[1];
    pChank->vert[no + 1].z = v1[2];
    v0[0] = -oz;
    v0[2] = ox;
    sceVu0ApplyMatrix(v1, m0, v0);
    pChank->vert[no + 2].x = v1[0];
    pChank->vert[no + 2].y = v1[1];
    pChank->vert[no + 2].z = v1[2];
    v0[0] = -ox;
    v0[2] = -oz;
    sceVu0ApplyMatrix(v1, m0, v0);
    pChank->vert[no + 3].x = v1[0];
    pChank->vert[no + 3].y = v1[1];
    pChank->vert[no + 3].z = v1[2];
    pChank->uv[no][0] = pEntry->uv[0][0];
    pChank->uv[no][1] = pEntry->uv[0][1];
    pChank->uv[no + 1][0] = pEntry->uv[1][0];
    pChank->uv[no + 1][1] = pEntry->uv[1][1];
    pChank->uv[no + 2][0] = pEntry->uv[2][0];
    pChank->uv[no + 2][1] = pEntry->uv[2][1];
    pChank->uv[no + 3][0] = pEntry->uv[3][0];
    pChank->uv[no + 3][1] = pEntry->uv[3][1];
    // The last three colours are addressed from the chunk base with an
    // unsigned index; the plain rgba[no + k] form folds the offsets.
    pChank->rgba[no] = rgba | 0x2000000;
    *(unsigned int *)((char *)pChank + 0x150 + (unsigned int)(no + 1) * 4) = rgba | 0x2000000;
    *(unsigned int *)((char *)pChank + 0x150 + (unsigned int)(no + 2) * 4) = rgba;
    *(unsigned int *)((char *)pChank + 0x150 + (unsigned int)(no + 3) * 4) = rgba;
}

#endif
