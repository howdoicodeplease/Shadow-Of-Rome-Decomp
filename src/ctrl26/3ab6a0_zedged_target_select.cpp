// Recovered from ctrl26.cpp: zedged_target_select at 0x3ab6a0, 388 bytes.
// zedged_target_select

#ifndef RECOVERED_ZEDGED_TARGET_SELECT_CPP
#define RECOVERED_ZEDGED_TARGET_SELECT_CPP

class classCHARACTER {
public:
    char pad0[0x15];
    unsigned char mRno1;
    char pad16[0x90 - 0x16];
    float mPos[4];
    char padA0[0x382 - 0xa0];
    short m382;
};

class classEMNPC_CORE {
public:
    char pad0[0x90];
    float mPos[4];
    char padA0[0x514 - 0xa0];
    classCHARACTER *pTgt;
    char pad518[0x9a8 - 0x518];
    unsigned char m9a8;
};

struct CTRL26_FREE {
    classCHARACTER *pTgt[2];
    classEMNPC_CORE *pEm[2];
    int mTgt_area[2];
    int mEm_area[2];
    char pad20[0x2a - 0x20];
    unsigned short m2a;
};

class classCTRL {
public:
    char pad0[0x3a4];
    CTRL26_FREE *mpFree;
};

class classENEMY_PLOT {
public:
    int indicate_area_check(float *, int, int);
};

extern classENEMY_PLOT DAT_00556a10;
float Vu0_distance(float *, float *);

int zedged_target_select(classCTRL *pCtrl)
{
    CTRL26_FREE *pFw;
    classCHARACTER *pTgt;
    classEMNPC_CORE *pEm;
    float tgt_dist;
    int i;

    pFw = pCtrl->mpFree;
    pFw->mTgt_area[1] = 0;
    pFw->mTgt_area[0] = 0;
    pFw->mEm_area[1] = 0;
    pFw->mEm_area[0] = 0;
    for (i = 0; i < 2; i++) {
        pEm = pFw->pEm[i];
        if (!pEm->m9a8 && !pFw->m2a) {
            pEm->pTgt = pFw->pTgt[0];
            pTgt = pFw->pTgt[1];
            if (pTgt->mRno1 != 3 && pTgt->mRno1 != 4 && pTgt->m382) {
                tgt_dist = Vu0_distance(pEm->mPos, pTgt->mPos);
                if (tgt_dist < Vu0_distance(pEm->mPos, pEm->pTgt->mPos))
                    pEm->pTgt = pTgt;
            }
        }
        pFw->mEm_area[i] = DAT_00556a10.indicate_area_check(pEm->mPos, 0, 0);
    }
    pFw->mTgt_area[0] = DAT_00556a10.indicate_area_check(pFw->pTgt[0]->mPos, 0, 0);
    pFw->mTgt_area[1] = DAT_00556a10.indicate_area_check(pFw->pTgt[1]->mPos, 0, 0);
    if (pFw->pEm[0]->pTgt == pFw->pEm[1]->pTgt) {
        if (pFw->pEm[0]->pTgt == pFw->pTgt[0])
            return 1;
        return -1;
    }
    return 0;
}

#endif
