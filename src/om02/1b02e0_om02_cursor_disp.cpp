// Recovered from om02.cpp: om02_cursor_disp at 0x1b02e0, 440 bytes.

// Recovered from om02.cpp: om02_cursor_disp at 0x1b02e0, 440 bytes.
// Shows the throw cursor for object 02. If the player has a throw target,
// the cursor goes 100 units above it, and is shown locked when the target
// is within 2200 units of pos0. Otherwise the cursor goes where a 2200-unit
// ray from pos0 along (dir_x, dir_y) first hits the scenery, or at the ray's
// end.
//
// The manifest names this function without C++ mangling, and the caller
// passes an unused first argument that DWARF does not record.

#ifndef RECOVERED_OM02_CURSOR_DISP_CPP
#define RECOVERED_OM02_CURSOR_DISP_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classCHARACTER {
public:
    classOBJ_MODEL *weapon_throw_search(float *pos0, short dir_y);
};

class classPLAYER : public classCHARACTER {
};

extern classPLAYER *DAT_004e6e60;
extern classADJ_SCR_MAN *DAT_004bd960;

void Vu0_make_matrix_XY(float (*m)[4], short sv0, short sv1);
int Adj_scr_line_check(classADJ_SCR_MAN *pManager, unsigned int opt_flag, float *pos0, float *pos1,
                       float (*pIs_pos)[4], float (*pIs_normal)[4]);
void throw_cursor_disp(unsigned char type, unsigned char lock);

extern "C" void om02_cursor_disp(void *pOm, float *pos0, short dir_x, short dir_y)
{
    sceVu0FVECTOR is_pos;
    classOBJ_MODEL *pThrow;
    classPLAYER *pPl;
    float dist2;
    unsigned char disp_flag;

    pPl = DAT_004e6e60;
    disp_flag = 0;
    pThrow = pPl->weapon_throw_search(pos0, dir_y);
    if (pThrow != 0) {
        sceVu0CopyVector(is_pos, pThrow->mPos);
        is_pos[1] += 100.0f;
        dist2 = (pos0[0] - is_pos[0]) * (pos0[0] - is_pos[0])
              + (pos0[1] - is_pos[1]) * (pos0[1] - is_pos[1])
              + (pos0[2] - is_pos[2]) * (pos0[2] - is_pos[2]);
        if (dist2 <= 4840000.0f) {
            disp_flag = 1;
        }
    } else {
        sceVu0FVECTOR vec = { 0.0f, 0.0f, 0.0f, 1.0f };
        sceVu0FVECTOR hit_pos;
        sceVu0FVECTOR hit_norm;
        sceVu0FMATRIX mat;

        vec[2] = 2200.0f;
        Vu0_make_matrix_XY(mat, dir_x, dir_y);
        sceVu0ApplyMatrix(vec, mat, vec);
        sceVu0AddVector(vec, vec, pos0);
        int hit;
        if (Adj_scr_line_check(DAT_004bd960, 263, vec, pos0, &hit_pos, &hit_norm) == 0) {
            hit = 0;
            Vu0CopyVectorMove(is_pos, vec);
        } else {
            hit = 1;
            Vu0CopyVectorMove(is_pos, hit_pos);
        }
    }
    throw_cursor_disp(0, disp_flag);
}

#endif
