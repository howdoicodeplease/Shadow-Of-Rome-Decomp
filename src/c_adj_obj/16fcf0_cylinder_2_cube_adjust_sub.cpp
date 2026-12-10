// Recovered from c_adj_obj.cpp: cylinder_2_cube_adjust_sub at 0x16fcf0, 2444 bytes.

// Recovered from c_adj_obj.cpp: cylinder_2_cube_adjust_sub at 0x16fcf0, 2444 bytes.
// cylinder_2_cube_adjust_sub

#ifndef RECOVERED_CYLINDER_2_CUBE_ADJUST_SUB_CPP
#define RECOVERED_CYLINDER_2_CUBE_ADJUST_SUB_CPP

// Pushes cylinder entries (pEm) out of cube entries (pSt). For every pair it
// takes the current and old offsets into the cube's yaw frame and tests them
// against the half height and the summed x and z sizes. Mode 0 only reports a
// hit. Otherwise it works out an adjustment: vertically when the old offset
// was above or below the cube, else along the z or x face the segment from old
// to new crossed, else along the shallower axis. The adjustment is moved back
// to world space and added to the cylinder (mode 1) or, with the offsets
// flipped, to the cube (mode 2). Returns the number of hits; 0 as soon as a
// cube entry is unused.

#include "include/vu0.h"

struct ADJ_OBJ_WORK {
    unsigned char mFlag;              // +0x0
    signed char mHit_flag;          // +0x1
    signed char mHit_flag_old;      // +0x2
    unsigned char _pad_3;
    float (*pMat)[4][4];            // +0x4
    short mHit_cnt;                 // +0x8
    unsigned char _pad_a[6];
    sceVu0FVECTOR mSize;            // +0x10
    sceVu0FVECTOR mSize_org;        // +0x20
    float mScale_x;                 // +0x30
    float mScale_y;                 // +0x34
    float mScale_z;                 // +0x38
    unsigned char _pad_3c[4];
    sceVu0FVECTOR mPos;             // +0x40
    sceVu0FVECTOR mOld;             // +0x50
    sceVu0FVECTOR mOffset;          // +0x60
    unsigned char _pad_70[0x10];
    sceVu0FVECTOR mOffset_org;      // +0x80
    unsigned char _pad_90[0x10];
};

class classWORK_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
};

class classADJ_OBJ {
public:
    signed char mWork_num;          // +0x0
    signed char mEntry_num;         // +0x1
    unsigned char _pad_2[2];
    ADJ_OBJ_WORK *mpWork_adr;       // +0x4
    classWORK_CORE *mpParent;       // +0x8
    unsigned int mAttr;             // +0xc
};

extern "C" void Vu0_make_matrix_Y(void *, short);

inline void add_pos(float *p, float *v)
{
    sceVu0AddVector(p, p, v);
    p[3] = 1.0f;
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

int cylinder_2_cube_adjust_sub(classADJ_OBJ * pEm, classADJ_OBJ * pSt, int mode)
{
    sceVu0FVECTOR vRe;
    sceVu0FVECTOR vOld;
    ADJ_OBJ_WORK * pAe;
    ADJ_OBJ_WORK * pAe2;
    ADJ_OBJ_WORK * pAs;
    ADJ_OBJ_WORK * pAs2;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR vAdjust = {0};
    unsigned int ie;
    unsigned int is;
    unsigned int j;
    int hit_count;
    float dzWx;
    float dxz;
    unsigned char hosei_flag;
    float xoff;
    float zoff;
    float xw;
    float yw;
    float zw;

    hit_count = 0;
    for (ie = 0; ie < pEm->mEntry_num; ie++) {
        pAe = &pEm->mpWork_adr[ie];
        for (is = 0; is < pSt->mEntry_num; is++) {
            pAs = &pSt->mpWork_adr[is];
            if (!pAs->mFlag) {
                return 0;
            }
            sceVu0SubVector(vRe, pAe->mPos, pAs->mPos);
            vRe[3] = 1.0f;
            vRe[1] += (pAe->mSize_org[1] - pAs->mSize_org[1]) / 2.0f;
            Vu0_make_matrix_Y(mat, -pSt->mpParent->mAng_y);
            sceVu0ApplyMatrix(vRe, mat, vRe);
            sceVu0SubVector(vOld, pAe->mOld, pAs->mOld);
            vOld[3] = 1.0f;
            vOld[1] += (pAe->mSize_org[1] - pAs->mSize_org[1]) / 2.0f;
            sceVu0ApplyMatrix(vOld, mat, vOld);
            xw = pAe->mSize_org[0] + pAs->mSize_org[0];
            yw = (pAe->mSize_org[1] + pAs->mSize_org[1]) / 2.0f;
            zw = pAe->mSize_org[0] + pAs->mSize_org[2];
            if (!(pEm->mAttr & 0x100)) {
                yw -= 3.0f;
            }
            if (ABS(vRe[1]) <= yw) {
                if ((ABS(vRe[0]) <= xw && ABS(vRe[2]) <= zw)
                    || (ABS(vRe[0]) <= xw && vRe[2] * vOld[2] <= 0.0f)
                    || (ABS(vRe[2]) <= zw && vRe[0] * vOld[0] <= 0.0f)) {
                    if (!mode) {
                        return 1;
                    }
                    if (mode == 2) {
                        sceVu0ScaleVector(vRe, vRe, -1.0f);
                        vRe[3] = 1.0f;
                        sceVu0ScaleVector(vOld, vOld, -1.0f);
                        vOld[3] = 1.0f;
                    }
                    if (!(ABS(vOld[1]) <= yw - 10.0f) && (pEm->mAttr & 0x100) && !(pSt->mAttr & 0x40)) {
                        if (vOld[1] > vRe[1] || vRe[1] > 0.0f) {
                            vAdjust[1] = yw - vRe[1];
                        } else {
                            vAdjust[1] = -yw - vRe[1];
                        }
                    } else {
                        hosei_flag = 0;
                        if (vOld[2] > zw - 10.0f && vRe[2] < zw) {
                            dzWx = xw * -(vRe[2] - vOld[2]);
                            dxz = vOld[0] * (vRe[2] - zw) - vRe[0] * (vOld[2] - zw);
                            if (-dzWx < dxz && dxz < dzWx) {
                                hosei_flag |= 1;
                                vAdjust[2] = zw - vRe[2];
                            }
                        } else if (vOld[2] < -(zw - 10.0f) && vRe[2] > -zw) {
                            dzWx = xw * (vRe[2] - vOld[2]);
                            dxz = vOld[0] * (vRe[2] + zw) - vRe[0] * (vOld[2] + zw);
                            if (-dzWx < dxz && dxz < dzWx) {
                                hosei_flag |= 2;
                                vAdjust[2] = -zw - vRe[2];
                            }
                        }
                        if (vOld[0] > xw - 10.0f && vRe[0] < xw) {
                            dzWx = zw * -(vRe[0] - vOld[0]);
                            dxz = vOld[2] * (vRe[0] - xw) - vRe[2] * (vOld[0] - xw);
                            if (-dzWx < dxz && dxz < dzWx) {
                                hosei_flag |= 4;
                                vAdjust[0] = xw - vRe[0];
                            }
                        } else if (vOld[0] < -(xw - 10.0f) && vRe[0] > -xw) {
                            dzWx = zw * (vRe[0] - vOld[0]);
                            dxz = vOld[2] * (vRe[0] + xw) - vRe[2] * (vOld[0] + xw);
                            if (-dzWx < dxz && dxz < dzWx) {
                                hosei_flag |= 4;
                                vAdjust[0] = -xw - vRe[0];
                            }
                        }
                        if (!hosei_flag) {
                            if (ABS(vRe[0]) < xw && ABS(vRe[2]) < zw) {
                                if (vRe[0] > 0.0f) {
                                    xoff = xw - vRe[0];
                            } else {
                                    xoff = -xw - vRe[0];
                            }
                                if (vRe[2] > 0.0f) {
                                    zoff = zw - vRe[2];
                            } else {
                                    zoff = -zw - vRe[2];
                            }
                                if (ABS(xoff) < ABS(zoff)) {
                                vAdjust[0] = xoff;
                            } else {
                                vAdjust[2] = zoff;
                            }
                            } else if (ABS(vOld[0]) < xw && ABS(vOld[2]) < zw) {
                                vAdjust[0] = vOld[0] - vRe[0];
                                vAdjust[2] = vOld[2] - vRe[2];
                            }
                        }
                    }
                    sceVu0InversMatrix(mat, mat);
                    sceVu0ApplyMatrix(vAdjust, mat, vAdjust);
                    switch (mode) {
                    case 1:
                        add_pos(pEm->mpParent->mPos, vAdjust);
                        if (pEm->mEntry_num < 2) {
                            add_pos(pAe->mPos, vAdjust);
                        } else {
                            for (j = 0; j < pEm->mEntry_num; j++) {
                                pAe2 = &pEm->mpWork_adr[j];
                                add_pos(pAe2->mPos, vAdjust);
                            }
                        }
                        break;
                    case 2:
                        add_pos(pSt->mpParent->mPos, vAdjust);
                        if (pSt->mEntry_num < 2) {
                            add_pos(pAs->mPos, vAdjust);
                        } else {
                            for (j = 0; j < pSt->mEntry_num; j++) {
                                pAs2 = &pSt->mpWork_adr[j];
                                add_pos(pAs2->mPos, vAdjust);
                            }
                        }
                        break;
                    }
                    pAs->mHit_flag_old = 1;
                    hit_count++;
                }
            }
        }
    }
    return hit_count;
}

#endif
