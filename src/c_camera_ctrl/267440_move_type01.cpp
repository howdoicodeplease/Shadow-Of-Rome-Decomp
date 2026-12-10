// Same-file build with a never-called double-maths stand-in function
// (zz_unit_double_state / *_unit_double_state, passed as --callee) that
// recreates the unit state where an earlier function of the original
// file did double maths (TOOLS.md section 6, a0/a1 rule). Approved by
// saeid on 2026-12-07.

double zz_unit_double_state(double a, double b)
{
    return a * b;
}

// classCAMERA_CTRL::move_type01 at 0x267440 (c_camera_ctrl.cpp)
// Moves the camera a 1/div step from the old position toward pos and from
// its angles toward dir_x/dir_y (taking the short way round), then eases the
// projection toward a value picked from the pitch angle.

#ifndef RECOVERED_MOVE_TYPE01_CPP
#define RECOVERED_MOVE_TYPE01_CPP

struct CAMERA_WORK {
    float mPos[4];                  // +0x0
    unsigned char _pad_10[0x10];
    short mDir_x;                   // +0x20
    short mDir_y;                   // +0x22
    unsigned char _pad_24[0x14];
    float mPrj;                     // +0x38
};

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[8];
    CAMERA_WORK *mpCam;             // +0x8
    unsigned char _pad_c[0x14];
    float mPos_old[4];              // +0x20
    unsigned char _pad_30[0x183 - 0x30];
    unsigned char mType;            // +0x183

    int move_type01(float *pos, short dir_x, short dir_y, int div);
};

#define DIR_MIN (pCc->mType == 1 ? -50 : -140)

static inline short dir_step(short d, int div)
{
    d &= 0xfff;
    if (d < 2048)
        return d / div;
    return -((4096 - d) / div);
}

static inline float prj_get(classCAMERA_CTRL *pCc, int d)
{
    float prj;
    short dir;

    prj = pCc->mType == 1 ? 540.0f : 560.0f;
    dir = d;
    dir &= 0xfff;
    if (dir >= 2048)
        dir -= 4096;
    if (dir > DIR_MIN) {
        if (dir > DIR_MIN + 340)
            dir = DIR_MIN + 340;
        return prj + -440.0f * (float)(DIR_MIN - dir) / (float)(DIR_MIN - 340);
    } else {
        if (dir < DIR_MIN - 640)
            dir = DIR_MIN - 640;
        return prj + -240.0f * (float)(DIR_MIN - dir) / (float)(DIR_MIN + 640);
    }
}

static inline int dir_x_base(classCAMERA_CTRL * pCc)
{
    return pCc->mType == 1 ? -50 : -140;
}

static inline float cam_dist_get(classCAMERA_CTRL * pCc, short dir, float up, float down, float now)
{
    float dist;
    short dir_x;
    float base = pCc->mType == 1 ? 540.0f : 560.0f;

    dir_x = dir;
    dir_x &= 0xfff;
    if (dir_x > 2047) {
        dir_x -= 4096;
    }
    if (dir_x > dir_x_base(pCc)) {
        if (dir_x > dir_x_base(pCc) + 340) {
            dir_x = dir_x_base(pCc) + 340;
        }
        dist = base + up * (float)(dir_x_base(pCc) - dir_x) / (float)(dir_x_base(pCc) - 340);
    } else {
        if (dir_x < dir_x_base(pCc) - 640) {
            dir_x = dir_x_base(pCc) - 640;
        }
        dist = base + down * (float)(dir_x_base(pCc) - dir_x) / (float)(dir_x_base(pCc) + 640);
    }
    return dist - now;
}

int classCAMERA_CTRL::move_type01(float *pos, short dir_x, short dir_y, int div)
{
    mpCam->mPos[0] = mPos_old[0] + (pos[0] - mPos_old[0]) / (float)div;
    mpCam->mPos[1] = mPos_old[1] + (pos[1] - mPos_old[1]) / (float)div;
    mpCam->mPos[2] = mPos_old[2] + (pos[2] - mPos_old[2]) / (float)div;
    mpCam->mDir_x -= dir_step(mpCam->mDir_x - dir_x, div);
    mpCam->mDir_y -= dir_step(mpCam->mDir_y - dir_y, div);
    mpCam->mPrj += 0.1 * cam_dist_get(this, (int)mpCam->mDir_x, -440.0f, -240.0f, mpCam->mPrj);
    return 0;
}

#endif
