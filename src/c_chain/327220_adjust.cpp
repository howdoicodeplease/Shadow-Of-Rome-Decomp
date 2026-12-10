// Recovered from c_chain.cpp: adjust at 0x327220, 1228 bytes.
// group2: asm-only -> C; __int128 pointer copy of the {0,0,0,1} template, clamp as (0 > MIN) ? 0 : MIN with 1.0f > r

// Recovered from c_chain.cpp: classCHAIN::adjust at 0x327220, 1228 bytes.
// Runs the adjusters of one chain element: push the element out of the
// boundary capsules (point and line correction), pin it to a joint of the
// model or its parent, or keep it above a floor height, damping its speed
// whenever a correction moved it.

#ifndef RECOVERED_ADJUST_CPP
#define RECOVERED_ADJUST_CPP

#include "include/vu0.h"

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FMATRIX *mpWmat;          // +0x90
};

struct CHAIN_BOUNDARY {
    unsigned char attr;             // +0x00
    unsigned char m1;
    unsigned char jnt1;
    unsigned char jnt2;
    float r;                        // +0x04
    float p1[3];
    float p2[3];
};

struct CHAIN_BOUNDARY_WORK {
    sceVu0FVECTOR p1;               // +0x00
    sceVu0FVECTOR p2;               // +0x10
};

struct CHAIN_INFO {
    unsigned char pad0[6];
    unsigned char boundary_num;     // +0x06
    unsigned char pad7[5];
    CHAIN_BOUNDARY *pBoundary;      // +0x0c
};

struct CHAIN_ELEMENT_WORK {
    sceVu0FVECTOR pos;              // +0x00
    sceVu0FVECTOR spd;              // +0x10
};

struct CHAIN_ADJUSTER {
    unsigned char m0;
    unsigned char m1;
    unsigned char type;             // +0x02
    unsigned char mask;             // +0x03
};

struct CHAIN_ADJUSTER_POINT_CORRECT {
    unsigned char m0;
    unsigned char m1;
    unsigned char type;             // +0x02
    unsigned char mask;             // +0x03
    float r;                        // +0x04
    float damp;                     // +0x08
    float pad;
};

typedef CHAIN_ADJUSTER_POINT_CORRECT CHAIN_ADJUSTER_LINE_CORRECT;

struct CHAIN_ADJUSTER_CONNECT_JOINT {
    unsigned char m0;
    unsigned char m1;
    unsigned char type;             // +0x02
    unsigned char jnt;              // +0x03
    float ofs[3];                   // +0x04
};

struct CHAIN_ADJUSTER_FLOOR_CORRECT {
    unsigned char m0;
    unsigned char m1;
    unsigned char type;             // +0x02
    unsigned char mask;             // +0x03
    float r;                        // +0x04
    float damp;                     // +0x08
    float height;                   // +0x0c
};

struct CHAIN_ELEMENT {
    unsigned char work_no;          // +0x00
    unsigned char adjuster_num;     // +0x01
    unsigned char pad2[0x14 - 2];
    CHAIN_ADJUSTER_POINT_CORRECT adjuster[1]; // +0x14
};

struct CHAIN_GROUP_TBL {
    unsigned char pad0[0x20];
    CHAIN_ELEMENT *pElement[1];     // +0x20
};

class classCHAIN {
public:
    unsigned char _pad_0[8];
    CHAIN_INFO *mpInfo;             // +0x08
    CHAIN_BOUNDARY_WORK *mpBoundary_wk; // +0x0c
    unsigned char _pad_10[0x40 - 0x10];
    CHAIN_ELEMENT_WORK mWork[1];    // +0x40
    void intersect(float *p0, float *p1, float *q0, float *q1, unsigned char flag, float *a, float *b);
    void adjust(classMODEL_BASE *pMod, classMODEL_BASE *pParent_mod, CHAIN_GROUP_TBL *ptbl, unsigned int i);
};

float Vu0_vector_length(float *v);
extern sceVu0FVECTOR DAT_0046b950;    // {0, 0, 0, 1}

void classCHAIN::adjust(classMODEL_BASE *pMod, classMODEL_BASE *pParent_mod, CHAIN_GROUP_TBL *ptbl, unsigned int i)
{
    CHAIN_ELEMENT *pe;
    CHAIN_ELEMENT_WORK *pwk;
    CHAIN_BOUNDARY_WORK *pbd;
    unsigned int k;
    sceVu0FVECTOR pd;
    sceVu0FVECTOR dist;
    sceVu0FVECTOR a;
    sceVu0FVECTOR b;
    sceVu0FVECTOR sub2;
    sceVu0FVECTOR ofs;
    sceVu0FVECTOR sub;
    sceVu0FVECTOR tmp;

    pe = ptbl->pElement[i];
    pbd = mpBoundary_wk;
    pwk = &mWork[pe->work_no];
    for (k = 0; k < pe->adjuster_num; k++) {
        switch (pe->adjuster[k].type) {
        case 1: {
            unsigned int j;
            CHAIN_ADJUSTER_POINT_CORRECT *pa;
            for (j = 0; j < mpInfo->boundary_num; j++) {
                pa = &pe->adjuster[k];
                CHAIN_BOUNDARY *pb = &mpInfo->pBoundary[j];
                float len;
                float r;
                if (!(pa->mask & pb->attr)) continue;
                {
                    sceVu0SubVector(sub, pbd[j].p2, pbd[j].p1);
                    len = sceVu0InnerProduct(sub, sub);
                    if (len < 1e-6f) {
                        sceVu0CopyVector(pd, pbd[j].p1);
                    } else {
                        sceVu0SubVector(tmp, pwk->pos, pbd[j].p1);
                        r = sceVu0InnerProduct(sub, tmp) / len;
                        r = (0.0f > (1.0f > r ? r : 1.0f)) ? 0.0f : (1.0f > r ? r : 1.0f);
                        sceVu0ScaleVector(sub, sub, r);
                        sceVu0AddVector(pd, pbd[j].p1, sub);
                    }
                    sceVu0SubVector(dist, pd, pwk->pos);
                    {
                        float l = Vu0_vector_length(dist);
                        float rr = pb->r + pa->r;
                        if (l < rr) {
                            sceVu0ScaleVector(dist, dist, (rr - l) / l);
                        sceVu0SubVector(pwk->pos, pwk->pos, dist);
                        sceVu0ScaleVector(pwk->spd, pwk->spd, pa->damp);
                        }
                    }
                }
            }
            break;
        }
        case 2: {
            CHAIN_ADJUSTER_LINE_CORRECT *pa = &pe->adjuster[k];
            CHAIN_ELEMENT_WORK *pwk2 = &mWork[ptbl->pElement[i - 1]->work_no];
            unsigned int j;
            for (j = 0; j < mpInfo->boundary_num; j++) {
                CHAIN_BOUNDARY *pb = &mpInfo->pBoundary[j];
                float len;
                float r;
                if (!(pa->mask & pb->attr)) continue;
                intersect(pbd[j].p1, pbd[j].p2, pwk->pos, pwk2->pos, 0, a, b);
                sceVu0SubVector(sub2, a, b);
                len = Vu0_vector_length(sub2);
                r = pb->r + pa->r;
                if (len < r) {
                    sceVu0ScaleVector(sub2, sub2, (r - len) / len);
                    sceVu0SubVector(pwk->pos, pwk->pos, sub2);
                    sceVu0SubVector(pwk2->pos, pwk2->pos, sub2);
                    sceVu0ScaleVector(pwk->spd, pwk->spd, pa->damp);
                }
            }
            break;
        }
        case 3: {
            CHAIN_ADJUSTER_CONNECT_JOINT *pa = (CHAIN_ADJUSTER_CONNECT_JOINT *)&pe->adjuster[k];
            {
                __int128 *pd2 = (__int128 *)ofs;
                __int128 *ps = (__int128 *)&DAT_0046b950;
                *pd2 = *ps;
            }
            ofs[0] = pa->ofs[0];
            ofs[1] = pa->ofs[1];
            ofs[2] = pa->ofs[2];
            if (pa->jnt & 0x80) {
                if (pParent_mod) {
                    sceVu0ApplyMatrix(pwk->pos, pParent_mod->mpWmat[pa->jnt & 0x7f], ofs);
                }
            } else {
                sceVu0ApplyMatrix(pwk->pos, pMod->mpWmat[pa->jnt & 0x7f], ofs);
            }
            break;
        }
        case 4: {
            CHAIN_ADJUSTER_FLOOR_CORRECT *pa = (CHAIN_ADJUSTER_FLOOR_CORRECT *)&pe->adjuster[k];
            float h = pa->height + pa->r;
            if (pwk->pos[1] < h) {
                pwk->pos[1] = h;
                sceVu0ScaleVector(pwk->spd, pwk->spd, pa->damp);
            }
            break;
        }
        }
    }
}

#endif
