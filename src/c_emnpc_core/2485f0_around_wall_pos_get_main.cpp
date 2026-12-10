// Recovered from c_emnpc_core.cpp: around_wall_pos_get_main at 0x2485f0, 268 bytes.
// DeepSeek rewrite: first vector copy as a plain __int128 copy through source and destination pointer locals; no new vu0.h helper needed

// around_wall_pos_get_main at 0x2485f0, 268 bytes.

#ifndef RECOVERED_AROUND_WALL_POS_GET_MAIN_CPP
#define RECOVERED_AROUND_WALL_POS_GET_MAIN_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0xe0];
    unsigned int me0; // +0xe0

    int around_wall_pos_get_main(float * pos, int jnt, int dir, float rad, int get_dir);
};

extern int DAT_00458fb0 __attribute__((section(".data")));
extern int DAT_004c8a60 __attribute__((section(".data")));

extern "C" void Vu0_make_matrix_Y(float (*m)[4], short rot);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *,
                                  float *, void *, void *);

int classEMNPC_CORE::around_wall_pos_get_main(float * pos, int jnt, int dir,
                                              float rad, int get_dir)
{
    sceVu0FVECTOR null_pos; // sp+0x90
    sceVu0FVECTOR ckvec;    // sp+0x80
    sceVu0FVECTOR is_pos;   // sp+0x70
    sceVu0FMATRIX m;        // sp+0x30
    int rep = 0;

    const float *s = (const float *)&DAT_00458fb0;
    float *d = ckvec;
    Vu0CopyVectorSched(d, s);

    if (get_dir & 0x80000000) {
        get_dir &= 0x7fffffff;
        rep = 8;
    }

    if (jnt == -1) {
        sceVu0CopyVector(null_pos, (const float *)((char *)this + 0x90));
    } else {
        sceVu0CopyVector(null_pos,
                         (const float *)(*(unsigned int *)((char *)this + 0xe0) +
                                         (jnt << 6) + 0x30));
    }

    ckvec[2] = rad;

    Vu0_make_matrix_Y(m, (short)(dir + get_dir * 0x200));
    sceVu0ApplyMatrix(ckvec, m, ckvec);
    sceVu0AddVector(ckvec, null_pos, ckvec);

    int result = Adj_scr_line_check((classADJ_SCR_MAN *)&DAT_004c8a60,
                                    (unsigned int)(rep | 0x101),
                                    ckvec, null_pos, is_pos, 0);
    if (result != 0) {
        sceVu0CopyVector(pos, is_pos);
    }
    return result;
}

#endif
