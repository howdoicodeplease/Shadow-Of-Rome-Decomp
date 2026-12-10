// Recovered from c_sndsys.cpp: route_se_ctrl at 0x22c5f0, 380 bytes.
// small clean C

// classSNDSYS::route_se_ctrl at 0x22c5f0, 380 bytes. Recovered from c_sndsys.cpp.
// For every active voice channel with a route sound, finds the nearest point
// on the matching route segments to the listener and plays the sound there.

#ifndef RECOVERED_ROUTE_SE_CTRL_CPP
#define RECOVERED_ROUTE_SE_CTRL_CPP

struct RSE_DATA {
    unsigned int mId;        // +0x0
    unsigned char _pad_4[0x10 - 0x4];
    float mPos[4];           // +0x10
    float mPos2[4];          // +0x20
};

struct VCH_MANAGER {
    unsigned char _pad_0[0x10];
    unsigned int mId;        // +0x10
    unsigned int mVch;       // +0x14
    unsigned int mAttr;      // +0x18
    unsigned char _pad_1c[0x40 - 0x1c];
};

class classSNDSYS {
public:
    unsigned char _pad_0[0x2390];
    VCH_MANAGER mVchm[48];   // +0x2390
    unsigned char _pad_2f90[0x3200 - 0x2f90];
    RSE_DATA *mpRse_data;    // +0x3200
    void route_se_ctrl(void);
    void vertical_line_ck(float *, float *, float *, float *);
};

extern float DAT_004c8b40[4];

float Fpu_distance(float *, float *);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classSNDSYS::route_se_ctrl(void)
{
    unsigned int cnt0;
    unsigned int cnt1;
    unsigned int gitr1;
    RSE_DATA *pRse;
    VCH_MANAGER *pVchm;
    float Point[4];
    float Point_ok[4];
    float Dist;
    float Dist_min;

    pVchm = mVchm;
    for (cnt0 = 0; cnt0 < 48; cnt0++, pVchm++) {
        if (pVchm->mAttr & 8) {
            pRse = mpRse_data;
            Dist_min = 10000.0f;
            for (cnt1 = 0; cnt1 < 32; cnt1++, pRse++) {
                gitr1 = pVchm->mId;
                if (pRse->mId == gitr1) {
                    vertical_line_ck(Point, pRse->mPos, pRse->mPos2, DAT_004c8b40);
                    Dist = Fpu_distance(Point, DAT_004c8b40);
                    if (Dist < Dist_min) {
                        Dist_min = Dist;
                        Point_ok[0] = Point[0];
                        Point_ok[1] = Point[1];
                        Point_ok[2] = Point[2];
                    }
                }
            }
            if (Dist_min != 10000.0f) {
                Point_ok[3] = 1.0f;
                se_call(gitr1, pVchm->mVch, Point_ok, 12, 0, 0);
            }
        }
    }
}

#endif
