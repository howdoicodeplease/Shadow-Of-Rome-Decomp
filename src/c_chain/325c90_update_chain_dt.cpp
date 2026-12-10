// Recovered from c_chain.cpp: update_chain_dt at 0x325c90, 2616 bytes.
// classCHAIN::update_chain_dt, clean C (dt variant of update_chain)

// Recovered from c_chain.cpp: update_chain_dt at 0x325c90, 2616 bytes.
// small: clean C

#ifndef RECOVERED_UPDATE_CHAIN_DT_CPP
#define RECOVERED_UPDATE_CHAIN_DT_CPP

#include "include/vu0.h"

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FMATRIX *mpWmat;          // +0x90
};

struct CHAIN_ELEMENT_WORK {
    sceVu0FVECTOR pos;              // +0x00
    sceVu0FVECTOR spd;              // +0x10
};

struct CHAIN_ELEMENT {
    unsigned char work_no;          // +0x00
    unsigned char pad1[3];
    float gravity;                  // +0x04
    float resist;                   // +0x08
    float spring;                   // +0x0c
    float length;                   // +0x10
};

struct CHAIN_GROUP_TBL {
    unsigned char m0;
    unsigned char m1;
    unsigned char type;             // +0x02
    unsigned char element_num;      // +0x03
    float tip_ofs[3];               // +0x04
    unsigned char pad10[0x10];
    CHAIN_ELEMENT *pElement[1];     // +0x20
};

class classCHAIN {
public:
    unsigned char _pad_0[0x10];
    sceVu0FVECTOR mWind;            // +0x10
    unsigned char _pad_20[0x20];
    CHAIN_ELEMENT_WORK mWork[1];    // +0x40
    void adjust(classMODEL_BASE *pMod, classMODEL_BASE *pParent_mod, CHAIN_GROUP_TBL *ptbl, unsigned int i);
    void update_chain_dt(classMODEL_BASE *pMod, classMODEL_BASE *pParent_mod, CHAIN_GROUP_TBL *ptbl, float dt);
};

extern "C" float Vu0_vector_length(float *);
extern "C" float FUN_0011f870(float, float);

void classCHAIN::update_chain_dt(classMODEL_BASE *pMod, classMODEL_BASE *pParent_mod, CHAIN_GROUP_TBL *ptbl, float dt)
{
    sceVu0FVECTOR *tpos = (sceVu0FVECTOR *)0x70000000;
    sceVu0FVECTOR wind;

    sceVu0ScaleVector(wind, mWind, dt);
    switch (ptbl->type) {
    case 4: {
        CHAIN_ELEMENT *pe = ptbl->pElement[0];
        sceVu0FVECTOR at_vec;
        sceVu0FVECTOR spd;
        int i;

        sceVu0CopyVector(mWork[pe->work_no].pos, pMod->mpWmat[pe->work_no][3]);
        for (i = 1; i < ptbl->element_num; i++) {
            CHAIN_ELEMENT *pe = ptbl->pElement[i];
            CHAIN_ELEMENT_WORK *eo = &mWork[pe->work_no];
            CHAIN_ELEMENT_WORK *em = &mWork[ptbl->pElement[i - 1]->work_no];

            sceVu0ScaleVector(eo->spd, eo->spd, FUN_0011f870(pe->resist, dt));
            sceVu0AddVector(eo->spd, eo->spd, wind);
            eo->spd[1] -= pe->gravity * dt;
            {
                sceVu0FVECTOR top_vec = { 0 };
                sceVu0FVECTOR target_pos;
                float distance;

                top_vec[0] = ptbl->tip_ofs[0];
                top_vec[1] = ptbl->tip_ofs[1];
                top_vec[2] = ptbl->tip_ofs[2];
                sceVu0ApplyMatrix(top_vec, pMod->mpWmat[pe->work_no], top_vec);
                Vu0CopyVectorMove(target_pos, mWork[ptbl->pElement[0]->work_no].pos);
                sceVu0AddVector(target_pos, target_pos, top_vec);
                sceVu0SubVector(target_pos, target_pos, eo->pos);
                sceVu0ScaleVector(target_pos, target_pos, pe->spring * dt);
                sceVu0ScaleVector(spd, eo->spd, dt);
                sceVu0AddVector(eo->pos, eo->pos, target_pos);
                sceVu0AddVector(eo->pos, eo->pos, spd);
                adjust(pMod, pParent_mod, ptbl, i);
                sceVu0SubVector(at_vec, em->pos, eo->pos);
                distance = Vu0_vector_length(at_vec);
                sceVu0ScaleVector(at_vec, at_vec, dt * ((distance - pe->length) / distance));
                sceVu0AddVector(eo->pos, eo->pos, at_vec);
            }
        }
        break;
    }
    case 1: {
        CHAIN_ELEMENT *pe = ptbl->pElement[0];
        sceVu0FVECTOR at_vec;
        int i;

        sceVu0CopyVector(mWork[pe->work_no].pos, pMod->mpWmat[pe->work_no][3]);
        for (i = 1; i < ptbl->element_num; i++) {
            CHAIN_ELEMENT *pe = ptbl->pElement[i];
            CHAIN_ELEMENT_WORK *eo = &mWork[pe->work_no];
            CHAIN_ELEMENT_WORK *em = &mWork[ptbl->pElement[i - 1]->work_no];
            float dist;

            dt = 0.2f;
            sceVu0ScaleVector(eo->spd, eo->spd, FUN_0011f870(pe->resist, dt));
            sceVu0AddVector(eo->spd, eo->spd, wind);
            eo->spd[1] -= pe->gravity * dt;
            sceVu0SubVector(at_vec, em->pos, eo->pos);
            dist = Vu0_vector_length(at_vec);
            if (dist > pe->length) {
                sceVu0ScaleVector(at_vec, at_vec, dt * (pe->spring * ((dist - pe->length) / dist)));
                sceVu0AddVector(eo->spd, eo->spd, at_vec);
            }
            sceVu0FVECTOR spd;
            sceVu0ScaleVector(spd, eo->spd, dt);
            sceVu0AddVector(eo->pos, eo->pos, spd);
            adjust(pMod, pParent_mod, ptbl, i);
            sceVu0SubVector(at_vec, em->pos, eo->pos);
            dist = Vu0_vector_length(at_vec);
            sceVu0ScaleVector(at_vec, at_vec, (dist - pe->length) / dist);
            sceVu0AddVector(eo->pos, eo->pos, at_vec);
            sceVu0ScaleVector(at_vec, at_vec, pe->spring * dt);
            sceVu0AddVector(eo->spd, eo->spd, at_vec);
        }
        break;
    }
    case 2: {
        int i;

        for (i = 0; i < ptbl->element_num; i++) {
            Vu0CopyVectorMove(tpos[i], mWork[ptbl->pElement[i]->work_no].pos);
        }
        for (int i = 0; i < ptbl->element_num; i++) {
            CHAIN_ELEMENT *pe = ptbl->pElement[i];
            CHAIN_ELEMENT_WORK *pwk = &mWork[pe->work_no];

            sceVu0ScaleVector(pwk->spd, pwk->spd, FUN_0011f870(pe->resist, dt));
            sceVu0AddVector(pwk->spd, pwk->spd, wind);
            pwk->spd[1] -= pe->gravity * dt;
            if (i != 0) {
                sceVu0FVECTOR at_vec;
                float distance;

                sceVu0SubVector(at_vec, tpos[i - 1], tpos[i]);
                distance = Vu0_vector_length(at_vec);
                if (distance > pe->length) {
                    sceVu0FVECTOR temp;
                    float s;

                    s = (distance - pe->length) / distance;
                    sceVu0ScaleVector(temp, at_vec, s * pe->spring);
                    sceVu0AddVector(pwk->spd, pwk->spd, temp);
                    sceVu0ScaleVector(temp, at_vec, 0.5f * s);
                    sceVu0AddVector(pwk->pos, pwk->pos, temp);
                }
            }
            if (i < ptbl->element_num - 1) {
                sceVu0FVECTOR at_vec;
                float distance;

                sceVu0SubVector(at_vec, tpos[i + 1], tpos[i]);
                distance = Vu0_vector_length(at_vec);
                if (distance > pe->length) {
                    sceVu0FVECTOR temp;
                    float s;

                    s = (distance - pe->length) / distance;
                    sceVu0ScaleVector(temp, at_vec, s * pe->spring);
                    sceVu0AddVector(pwk->spd, pwk->spd, temp);
                    sceVu0ScaleVector(temp, at_vec, 0.5f * s);
                    sceVu0AddVector(pwk->pos, pwk->pos, temp);
                }
            }
            sceVu0FVECTOR spd;
            sceVu0ScaleVector(spd, pwk->spd, dt);
            sceVu0AddVector(pwk->pos, pwk->pos, spd);
            adjust(pMod, pParent_mod, ptbl, i);
        }
        break;
    }
    case 3: {
        int i;

        for (i = 0; i < ptbl->element_num; i++) {
            Vu0CopyVectorMove(tpos[i], mWork[ptbl->pElement[i]->work_no].pos);
        }
        for (int i = 0; i < ptbl->element_num; i++) {
            CHAIN_ELEMENT *pe = ptbl->pElement[i];
            CHAIN_ELEMENT_WORK *pwk = &mWork[pe->work_no];
            sceVu0FVECTOR at_vec;

            sceVu0ScaleVector(pwk->spd, pwk->spd, FUN_0011f870(pe->resist, dt));
            sceVu0AddVector(pwk->spd, pwk->spd, wind);
            pwk->spd[1] -= pe->gravity * dt;
            if (i != 0) {
                float distance;

                sceVu0SubVector(at_vec, tpos[i - 1], tpos[i]);
                distance = Vu0_vector_length(at_vec);
                sceVu0ScaleVector(at_vec, at_vec, pe->spring * ((distance - pe->length) / distance));
                sceVu0AddVector(pwk->spd, pwk->spd, at_vec);
            }
            if (i < ptbl->element_num - 1) {
                float distance;

                sceVu0SubVector(at_vec, tpos[i + 1], tpos[i]);
                distance = Vu0_vector_length(at_vec);
                sceVu0ScaleVector(at_vec, at_vec, pe->spring * ((distance - ptbl->pElement[i + 1]->length) / distance));
                sceVu0AddVector(pwk->spd, pwk->spd, at_vec);
            }
            sceVu0FVECTOR spd;
            sceVu0ScaleVector(spd, pwk->spd, dt);
            sceVu0AddVector(pwk->pos, pwk->pos, spd);
            adjust(pMod, pParent_mod, ptbl, i);
            if (i > 0 && i < ptbl->element_num - 1) {
                sceVu0FVECTOR t1;
                sceVu0FVECTOR t2;

                sceVu0SubVector(t1, tpos[i - 1], tpos[i]);
                sceVu0SubVector(t2, tpos[i + 1], tpos[i]);
                sceVu0AddVector(at_vec, t1, t2);
                sceVu0ScaleVector(at_vec, at_vec, 0.5f);
            } else if (i != 0) {
                sceVu0SubVector(at_vec, tpos[i - 1], tpos[i]);
            } else {
                sceVu0SubVector(at_vec, tpos[i + 1], tpos[i]);
            }
            {
                float distance = Vu0_vector_length(at_vec);

                if (distance > pe->length) {
                    sceVu0ScaleVector(at_vec, at_vec, (distance - pe->length) / distance);
                    sceVu0AddVector(pwk->pos, pwk->pos, at_vec);
                    sceVu0ScaleVector(at_vec, at_vec, pe->spring * dt);
                    sceVu0AddVector(pwk->spd, pwk->spd, at_vec);
                }
            }
        }
        break;
    }
    }
}

#endif
