// Recovered from c_scr.cpp: clipping at 0x224d40, 288 bytes.
// clipping: distance clip returns 1; unsigned flag local

// Recovered from c_scr.cpp: clipping at 0x224d40, 288 bytes.
// Decides whether model part `no` should be dropped. Nothing is clipped
// while clipping is off. A part with its distance bit set is dropped when
// the camera is farther away than its bounding sphere plus the part's extra
// radius. Otherwise each of the 16 clip groups is checked: an active group
// whose part mask has this part's bit drops it.

#ifndef RECOVERED_CLIPPING_CPP
#define RECOVERED_CLIPPING_CPP

struct CLIP_GROUP {
    unsigned int mMask[4];          // +0x0
    unsigned char mFlag;            // +0x10
    unsigned char _pad_11[0xf];
};

struct PARTS_CLIP_WORK {
    unsigned char mOn;              // +0x0
    unsigned char _pad_1[0xf];
    CLIP_GROUP mGroup[16];          // +0x10
    unsigned int mDist_bit[4];      // +0x210
    float mDist[1];                 // +0x220
};

struct MD_PARTS_WORK {
    unsigned char _pad_0[0x80];
    float *mpSphere;                // +0x80
};

struct CAMERA_WORK {
    float mPos[4];
};

class classSCR {
public:
    unsigned char clipping(PARTS_CLIP_WORK *pClip, MD_PARTS_WORK *pParts, unsigned int no);
};

extern CAMERA_WORK Camera;

unsigned char classSCR::clipping(PARTS_CLIP_WORK *pClip, MD_PARTS_WORK *pParts, unsigned int no)
{
    float f;
    unsigned int j;
    unsigned int check;
    unsigned int bit;
    unsigned int flag;

    if (pClip->mOn == 0) {
        return 0;
    }
    bit = 1 << (no & 0x1f);
    if (pClip->mDist_bit[no >> 5] & bit) {
        float *pSph = pParts->mpSphere;
        f = pClip->mDist[no] + pSph[3];
        if (!((Camera.mPos[0] - pSph[0]) * (Camera.mPos[0] - pSph[0]) +
              (Camera.mPos[1] - pSph[1]) * (Camera.mPos[1] - pSph[1]) +
              (Camera.mPos[2] - pSph[2]) * (Camera.mPos[2] - pSph[2]) <= f * f)) {
            return 1;
        }
    }
    for (j = 0; j < 16; j++) {
        flag = pClip->mGroup[j].mFlag;
        check = ((flag >> 7) & (flag & 1)) | (((~flag >> 7) & 1) & (flag >> 1));
        if (check) {
            if (pClip->mGroup[j].mMask[no >> 5] & bit) {
                return 1;
            }
        }
    }
    return 0;
}

#endif
