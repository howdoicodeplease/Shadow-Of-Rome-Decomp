// Recovered from c_noise_spot_man.cpp: noise_spot_set at 0x2128d0, 276 bytes.
// group1 clean C

#ifndef RECOVERED_NOISE_SPOT_SET_CPP
#define RECOVERED_NOISE_SPOT_SET_CPP

// Recovered from c_noise_spot_man.cpp: classNOISE_SPOT_MAN::noise_spot_set at 0x2128d0, 276 bytes.
// Adds a noise spot (heard by enemies) of this radius and lifetime at pos,
// appended to the manager's list. Ids below 16 are reserved.

class classHEAP {
public:
    void *malloc(unsigned int, int);
};

extern classHEAP DAT_004bd6c0;

struct NOISE_SPOT_WORK {
    NOISE_SPOT_WORK *mpPrev;        // +0x00
    NOISE_SPOT_WORK *mpNext;        // +0x04
    float mRad;                     // +0x08
    short mTime;                    // +0x0c
    unsigned char mFlag;            // +0x0e
    unsigned char _pad_f;
    float mPos[3];                  // +0x10
    int mUnq_id;                    // +0x1c
};

class classNOISE_SPOT_MAN {
public:
    NOISE_SPOT_WORK *mpTop;         // +0x0
    NOISE_SPOT_WORK *mpEnd;         // +0x4
    NOISE_SPOT_WORK *noise_spot_set(int unq_id, float rad, short time, float *pos, int flag);
    inline NOISE_SPOT_WORK *entry()
    {
        NOISE_SPOT_WORK *pWk = (NOISE_SPOT_WORK *)DAT_004bd6c0.malloc(0x20, 0x10);
        if (pWk != 0) {
            pWk->mpPrev = 0;
            pWk->mpNext = 0;
            if (mpEnd == 0) {
                mpTop = pWk;
            } else {
                mpEnd->mpNext = pWk;
            }
            pWk->mpPrev = mpEnd;
            mpEnd = pWk;
        }
        return pWk;
    }
};

NOISE_SPOT_WORK *classNOISE_SPOT_MAN::noise_spot_set(int unq_id, float rad, short time, float *pos, int flag)
{
    NOISE_SPOT_WORK *pWk;

    if (rad <= 0.0f) {
        return 0;
    }
    if (unq_id < 16) {
        return 0;
    }
    pWk = entry();
    if (pWk == 0) {
        return 0;
    }
    pWk->mUnq_id = unq_id;
    pWk->mRad = rad;
    pWk->mTime = time;
    pWk->mFlag = flag;
    pWk->mPos[0] = pos[0];
    pWk->mPos[1] = pos[1];
    pWk->mPos[2] = pos[2];
    return pWk;
}

#endif
