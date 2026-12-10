// ctrl26_move_main at 0x3ab830, 404 bytes.

#ifndef RECOVERED_CTRL26_MOVE_MAIN_CPP
#define RECOVERED_CTRL26_MOVE_MAIN_CPP

class classCHARACTER;

struct EM31_FREE {
    unsigned char _pad_0[0xa];
    unsigned char mArea;                // +0x0a
    unsigned char _pad_b;
    unsigned char mCombo;               // +0x0c
    unsigned char _pad_d[0x4e - 0xd];
    unsigned char m4e;                  // +0x4e
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x382];
    short mLife;                        // +0x382
    unsigned char _pad_384[0x9a0 - 0x384];
    EM31_FREE mFree;                    // +0x9a0
};

struct CTRL26_FREE {
    classCHARACTER *pTgt[2];
    classEMNPC_CORE *pEm[2];            // +0x08
    int mTgt_area[2];                   // +0x10
    int mEm_area[2];                    // +0x18
    short mTarget;                      // +0x20
    unsigned short m22;                 // +0x22
    char pad24[0x2a - 0x24];
    unsigned short m2a;                 // +0x2a
};

class classCTRL {
public:
    char pad0[0x3a4];
    CTRL26_FREE *mpFree;                // +0x3a4
};

int zedged_target_select(classCTRL *pCtrl);
class EM31_FREE_T {
public:
    char padD[0xd];
    unsigned char m0d;
    unsigned char m0e;
    unsigned char m0f;
};

class CTRL26_FREE_T {
public:
    char pad8[8];
    unsigned int m8;
    unsigned int m0c;
    char pad22[0x22 - 0x10];
    unsigned short m22;
    short m24;
    short m26;
    unsigned char m28;
    unsigned char m29;
    char pad2d[0x2d - 0x2a];
    unsigned char m2d;
};


static void zedged_timer_control(classCTRL *pCtrl, unsigned char flag)
{
    CTRL26_FREE_T *pFw =
        (CTRL26_FREE_T *)*(unsigned int *)((char *)pCtrl + 0x3a4);
    EM31_FREE_T *pZed_free = (EM31_FREE_T *)(pFw->m8 + 0x9a0);
    EM31_FREE_T *pGed_free = (EM31_FREE_T *)(pFw->m0c + 0x9a0);
    if (flag == 3) {
        if (pFw->m2d != 3) {
            pFw->m29 = 1;
            pFw->m28 = pFw->m24 = 0;
            pGed_free->m0e = 1;
            pZed_free->m0e = 1;
            unsigned int rng = *(unsigned int *)0x4ec270;
            rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
            *(unsigned int *)0x4ec270 = rng;
            pZed_free->m0f = (unsigned char)(rng & 1);
            rng = *(unsigned int *)0x4ec270;
            rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
            *(unsigned int *)0x4ec270 = rng;
            pGed_free->m0f = (unsigned char)(rng & 1);
        }
    }
    else if (flag == 0) {
        if (pFw->m2d != 0) {
            pFw->m28 = 1;
            pFw->m29 = pFw->m26 = 0;
            pGed_free->m0e = 0;
            pZed_free->m0e = 0;
        }
    }
    pFw->m2d = flag;
    if (pFw->m28 != 0 && pFw->m24 < 720)
        pFw->m24++;
    if (pFw->m29 != 0 && pFw->m26 < 1080)
        pFw->m26++;
    if (pFw->m22 != 0) {
        pFw->m22--;
    }
    else if (pZed_free->m0d != 0 && pGed_free->m0d != 0) {
        pFw->m22 = 480;
    }
}

int camera_control_end_check(classCTRL *, classEMNPC_CORE *, classEMNPC_CORE *);
void zed_ged_camera_control(classCTRL *pCtrl, classEMNPC_CORE *pZed, classEMNPC_CORE *pGed);

extern void (*zedged_area_think_tbl[8])(classCTRL *, classEMNPC_CORE *, classEMNPC_CORE *);

void ctrl26_move_main(classCTRL *pCtrl)
{
    CTRL26_FREE *pFw;
    EM31_FREE *pZed_free;
    EM31_FREE *pGed_free;
    unsigned char flag;

    pFw = pCtrl->mpFree;
    pZed_free = &pFw->pEm[0]->mFree;
    pGed_free = &pFw->pEm[1]->mFree;
    pFw->mTarget = zedged_target_select(pCtrl);
    if (pFw->pEm[0]->mLife < 0 || pFw->pEm[1]->mLife < 0) {
        pFw->m2a = pZed_free->mCombo = pGed_free->mCombo = 0;
        camera_control_end_check(pCtrl, pFw->pEm[0], pFw->pEm[1]);
        return;
    }
    if (!pZed_free->mCombo || !pGed_free->mCombo) {
        pFw->m2a = pZed_free->mCombo = pGed_free->mCombo = 0;
    }
    if (pZed_free->m4e || pGed_free->m4e) {
        pFw->m2a = pZed_free->mCombo = pGed_free->mCombo = 0;
        camera_control_end_check(pCtrl, pFw->pEm[0], pFw->pEm[1]);
        return;
    }
    flag = (pZed_free->mArea << 1) | pGed_free->mArea;
    zedged_timer_control(pCtrl, flag);
    if (!pFw->m22 && !pFw->m2a)
        zedged_area_think_tbl[(unsigned short)(pFw->mTgt_area[0] ? flag : (flag | 4))](pCtrl, pFw->pEm[0], pFw->pEm[1]);
    zed_ged_camera_control(pCtrl, pFw->pEm[0], pFw->pEm[1]);
}

#endif
