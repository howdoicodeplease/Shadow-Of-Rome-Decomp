// Recovered from c_scr.cpp: box_check at 0x224bb0, 392 bytes.
// big10 clean C

// Recovered from c_scr.cpp: classSCR::box_check at 0x224bb0.
// Is pos inside the clip box (centre, size in 100-unit steps)? A box with
// no height only checks x and z.

#ifndef RECOVERED_BOX_CHECK_CPP
#define RECOVERED_BOX_CHECK_CPP

struct MD_SCR_CLIP_BOX {
    unsigned char _pad_0[0x11];
    unsigned char mSize_x;          // +0x11
    unsigned char mSize_y;          // +0x12
    unsigned char mSize_z;          // +0x13
    float mPos[3];                  // +0x14
};

class classSCR {
public:
    unsigned char box_check(MD_SCR_CLIP_BOX *pCb, float *pos);
};

unsigned char classSCR::box_check(MD_SCR_CLIP_BOX *pCb, float *pos)
{
    float x0, x1, y0, z0, y1, z1;

    x0 = pCb->mPos[0] - 50.0f * pCb->mSize_x;
    y0 = pCb->mPos[1] - 50.0f * pCb->mSize_y;
    z0 = pCb->mPos[2] - 50.0f * pCb->mSize_z;
    x1 = pCb->mPos[0] + 50.0f * pCb->mSize_x;
    y1 = pCb->mPos[1] + 50.0f * pCb->mSize_y;
    z1 = pCb->mPos[2] + 50.0f * pCb->mSize_z;
    if (pCb->mSize_y) {
        if (pos[0] >= x0 && pos[0] <= x1 && pos[1] >= y0 && pos[1] <= y1 && pos[2] >= z0 && pos[2] <= z1) {
            return 1;
        }
        return 0;
    }
    if (pos[0] >= x0 && pos[0] <= x1 && pos[2] >= z0 && pos[2] <= z1) {
        return 1;
    }
    return 0;
}

#endif
