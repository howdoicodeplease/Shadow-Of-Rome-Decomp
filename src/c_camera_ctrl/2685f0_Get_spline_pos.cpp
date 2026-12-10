// Recovered from c_camera_ctrl.cpp: Get_spline_pos at 0x2685f0, 1240 bytes.
// clean C

// Get_spline_pos at 0x2685f0 (camera.cpp)
// Samples a camera path: the edge points (plus one extrapolated point) are
// fed to three integer splines, then eight positions per segment and the
// final edge point are written to pBuf.

#ifndef RECOVERED_GET_SPLINE_POS_CPP
#define RECOVERED_GET_SPLINE_POS_CPP

struct CAMERA_AT_EDGE {
    unsigned char _pad_0[32];
    float pos[4];               // +0x20
    unsigned char _pad_30[16];
};

void Spline_init(int *, int *, unsigned int);
int Spline(int *, int *, int, int);

void Get_spline_pos(CAMERA_AT_EDGE *pEdge, int edge_num, float (*pBuf)[4])
{
    int spl_xyz[3][18];
    int spl_z[3][18];
    int i;
    int j;

    if (edge_num >= 2 && edge_num < 16) {
        for (i = 0; i < edge_num; i++) {
            spl_xyz[0][i] = pEdge[i].pos[0];
            spl_xyz[1][i] = pEdge[i].pos[1];
            spl_xyz[2][i] = pEdge[i].pos[2];
        }
        spl_xyz[0][i] = pEdge[i - 1].pos[0] + (pEdge[i - 1].pos[0] - pEdge[i - 2].pos[0]);
        spl_xyz[1][i] = pEdge[i - 1].pos[1] + (pEdge[i - 1].pos[1] - pEdge[i - 2].pos[1]);
        spl_xyz[2][i] = pEdge[i - 1].pos[2] + (pEdge[i - 1].pos[2] - pEdge[i - 2].pos[2]);
        spl_xyz[0][i + 1] = spl_xyz[0][i];
        spl_xyz[1][i + 1] = spl_xyz[1][i];
        spl_xyz[2][i + 1] = spl_xyz[2][i];
        Spline_init(spl_z[0], spl_xyz[0], edge_num);
        Spline_init(spl_z[1], spl_xyz[1], edge_num);
        Spline_init(spl_z[2], spl_xyz[2], edge_num);
        for (i = 0; i < edge_num - 1; i++) {
            for (j = 0; j < 8; j++) {
                pBuf[i * 8 + j][0] = Spline(spl_z[0], spl_xyz[0], i, j * 256 / 8);
                pBuf[i * 8 + j][1] = Spline(spl_z[1], spl_xyz[1], i, j * 256 / 8);
                pBuf[i * 8 + j][2] = Spline(spl_z[2], spl_xyz[2], i, j * 256 / 8);
                pBuf[i * 8 + j][3] = 1.0f;
            }
        }
        pBuf[i * 8][0] = pEdge[edge_num - 1].pos[0];
        pBuf[i * 8][1] = pEdge[edge_num - 1].pos[1];
        pBuf[i * 8][2] = pEdge[edge_num - 1].pos[2];
        pBuf[i * 8][3] = 1.0f;
    }
}

#endif
