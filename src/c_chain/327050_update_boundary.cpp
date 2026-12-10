// Recovered from c_chain.cpp: update_boundary at 0x327050, 456 bytes.
// small clean C

// classCHAIN::update_boundary at 0x327050, 456 bytes. Recovered from chain.cpp.
// For each boundary entry, picks the model (parent when bit 0x80 of the
// flags is set), transforms the two local points by the joint matrices and
// adds the joint positions, writing both world points into the work entry.

#ifndef RECOVERED_UPDATE_BOUNDARY_CPP
#define RECOVERED_UPDATE_BOUNDARY_CPP

#include "include/vu0.h"

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FMATRIX *mpWmat; // +0x90
};

struct CHAIN_BOUNDARY {
    unsigned char attr;
    unsigned char m1;
    unsigned char jnt1;
    unsigned char jnt2;
    unsigned char pad4[4];
    float p1[3];
    float p2[3];
};

struct CHAIN_BOUNDARY_WORK {
    sceVu0FVECTOR p1;
    sceVu0FVECTOR p2;
};

struct CHAIN_INFO {
    unsigned char pad0[6];
    unsigned char boundary_num;
};

class classCHAIN {
public:
    unsigned char _pad_0[8];
    CHAIN_INFO *mpInfo; // +0x8
    void update_boundary(classMODEL_BASE *pMod, classMODEL_BASE *pParent_mod,
                         CHAIN_BOUNDARY *boundary, CHAIN_BOUNDARY_WORK *pWk);
};

void classCHAIN::update_boundary(classMODEL_BASE *pMod,
                                 classMODEL_BASE *pParent_mod,
                                 CHAIN_BOUNDARY *boundary,
                                 CHAIN_BOUNDARY_WORK *pWk)
{
    unsigned int i;
    classMODEL_BASE *pM;
    for (i = 0; i < mpInfo->boundary_num; i++) {
        pM = (boundary[i].attr & 0x80) ? pParent_mod : pMod;
        if (pM) {
            sceVu0FVECTOR o1 = {0};
            o1[0] = boundary[i].p1[0];
            o1[1] = boundary[i].p1[1];
            o1[2] = boundary[i].p1[2];
            sceVu0FVECTOR o2 = {0};
            o2[0] = boundary[i].p2[0];
            o2[1] = boundary[i].p2[1];
            o2[2] = boundary[i].p2[2];
            sceVu0ApplyMatrix(pWk[i].p1, pM->mpWmat[boundary[i].jnt1], o1);
            sceVu0ApplyMatrix(pWk[i].p2, pM->mpWmat[boundary[i].jnt1], o2);
            sceVu0AddVector(pWk[i].p1, pWk[i].p1, pM->mpWmat[boundary[i].jnt1][3]);
            sceVu0AddVector(pWk[i].p2, pWk[i].p2, pM->mpWmat[boundary[i].jnt2][3]);
        }
    }
}

#endif
