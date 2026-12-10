// Recovered from c_enemy_plot.cpp: indicate_area_entry at 0x317560, 408 bytes.
// EMI indicate areas: copy, matrix, 1.5x radius, per-kind counts

#ifndef RECOVERED_INDICATE_AREA_ENTRY_CPP
#define RECOVERED_INDICATE_AREA_ENTRY_CPP

// Recovered from c_enemy_plot.cpp: classENEMY_PLOT::indicate_area_entry at
// 0x317560, 408 bytes. Loads the indicate areas from an EMI file: copies
// each area, builds its placement matrix from the y direction and position,
// takes 1.5 times its largest half size as the check radius, and counts
// the areas of each kind.

#include "include/vu0.h"

struct EMI_FILE_HEAD {
    unsigned char _pad_0[4];
    int area_num;          // +0x4
    unsigned char _pad_8[8];
};

struct EMI_FILE_AREA_DATA {
    signed char attr;      // +0x00
    signed char kind;      // +0x01
    signed char flag;      // +0x02
    unsigned char _pad_3;
    short dir_y;           // +0x04
    short param;           // +0x06
    int id;                // +0x08
    unsigned char _pad_c[4];
    sceVu0FVECTOR pos;     // +0x10
    sceVu0FVECTOR size;    // +0x20
};

struct EMPLOT_INDICATE_AREA_WORK {
    signed char attr;      // +0x00
    unsigned char kind;    // +0x01
    signed char flag;      // +0x02
    unsigned char _pad_3;
    short dir_y;           // +0x04
    short param;           // +0x06
    int id;                // +0x08
    unsigned char _pad_c[4];
    sceVu0FVECTOR pos;     // +0x10
    sceVu0FVECTOR size;    // +0x20, size[3] is the check radius
    sceVu0FMATRIX mat;     // +0x30
};

class classHEAP {
public:
    unsigned int * malloc(unsigned int size, int align);
};

extern classHEAP Heap;

extern "C" void * memset(void * dst, int value, unsigned int size);
void Vu0_make_matrix_Y(float (*m)[4], short sv0);

class classENEMY_PLOT {
public:
    int mEmr_course_num;                              // +0x00
    void * mpEmr_course_adr;                          // +0x04
    int mIndicate_area_num;                           // +0x08
    EMPLOT_INDICATE_AREA_WORK * mpIndicate_area_adr;  // +0x0c
    int mIndicate_area_id_num[5];                     // +0x10
    int indicate_area_entry(signed char * pFile_adr);
};

int classENEMY_PLOT::indicate_area_entry(signed char * pFile_adr)
{
    EMI_FILE_HEAD * pFile_head = (EMI_FILE_HEAD *)pFile_adr;
    EMI_FILE_AREA_DATA * pFile_area;
    EMPLOT_INDICATE_AREA_WORK * pWork;
    int i;
    int size;

    mIndicate_area_num = pFile_head->area_num;
    size = mIndicate_area_num * sizeof(EMPLOT_INDICATE_AREA_WORK);
    mpIndicate_area_adr = (EMPLOT_INDICATE_AREA_WORK *)Heap.malloc(size, 16);
    if (!mpIndicate_area_adr) {
        return 0;
    }
    memset(mpIndicate_area_adr, 0, size);
    pWork = mpIndicate_area_adr;
    pFile_area = (EMI_FILE_AREA_DATA *)(pFile_adr + sizeof(EMI_FILE_HEAD));
    for (i = 0; i < mIndicate_area_num; i++, pFile_area++, pWork++) {
        pWork->attr = pFile_area->attr;
        pWork->kind = pFile_area->kind;
        pWork->flag = pFile_area->flag;
        pWork->dir_y = pFile_area->dir_y;
        pWork->param = pFile_area->param;
        pWork->id = pFile_area->id;
        Vu0CopyVector(pWork->pos, pFile_area->pos);
        Vu0CopyVectorMove(pWork->size, pFile_area->size);
        Vu0_make_matrix_Y(pWork->mat, pWork->dir_y);
        sceVu0TransMatrix(pWork->mat, pWork->mat, pWork->pos);
        pWork->size[3] = pWork->size[0];
        if (pWork->size[3] < pWork->size[1]) {
            pWork->size[3] = pWork->size[1];
        }
        if (pWork->size[3] < pWork->size[2]) {
            pWork->size[3] = pWork->size[2];
        }
        pWork->size[3] *= 1.5f;
        mIndicate_area_id_num[pWork->kind]++;
    }
    return 1;
}

#endif
