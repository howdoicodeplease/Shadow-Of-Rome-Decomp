// Recovered from em43.cpp: em43_pos_ck at 0x368470, 1072 bytes.
// em43_pos_ck

#ifndef RECOVERED_EM43_POS_CK_CPP
#define RECOVERED_EM43_POS_CK_CPP

#include "include/vu0.h"

class classEMNPC_CORE {
public:
    unsigned char pad0[0x90];
    sceVu0FVECTOR mPos;
};

struct EM43_FREE {
    sceVu0FVECTOR target;
    classEMNPC_CORE *pParent;
    unsigned char pad1[0x18 - 0x14];
    float dist;
    unsigned char pad2[0x20 - 0x1c];
    float spd;
    unsigned char pad2a[0x2c - 0x24];
    float radius;
    short dir;
    unsigned char pad2b[0x42 - 0x32];
    unsigned char wait;
    unsigned char pad2c[0x4c - 0x43];
    short tgt_dir;
    unsigned char pad3[0x60 - 0x4e];
};

class classEMNPC_EX {
public:
    unsigned char pad0[0x90];
    sceVu0FVECTOR mPos;
    unsigned char pad0d[0xb2 - 0xa0];
    short mDir_y;
    unsigned char pad1[0x9a0 - 0xb4];
    signed char mEmnpc_free[96];
};

extern float DAT_004232f0[];
extern int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)
inline float SIN(int a) { return DAT_004232f0[a & 0xfff]; }
inline float COS(int a) { return DAT_004232f0[(a + 1024) & 0xfff]; }

extern "C" float sqrtf(float);
extern "C" float FUN_0011f840(float, float);
extern "C" int Dir_ck(short, short, short);

unsigned char em43_pos_ck(classEMNPC_EX *pEm, unsigned char type)
{
    classEMNPC_CORE *pParent;
    EM43_FREE *pFree = (EM43_FREE *)pEm->mEmnpc_free;
    short tgt_dir;

    if (pFree->wait) {
        pFree->wait--;
        return 0;
    }
    pParent = pFree->pParent;
    if (pParent == 0) return 0;
    pFree->dir += (short)((unsigned int)RAND_STEP() % 20 + 20);
    switch (type) {
    case 0:
        pFree->dir &= 0xfff;
        pFree->target[0] = pParent->mPos[0] + pFree->radius * SIN(pFree->dir);
        pFree->target[2] = pParent->mPos[2] + pFree->radius * COS(pFree->dir);
        pFree->dist = sqrtf((pEm->mPos[2] - pFree->target[2]) * (pEm->mPos[2] - pFree->target[2])
                          + (pEm->mPos[0] - pFree->target[0]) * (pEm->mPos[0] - pFree->target[0]));
        tgt_dir = (short)(FUN_0011f840(pFree->target[0] - pEm->mPos[0], pFree->target[2] - pEm->mPos[2]) * 651.8986f);
        pFree->tgt_dir = tgt_dir & 0xfff;
        if (pFree->dist < 150.0f) {
            pFree->spd = -1.0f;
            pFree->dir += 767;
            pFree->dir &= 0xfff;
        } else if (pFree->dist < 600.0f) {
            if (Dir_ck(pEm->mDir_y, pFree->tgt_dir, 768)) {
                if (pFree->spd < 2.0f) pFree->spd += 0.1f;
            } else {
                if (pFree->spd > 0.0f) pFree->spd -= 0.1f;
                else pFree->spd = 0.0f;
            }
        }
        if (!(sqrtf((pEm->mPos[0] - pParent->mPos[0]) * (pEm->mPos[0] - pParent->mPos[0])
                  + (pEm->mPos[2] - pParent->mPos[2]) * (pEm->mPos[2] - pParent->mPos[2])) <= 1300.0f))
            return 1;
        break;
    case 1:
        tgt_dir = (short)(FUN_0011f840(pFree->target[0] - pEm->mPos[0], pFree->target[2] - pEm->mPos[2]) * 651.8986f);
        pFree->tgt_dir = tgt_dir & 0xfff;
        sceVu0CopyVector(pFree->target, pParent->mPos);
        pFree->dist = sqrtf((pFree->target[0] - pEm->mPos[0]) * (pFree->target[0] - pEm->mPos[0])
                          + (pFree->target[2] - pEm->mPos[2]) * (pFree->target[2] - pEm->mPos[2]));
        if (pFree->dist < 1000.0f) return 1;
        if (pFree->spd > 0.0f) pFree->spd -= 0.1f;
        else pFree->spd = 0.0f;
        break;
    }
    {
        short dir = pEm->mDir_y;
        float spd = pFree->spd;
        pEm->mPos[0] += spd * SIN(dir);
        pEm->mPos[2] += spd * COS(dir);
    }
    return 0;
}

#endif
