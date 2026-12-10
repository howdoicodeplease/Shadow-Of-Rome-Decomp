// Recovered from c_anm_spr.cpp: spr_gp_disp at 0x334c00, 1864 bytes.
// Fable clean C

#ifndef RECOVERED_SPR_GP_DISP_CPP
#define RECOVERED_SPR_GP_DISP_CPP

// classANM_SPR::spr_gp_disp at 0x334c00 (c_anm_spr.cpp), clean C.
// Draws every sprite of one pattern group as a textured quad: optional
// centring, reverse order, per-sprite scale and a rotation about Y, then
// the blend and clamp register packets around the quads.

#include "include/vu0.h"
class classTEX_HANDLE;

class classPRIM_OT {
public:
    void entry(void *, unsigned int);
};

struct REG {
    unsigned int mTag;
    unsigned int mAttr;
    unsigned long mData;        // +0x8
};

struct ANM_HEADER {
    unsigned short m0;
    unsigned short mTex_size;       // +0x2
    unsigned short mPattern_num;    // +0x4
};

struct ANM_SPRITE {
    unsigned char mTu;              // +0x0
    unsigned char mTv;              // +0x1
    unsigned char mU;               // +0x2
    unsigned char mV;               // +0x3
    unsigned short mUv_hi;          // +0x4
    unsigned short m6;              // +0x6
    short mW;                       // +0x8
    short mH;                       // +0xa
    unsigned short mC;              // +0xc
    unsigned short mTuv_hi;         // +0xe
    short mSx;                      // +0x10
    short mSy;                      // +0x12
};

class classANM_SPR {
public:
    ANM_HEADER *mpAnm_head;
    void *mpSequence;
    classTEX_HANDLE *mpAnm_tex_handle;
    void *(mpTsq_head[4]);
    unsigned int mPattern_num;
    unsigned int mSequence_num;
    unsigned int *(mpPattern_list[310]);

    int spr_gp_disp(unsigned int id, unsigned int attr, int pos_x, int pos_y, int z, int prio,
                    unsigned int rgba, int scale_x, int scale_y, unsigned short rot_y);
};

extern classPRIM_OT DAT_004f0800;
extern void *DAT_004ecd3c;

void Vu0_rot_matrix_Y(float out[4][4], float in[4][4], short angle);

void Spr_trans_sub(classTEX_HANDLE *pTex, unsigned char tex_id, unsigned char clut_id,
                   int x0, int y0, int z0, int x1, int y1, int z1,
                   int x2, int y2, int z2, int x3, int y3, int z3,
                   unsigned short u, unsigned short v, unsigned short w, unsigned short h,
                   int sx, int sy, unsigned char abr, unsigned int rgba, int ot);

#define ABS(a) ((a) < 0 ? -(a) : (a))

int classANM_SPR::spr_gp_disp(unsigned int id, unsigned int attr, int pos_x, int pos_y, int z, int prio,
                              unsigned int rgba, int scale_x, int scale_y, unsigned short rot_y)
{
    int ret;
    int spr_num;
    int i;
    int u;
    int v;
    int w;
    int h;
    int x0;
    int y0;
    int x1;
    int y1;
    int x2;
    int y2;
    int x3;
    int y3;
    int sx;
    int sy;
    int cx;
    int cy;
    ANM_SPRITE *pAsp;

    ret = 0;
    if (mpAnm_tex_handle && mpAnm_head && id < mpAnm_head->mPattern_num && id < 310 && mpPattern_list[id]) {
        spr_num = *mpPattern_list[id];
        pAsp = (ANM_SPRITE *)(mpPattern_list[id] + 1);
        if (attr & 4) {
            cx = ((((mpAnm_head->mTex_size >> 2) & 0x1f) + 1) << 5) >> 1;
            cy = ((((mpAnm_head->mTex_size >> 7) & 0x1f) + 1) << 5) >> 1;
        } else {
            cy = 0;
            cx = 0;
        }
        if (attr & 8) {
            pAsp += spr_num - 1;
        }
        if (!(attr & 0x10)) {
            pos_x <<= 4;
            pos_y <<= 3;
        } else {
            pos_y >>= 1;
        }
        {
            REG *pReg = (REG *)DAT_004ecd3c;
            pReg->mTag = 0x80000000;
            pReg->mAttr = 0x4100048;
            pReg->mData = 0x5020b;
            DAT_004f0800.entry(pReg, prio);
            DAT_004ecd3c = pReg + 1;
        }
        {
            REG *pReg = (REG *)DAT_004ecd3c;
            pReg->mTag = 0x80000000;
            pReg->mAttr = 0x4100015;
            pReg->mData = 0x61;
            DAT_004f0800.entry(pReg, prio);
            DAT_004ecd3c = pReg + 1;
        }
        for (i = 0; i < spr_num; i++) {
            w = pAsp->mW;
            h = pAsp->mH;
            sx = pAsp->mSx * scale_x >> 8;
            sy = pAsp->mSy * scale_y >> 8;
            u = pAsp->mU + ((pAsp->mUv_hi & 3) << 8) - cx;
            v = pAsp->mV + (((pAsp->mUv_hi >> 2) & 3) << 8) - cy;
            x0 = scale_x * u;
            y0 = scale_y * v;
            x1 = x3 = x0 + ABS(w * sx >> 4);
            x2 = x0;
            y2 = y3 = y0 + ABS(h * sy >> 4);
            y1 = y0;
            if (rot_y & 0xfff) {
                float mat[4][4];
                float vec[4];

                sceVu0UnitMatrix(mat);
                Vu0_rot_matrix_Y(mat, mat, rot_y);
                vec[1] = 0.0f;
                vec[3] = 1.0f;
                vec[0] = x0;
                vec[2] = y0;
                sceVu0ApplyMatrix(vec, mat, vec);
                x0 = vec[0];
                y0 = vec[2];
                vec[0] = x1;
                vec[2] = y1;
                sceVu0ApplyMatrix(vec, mat, vec);
                x1 = vec[0];
                y1 = vec[2];
                vec[0] = x2;
                vec[2] = y2;
                sceVu0ApplyMatrix(vec, mat, vec);
                x2 = vec[0];
                y2 = vec[2];
                vec[0] = x3;
                vec[2] = y3;
                sceVu0ApplyMatrix(vec, mat, vec);
                x3 = vec[0];
                y3 = vec[2];
            }
            x0 >>= 4;
            x1 >>= 4;
            x2 >>= 4;
            x3 >>= 4;
            y0 >>= 5;
            y1 >>= 5;
            y2 >>= 5;
            y3 >>= 5;
            x0 += pos_x;
            x1 += pos_x;
            x2 += pos_x;
            x3 += pos_x;
            y0 += pos_y;
            y1 += pos_y;
            y2 += pos_y;
            y3 += pos_y;
            u = pAsp->mTu + ((pAsp->mTuv_hi & 3) << 8);
            v = pAsp->mTv + (((pAsp->mTuv_hi >> 2) & 3) << 8);
            u <<= 4;
            v <<= 4;
            w <<= 4;
            h <<= 4;
            if (!(attr & 0x40)) {
                u += 4;
                v += 4;
                w -= 8;
                h -= 8;
            }
            Spr_trans_sub(mpAnm_tex_handle, ((pAsp->mTuv_hi >> 14) & 3) | ((pAsp->m6 >> 3) & 4),
                          (pAsp->mUv_hi >> 6) & 0xf,
                          x0, y0, z, x1, y1, z, x2, y2, z, x3, y3, z,
                          u, v, w, h, sx, sy, 0, rgba, prio);
            if (attr & 8) {
                pAsp--;
            } else {
                pAsp++;
            }
        }
        {
            REG *pReg = (REG *)DAT_004ecd3c;
            if (attr & 0x40) {
                pReg->mTag = 0x80000000;
                pReg->mAttr = 0x4100015;
                pReg->mData = 1;
                DAT_004f0800.entry(pReg, prio);
            } else {
                pReg->mTag = 0x80000000;
                pReg->mAttr = 0x4100015;
                pReg->mData = 0x61;
                DAT_004f0800.entry(pReg, prio);
            }
            DAT_004ecd3c = pReg + 1;
        }
        {
            REG *pReg = (REG *)DAT_004ecd3c;
            if (attr & 0x80) {
                pReg->mTag = 0x80000000;
                pReg->mAttr = 0x4100048;
                pReg->mData = 0x51001;
                DAT_004f0800.entry(pReg, prio);
            } else {
                pReg->mTag = 0x80000000;
                pReg->mAttr = 0x4100048;
                pReg->mData = 0x517fb;
                DAT_004f0800.entry(pReg, prio);
            }
            DAT_004ecd3c = pReg + 1;
        }
        ret = 1;
    }
    return ret;
}

#endif
