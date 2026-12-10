// Recovered from c_particle.cpp: draw at 0x3ba060, 328 bytes.
// classPARTICLE::draw: billboard matrix from camera, submit particle packets

#ifndef RECOVERED_DRAW_CPP
#define RECOVERED_DRAW_CPP

#include "include/vu0.h"

struct DMA_SEND {
    unsigned int tag0;
    unsigned int tag1;
    void *pStart;
    void *pEnd;
};

class classSYSTEM {
public:
    void *packet_malloc(unsigned int);
};

class classPRIM_OT {
public:
    void entry(void *, unsigned int);
};

class classDISPLAY_LIST {
public:
    void entry(void *, void *, unsigned int);
};

struct PARTICLE_HEADER {
    PARTICLE_HEADER *pNext;         // +0x0
    unsigned char _pad_4[4];
    unsigned char mFlag;            // +0x8
    unsigned char mPrio;            // +0x9
    unsigned char _pad_a[0x2c - 0xa];
    void *pStart;                   // +0x2c
    void *pEnd;                     // +0x30
    unsigned char _pad_34[4];
    unsigned int mDepth;            // +0x38
};

class classPARTICLE {
public:
    float (*mpMat)[4];              // +0x0
    PARTICLE_HEADER *mpHeader;      // +0x4
    void draw(void);
};

extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f07f0;
extern classDISPLAY_LIST DAT_004ec4f0;
extern float DAT_004d39b0[4][4];

void classPARTICLE::draw(void)
{
    PARTICLE_HEADER *pHeader;
    DMA_SEND *pDma;

    sceVu0UnitMatrix(mpMat);
    mpMat[0][0] = DAT_004d39b0[0][0];
    mpMat[0][1] = DAT_004d39b0[1][0];
    mpMat[0][2] = DAT_004d39b0[2][0];
    mpMat[1][0] = DAT_004d39b0[0][1];
    mpMat[1][1] = DAT_004d39b0[1][1];
    mpMat[1][2] = DAT_004d39b0[2][1];
    mpMat[2][0] = DAT_004d39b0[0][2];
    mpMat[2][1] = DAT_004d39b0[1][2];
    mpMat[2][2] = DAT_004d39b0[2][2];
    for (pHeader = mpHeader; pHeader; pHeader = pHeader->pNext) {
        if (pHeader->mFlag & 0x80) {
            pDma = (DMA_SEND *)DAT_004ea140.packet_malloc(16);
            pDma->tag0 = 0x80000000;
            pDma->tag1 = 0x08080000;
            pDma->pStart = pHeader->pStart;
            pDma->pEnd = pHeader->pEnd;
            DAT_004f07f0.entry(pDma, pHeader->mDepth);
        } else {
            DAT_004ec4f0.entry(pHeader->pStart, pHeader->pEnd, pHeader->mPrio);
        }
    }
}

#endif
