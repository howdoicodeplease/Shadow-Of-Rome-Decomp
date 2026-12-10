// Recovered from em06.cpp: em2f_normal_run at 0x2b4ef0, 2428 bytes.
// em2f normal run; rand_sel inline hoists old-value load; {0} 16-byte local in weapon change inline

// em2f_normal_run at 0x2b4ef0, 2428 bytes.

#ifndef RECOVERED_EM2F_NORMAL_RUN_CPP
#define RECOVERED_EM2F_NORMAL_RUN_CPP

#include "include/vu0.h"

class classWEAPON;

class classCHARACTER {
public:
    classWEAPON *weapon_equip(int wep_id, int type, int kind, int parent_no, float (*pos)[4], int life);
};

struct CTRL01_FREE {
    unsigned char _pad_0[0x20];
    float m20;                      // +0x20
    unsigned char _pad_24[0x2c - 0x24];
    signed char m2c;                // +0x2c
    unsigned char _pad_2d[0x5b - 0x2d];
    unsigned char m5b;              // +0x5b
    unsigned char _pad_5c[0x68 - 0x5c];
    float m68;                      // +0x68
    unsigned char _pad_6c[0x71 - 0x6c];
    unsigned char m71;              // +0x71
};

class classCTRL {
public:
    unsigned char _pad_0[0x248];
    float m248;                     // +0x248
    unsigned char _pad_24c[0x3a4 - 0x24c];
    CTRL01_FREE *m3a4;              // +0x3a4
};

struct EM06_FREE {
    classCTRL *m0;                  // +0x0
    unsigned char _pad_4[0xc];
    float m10;                      // +0x10
    unsigned char _pad_14[2];
    short m16;                      // +0x16
    classWEAPON *m18;               // +0x18
    unsigned short m1c;             // +0x1c
    unsigned short m1e;             // +0x1e
    unsigned short m20;             // +0x20
    unsigned char m22;              // +0x22
    unsigned char m23;              // +0x23
    unsigned char m24;              // +0x24
    unsigned char m25;              // +0x25
};

struct CTRL_WORK {
    unsigned char _pad_0[0x630];
    unsigned char m630;
    unsigned char m631;
    unsigned char m632;
    unsigned char m633;
    unsigned char _pad_634[0x698 - 0x634];
    signed char m698;
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x270 - 0xa0];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x738 - 0x272];
    unsigned char mEmnpc_rno0;      // +0x738
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char mEmnpc_rno2;      // +0x73a
    unsigned char mEmnpc_rno3;      // +0x73b
    unsigned char _pad_73c[0x9a0 - 0x73c];
    signed char mEmnpc_free[96];    // +0x9a0
    CTRL_WORK *mpCtrl;              // +0xa00
};

extern classCTRL *DAT_004b1d80 __attribute__((section(".sdata")));
extern int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void status_set(classWEAPON *, int);

static inline int em_rand_sel(unsigned char old, int num)
{
    int a = (unsigned int)RAND_STEP() % num;
    if (a == old) a++;
    if (a == num) a = 0;
    return a;
}

static inline int em_rand_sel2(unsigned char old)
{
    int a = RAND_STEP() & 1;
    if (a == old) a++;
    if (a == 2) a = 0;
    return a;
}

static inline void em06_ctrl_set(classEMNPC_EX *pEm, unsigned char no)
{
    CTRL_WORK *pCtrl = pEm->mpCtrl;
    pCtrl->m630 = no;
    pCtrl->m631 = 0;
    pCtrl->m632 = 0;
    pCtrl->m633 = 0;
    pCtrl->m698 = 0;
}

static inline void em2f_weapon_change(classEMNPC_EX *pEm, int id)
{
    EM06_FREE *pFree = (EM06_FREE *)pEm->mEmnpc_free;
    unsigned char work[16] = {0};

    if (pFree->m18) {
        status_set(pFree->m18, 13);
        pFree->m18 = 0;
    }
    pFree->m18 = ((classCHARACTER *)pEm)->weapon_equip(id, 0, 0, 0, 0, -1);
}

void em2f_normal_run(classEMNPC_EX * pEm)
{
    EM06_FREE * pFree;
    classCTRL * pCtrl;
    CTRL01_FREE * pCf;
    float dist_dif;
    int a;
    float spd_arg;

    pFree = (EM06_FREE *)pEm->mEmnpc_free;
    pCtrl = pFree->m0;
    pCf = pCtrl->m3a4;
    dist_dif = pCf->m68 - DAT_004b1d80->m3a4->m68;
    pCf->m71 = 0;
    switch (pEm->mEmnpc_rno2) {
    case 0:
        pFree->m1c = (RAND_STEP() & 1) + 4;
        pFree->m1e = 0;
        pFree->m20 = 0;
        pEm->mEmnpc_rno3 = 0;
        pEm->mEmnpc_rno2++;
        if (pFree->m23 > 360) {
            pEm->mEmnpc_rno3 = 1;
        }
    case 1:
        switch (pEm->mEmnpc_rno3) {
        case 0:
            pCf->m71 = 1;
            if (!pCf->m5b) {
                pEm->mEmnpc_rno3 = 6;
                break;
            }
            pEm->mEmnpc_rno3 = 1;
            break;
        case 1:
            em06_ctrl_set(pEm, 8);
            pFree->m16 = 0;
            pFree->m10 = 100.0f;
            if (dist_dif < 0.0f) {
                a = dist_dif / 500.0f;
                if (a > 20) a = 20;
                pFree->m10 = a + 100;
            }
            if (!(dist_dif <= 500.0f) && (RAND_STEP() & 1)) {
                pFree->m24 = em_rand_sel(pFree->m24, 3);
                switch (pFree->m24) {
                case 0:
                    se_call(0x2b2f090a, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
                    break;
                case 1:
                    se_call(0x2c2f090a, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
                    break;
                case 2:
                    se_call(0x222f090a, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
                    break;
                }
            }
            pEm->mTimer0 = 60;
            pEm->mEmnpc_rno3++;
        case 2:
            if (!(pCf->m68 <= 20000.0f)) {
                if (!(dist_dif <= 800.0f)) {
                    pFree->m1e++;
                    if (pFree->m1e > 40) {
                        pEm->mEmnpc_rno3 = 10;
                        break;
                    }
                } else {
                    pFree->m1e = 0;
                }
            }
            if (!pCf->m5b) {
                pEm->mEmnpc_rno3 = 6;
                break;
            }
            if (--pEm->mTimer0 < 0) {
                pEm->mEmnpc_rno3 = 0;
            }
            break;
        case 6:
            em06_ctrl_set(pEm, 3);
            pFree->m16 = 0;
            pFree->m10 = 100.0f * pCtrl->m248 / pCf->m20;
            pFree->m22 = 0;
            pEm->mTimer0 = 0;
            pEm->mEmnpc_rno3++;
            pFree->m23 = 0;
        case 7:
            pEm->mTimer0++;
            if (pEm->mTimer0 > 30) {
                if (pFree->m10 < 100.0f) {
                    pFree->m10 += 1.0f;
                }
                pEm->mTimer0 = 0;
            }
            pCf->m71 = 1;
            if (pCf->m5b) {
                if ((dist_dif < 500.0f && dist_dif > -500.0f) || dist_dif > 2000.0f) {
                    pFree->m1c = (RAND_STEP() & 1) + 5;
                    pEm->mEmnpc_rno3 = 10;
                } else {
                    pEm->mEmnpc_rno3 = 1;
                }
            }
            break;
        case 8:
            em06_ctrl_set(pEm, 3);
            pFree->m16 = 0;
            pFree->m10 = 50.0f;
            pFree->m22 = 1;
            pEm->mTimer0 = 400;
            pFree->m25 = em_rand_sel2(pFree->m25);
            switch (pFree->m25) {
            case 0:
                se_call(0x2d2f090a, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
                break;
            case 1:
                se_call(0x2e2f090a, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
                break;
            }
            pEm->mEmnpc_rno3++;
        case 9:
            spd_arg = 0.0f;
            if (!(pCtrl->m248 <= DAT_004b1d80->m248) && !(dist_dif <= 0.0f)) {
                if (!(dist_dif <= 2000.0f)) {
                    spd_arg = -10.0f;
                } else {
                    spd_arg = -10.0f * dist_dif / 2000.0f;
                }
            }
            spd_arg += pCtrl->m248;
            if (spd_arg < 25.0f) {
                spd_arg = 25.0f;
            }
            pFree->m10 = 100.0f * spd_arg / 50.0f;
            if (dist_dif < 1000.0f) {
                pFree->m20++;
                if (dist_dif < 0.0f) {
                    pFree->m20 += 2;
                }
                if (pFree->m20 > 400) {
                    pFree->m20 = 0;
                    pEm->mEmnpc_rno3 = 0;
                }
                break;
            }
            pFree->m20 = 0;
            if (!pCf->m5b) {
                pEm->mEmnpc_rno3 = 6;
                break;
            }
            if (--pEm->mTimer0 < 0) {
                pEm->mEmnpc_rno3 = 10;
            }
            break;
        case 10:
            pFree->m1c--;
            if (pFree->m1c <= 0 || dist_dif < 500.0f) {
                pFree->m1c = (RAND_STEP() & 1) + 4;
                pEm->mEmnpc_rno3 = 8;
                em2f_weapon_change(pEm, 225);
                break;
            }
            em2f_weapon_change(pEm, 234);
            em06_ctrl_set(pEm, 9);
            pEm->mEmnpc_rno3++;
            pCf->m71 = 1;
        case 11:
            pCf->m71 = 1;
            if (!(pCtrl->m248 <= 30.0f)) {
                pCtrl->m248 *= 0.98f;
            }
            if (pEm->mpCtrl->m698) {
                pEm->mEmnpc_rno3 = 10;
                pFree->m18 = 0;
            }
            break;
        }
    }
    if (pFree->m23 <= 360 && DAT_004b1d80->m3a4->m2c && pFree->m18) {
        *(int *)&pEm->mEmnpc_rno0 = pEm->mEmnpc_rno0 + 0x400;
    }
}

#endif
