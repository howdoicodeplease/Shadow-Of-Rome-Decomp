// Recovered from c_noise_spot_man.cpp: obstruct_check_sub at 0x212490, 184 bytes.
// from autodraft

// Recovered from c_noise_spot_man.cpp: classNOISE_SPOT_MAN::obstruct_check_sub
// at 0x212490, 184 bytes. Walks the obstruction boxes; each box crossed by
// the line from now_pos to spot_pos takes its share of the starting radius
// away. Returns what is left, or 0 once nothing is left.

#ifndef RECOVERED_OBSTRUCT_CHECK_SUB_CPP
#define RECOVERED_OBSTRUCT_CHECK_SUB_CPP

struct NOISE_OBSTRUCT {
    unsigned char _pad_0[0x10];
    float mSize[4];                 // +0x10
    float mMat[4][4];               // +0x20
    float mRate;                    // +0x60
    unsigned char _pad_64[8];
    NOISE_OBSTRUCT *mpNext;         // +0x6c
};

class classNOISE_SPOT_MAN {
public:
    unsigned char _pad_0[8];
    NOISE_OBSTRUCT *mpObstruct;     // +0x8
    float obstruct_check_sub(float *now_pos, float *spot_pos, float rad);
};

int Cube_cross_check(float (*mat)[4], float *size, float *p0, float *p1, int flag);

float classNOISE_SPOT_MAN::obstruct_check_sub(float *now_pos, float *spot_pos, float rad)
{
    float base = rad;
    NOISE_OBSTRUCT *p;

    for (p = mpObstruct; p != 0; p = p->mpNext) {
        if (Cube_cross_check(p->mMat, p->mSize, now_pos, spot_pos, 0)) {
            rad -= base * p->mRate;
            if (rad <= 0.0f) {
                return 0.0f;
            }
        }
    }
    return rad;
}

#endif
