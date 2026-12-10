// Recovered from c_camera.cpp: make_view_mat at 0x146aa0, 1260 bytes.
// Fable clean C

#ifndef RECOVERED_MAKE_VIEW_MAT_CPP
#define RECOVERED_MAKE_VIEW_MAT_CPP

// Recovered from c_camera.cpp: classCAMERA::make_view_mat at 0x1465b0, 1260 bytes.

#ifndef RECOVERED_MAKE_VIEW_MATF_CPP
#define RECOVERED_MAKE_VIEW_MATF_CPP

#include "include/vu0.h"

struct FMATRIX {
    float m[4][4];
};

class GLOBAL_MATRIX {
public:
    FMATRIX prj;        // +0x000
    FMATRIX vs2;        // +0x040
    FMATRIX ws;         // +0x080
    FMATRIX ws2;        // +0x0c0
    FMATRIX wv;         // +0x100
    FMATRIX pad140;     // +0x140
    FMATRIX pad180;     // +0x180
    FMATRIX vs;         // +0x1c0
    FMATRIX wclip;      // +0x200
    FMATRIX pad240;     // +0x240
    FMATRIX prj2;       // +0x280
};

extern GLOBAL_MATRIX DAT_004d38b0;
extern float DAT_004e4820;
extern float DAT_004e4824;
extern unsigned char DAT_004ea14a;
extern unsigned int DAT_004ea168;

extern "C" void sceVu0CameraMatrix(float (*m)[4], float *p, float *zd, float *yd);
extern "C" void sceVu0ViewScreenMatrix(float (*m)[4], float scrz, float ax, float ay, float cx, float cy,
                                       float zmin, float zmax, float nearz, float farz);
void Vu0_make_matrix_Y(float (*m)[4], short angle);
void MakeQuaternion(float *q, float *v, short angle);
void QuaternionToMatrix(void *m, float *q);

inline void RotVectorY(float *out, float *in, short angle)
{
    float matrix[4][4];

    Vu0_make_matrix_Y(matrix, angle);
    sceVu0ApplyMatrix(out, matrix, in);
}

inline void set_ofs(float *yd, int angle)
{
    yd[0] = 0.0f;
    yd[1] = 0.0f;
    yd[2] = DAT_004ea14a ? -2.5f : 2.5f;
    yd[3] = 1.0f;
    RotVectorY(yd, yd, angle);
}

inline void make_prj(float (*m)[4], float nearz, float farz, float w, float h)
{
    sceVu0UnitMatrix(m);
    m[0][0] = 2.0f * nearz / (w + w);
    m[1][1] = 2.0f * nearz / (h + h);
    m[2][2] = (farz + nearz) / (farz - nearz);
    m[3][2] = -2.0f * (farz * nearz) / (farz - nearz);
    m[2][3] = 1.0f;
    m[3][3] = 0.0f;
}

class classCAMERA {
public:
    float pos[4];           // +0x00
    float pos2[4];          // +0x10
    unsigned short rot_x;   // +0x20
    unsigned short rot_y;   // +0x22
    unsigned short rot_z;   // +0x24
    short mode;             // +0x26
    unsigned char pad28[8];
    float roll;             // +0x30
    unsigned char pad34[8];
    float scrz;             // +0x3c
    float yd[4];            // +0x40
    float zd[4];            // +0x50
    float farz;             // +0x60

    void make_view_mat();
};

void classCAMERA::make_view_mat()
{
    GLOBAL_MATRIX *pGm;
    float mat[4][4];
    float ofsPos[4];
    float qut[4];
    float yd[4];
    float prj;
    float gsx;
    float gsy;
    float clipw;
    float cliph;
    float nearz;
    float farz;
    float scrz;
    float zmax;
    float zmin;
    float clipw2;
    float cliph2;
    float gsx2;
    float gsy2;
    float cam_l[4];
    float cam_r[4];
    float cam_u[4];
    float cam_d[4];
    float view_clip_mat[4][4];

    pGm = &DAT_004d38b0;
    if (DAT_004ea168 & 0x400000) {
        set_ofs(yd, (rot_y - 1024) & 0xfff);
        sceVu0AddVector(pos, pos, yd);
    }
    if (mode == 3) {
        sceVu0CameraMatrix(pGm->wv.m, pos, this->zd, this->yd);
    } else {
        MakeQuaternion(qut, this->zd, rot_z);
        QuaternionToMatrix(mat, qut);
        sceVu0ApplyMatrix(ofsPos, mat, this->yd);
        sceVu0CameraMatrix(pGm->wv.m, pos, this->zd, ofsPos);
    }
    if (DAT_004ea168 & 0x400000) {
        sceVu0SubVector(pos, pos, yd);
    }

    prj = this->scrz;
    this->farz = DAT_004e4824;
    cliph2 = DAT_004e4820;
    sceVu0ViewScreenMatrix(pGm->vs.m, prj, 0.8f, 0.46666667f, 2048.0f, 2048.0f, 1.0f, 16770000.0f,
                           cliph2, this->farz);
    sceVu0MulMatrix(pGm->ws.m, pGm->vs.m, pGm->wv.m);
    sceVu0CopyMatrix(pGm->ws2.m, pGm->vs.m);
    pGm->ws2.m[2][0] = 256.0f;
    pGm->ws2.m[2][1] = 112.0f;
    sceVu0MulMatrix(pGm->ws2.m, pGm->ws2.m, pGm->wv.m);

    nearz = DAT_004e4820;
    farz = DAT_004e4824;
    zmin = 1.0f;
    zmax = 16770000.0f;
    scrz = 2000.0f;
    gsx = nearz * scrz / prj;
    gsy = nearz * scrz / prj;
    make_prj(pGm->prj.m, nearz, farz, gsx, gsy);
    sceVu0MulMatrix(pGm->prj.m, pGm->prj.m, pGm->wv.m);

    clipw = 256.0f;
    cliph = 112.0f;
    gsx2 = nearz * clipw / prj;
    gsy2 = nearz * cliph / prj;
    make_prj(pGm->prj2.m, nearz, farz, gsx2, gsy2);
    sceVu0MulMatrix(pGm->prj2.m, pGm->prj2.m, pGm->wv.m);

    sceVu0UnitMatrix(pGm->vs2.m);
    pGm->vs2.m[0][0] = 0.8f * prj * gsx / nearz;
    pGm->vs2.m[1][1] = 0.46666667f * prj * gsx / nearz;
    pGm->vs2.m[2][2] = (-zmax + zmin) / 2.0f;
    pGm->vs2.m[3][2] = (zmax + zmin) / 2.0f;
    pGm->vs2.m[3][0] = 2048.0f;
    pGm->vs2.m[3][1] = 2048.0f;
    pGm->vs2.m[3][3] = 1.0f;

    sceVu0UnitMatrix(view_clip_mat);
    cam_d[0] = prj;
    cam_d[1] = 0.0f;
    cam_d[2] = -320.0f;
    cam_d[3] = 1.0f;
    sceVu0Normalize(cam_l, cam_d);
    cam_d[0] = -prj;
    sceVu0Normalize(cam_r, cam_d);
    cam_d[0] = 0.0f;
    cam_d[1] = prj;
    cam_d[2] = -240.0f;
    sceVu0Normalize(cam_u, cam_d);
    cam_d[1] = -prj;
    sceVu0Normalize(cam_d, cam_d);
    view_clip_mat[1][1] = 0.0f;
    view_clip_mat[3][3] = 0.0f;
    view_clip_mat[0][0] = cam_l[0];
    view_clip_mat[2][0] = cam_l[2];
    view_clip_mat[0][1] = cam_r[0];
    view_clip_mat[2][1] = cam_r[2];
    view_clip_mat[1][2] = cam_u[1];
    view_clip_mat[2][2] = cam_u[2];
    view_clip_mat[1][3] = cam_d[1];
    view_clip_mat[2][3] = cam_d[2];
    sceVu0MulMatrix(pGm->wclip.m, view_clip_mat, pGm->wv.m);
}

#endif

#endif
