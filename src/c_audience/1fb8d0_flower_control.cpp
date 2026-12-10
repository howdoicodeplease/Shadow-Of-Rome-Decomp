// Recovered from c_audience.cpp: flower_control at 0x1fb8d0, 740 bytes.
// Fable clean C

#ifndef RECOVERED_FLOWER_CONTROL_CPP
#define RECOVERED_FLOWER_CONTROL_CPP

#include "include/vu0.h"
extern "C" float sqrtf(float);

class classADJ_SCR_MAN;
class classWORK_MAN;

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mPos;             // +0x40
};

class classPLAYER {
public:
    unsigned char _pad_0[0x50];
    classMODEL mModel;              // +0x50
};

class classAUDIENCE {
public:
    unsigned char _pad_0[0xc53];
    unsigned char mFlag;            // +0xc53
    unsigned char _pad_c54[4];
    short mFlower_timer;            // +0xc58
    int flower_control(void);
};

extern classADJ_SCR_MAN *Adjline;
extern classWORK_MAN DAT_004e69e0;
extern float DAT_004232f0[];
extern short DAT_004c8b62;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" unsigned int Set_flower_shower(float *, unsigned short, unsigned short, float, unsigned int, unsigned int, float, unsigned int);

#define SIN(a) DAT_004232f0[(a) & 0xfff]
#define SINA(a) SIN((short)(short)(a))
#define COSA(a) COS((short)(short)(a))
#define COS(a) DAT_004232f0[((a) + 0x400) & 0xfff]

static inline float SinF(short a) { return DAT_004232f0[a & 0xfff]; }
static inline float CosF(short a) { return DAT_004232f0[(a + 0x400) & 0xfff]; }
static inline void dir_pos_set(float *dst, float *src, float r, short ax, int ay)
{
    dst[0] = src[0] + r * SinF(ay) * CosF(ax);
    dst[1] = src[1] + r * SinF(ax);
    dst[2] = src[2] + r * CosF(ay) * CosF(ax);
    dst[3] = 1.0f;
}

static inline void dps2(float *dst, float *src, float r)
{
    dst[0] = src[0] + r * SinF(DAT_004c8b62) * CosF(0);
    dst[2] = src[2] + r * CosF(DAT_004c8b62) * CosF(0);
    dst[1] = src[1] + r * SinF(0);
}
int classAUDIENCE::flower_control(void)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_normal;
    float dist;
    float r;
    classMODEL * pModel;

    mFlower_timer--;
    if (mFlower_timer < 0) mFlower_timer = 0;
    if ((mFlag & 8) && mFlower_timer == 0) {
        pModel = &get_pl_work_adr(&DAT_004e69e0, 0, 0)->mModel;
        sceVu0CopyVector(pos, pModel->mPos);
        pos[1] += 400.0f;
        pos0[0] = pos[0] + -4000.0f * SinF(DAT_004c8b62) * CosF(0);
        pos0[2] = pos[2] + -4000.0f * CosF(DAT_004c8b62) * CosF(0);
        pos0[1] = pos[1] + -4000.0f * SinF(0);
        pos0[3] = 1.0f;
        if (Adj_scr_line_check(Adjline, 269, pos0, pos, is_pos, is_normal) & 0x21) {
            dist = sqrtf((is_pos[0] - pos[0]) * (is_pos[0] - pos[0])
                       + (is_pos[1] - pos[1]) * (is_pos[1] - pos[1])
                       + (is_pos[2] - pos[2]) * (is_pos[2] - pos[2]));
            dps2(is_pos, pos, -1.0f * (300.0f + dist));
            is_pos[3] = 1.0f;
            dist *= 0.01f;
            if (dist > 15.0f) dist = 15.0f;
            else if (dist < 10.0f) dist = 10.0f;
            if (Set_flower_shower(is_pos, 0xfe80, DAT_004c8b62, dist, 48, 1, 0.0f, 32)) {
                mFlower_timer = 60;
            }
        }
    }
    return 0;
}

#endif
