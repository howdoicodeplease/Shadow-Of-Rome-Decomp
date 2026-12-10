// Recovered from c_pad.cpp: analog_rad_dist_get at 0x12cad0, 564 bytes.
// stick angle and distance with dead zone

// Recovered from c_pad.cpp: classPAD::analog_rad_dist_get at 0x12cad0, 564 bytes.
// classPAD::analog_rad_dist_get: reads the left (lr_flag != 0) or right
// stick of pData, removes the dead zone from pInfo and scales each axis to
// dankai, then returns the stick's angle in *pRad and its distance, capped
// at dankai, in *pDist.

#ifndef RECOVERED_ANALOG_RAD_DIST_GET_CPP
#define RECOVERED_ANALOG_RAD_DIST_GET_CPP

extern "C" float FUN_0011f840(float, float);
extern "C" float sqrtf(float);

struct PAD_DATA {
    unsigned char _pad_0[0x14];
    unsigned char lx;              // +0x14
    unsigned char ly;              // +0x15
    unsigned char rx;              // +0x16
    unsigned char ry;              // +0x17
};

struct PAD_INFO {
    unsigned char _pad_0[4];
    unsigned char free;            // +0x4
};

class classPAD {
public:
    void analog_rad_dist_get(PAD_DATA * pData, PAD_INFO * pInfo, int lr_flag, float * pRad, float * pDist, float dankai);
};

void classPAD::analog_rad_dist_get(PAD_DATA * pData, PAD_INFO * pInfo, int lr_flag, float * pRad, float * pDist, float dankai)
{
    float free_f;
    float fx;
    float fy;
    float dist;
    int x;
    int y;

    if (lr_flag == 0) {
        x = (int)(float)(127 - pData->rx);
        y = (int)(float)(127 - pData->ry);
    } else {
        x = (int)(float)(127 - pData->lx);
        y = (int)(float)(127 - pData->ly);
    }
    free_f = (float)(unsigned int)pInfo->free;
    fx = (float)x;
    if (fx > free_f) {
        fx = dankai * (fx - free_f) / (127.0f - free_f);
    } else if (fx < -free_f) {
        fx = dankai * (fx + free_f) / (128.0f - free_f);
    } else {
        fx = 0.0f;
    }
    fy = (float)y;
    if (fy > free_f) {
        fy = dankai * (fy - free_f) / (127.0f - free_f);
    } else if (fy < -free_f) {
        fy = dankai * (fy + free_f) / (128.0f - free_f);
    } else {
        fy = 0.0f;
    }
    *pRad = FUN_0011f840(fx, fy);
    dist = sqrtf(fx * fx + fy * fy);
    if (dist > dankai) dist = dankai;
    *pDist = dist;
}

#endif
