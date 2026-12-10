// Recovered from ctrl26.cpp: camera_control_end_check at 0x3aa9a0, 632 bytes.
// Fable clean C

// camera_control_end_check at 0x3aa9a0, 632 bytes.

#ifndef RECOVERED_CAMERA_CONTROL_END_CHECK_CPP
#define RECOVERED_CAMERA_CONTROL_END_CHECK_CPP

struct EMPLOT_INDICATE_AREA_WORK;

class classCAMERA_CTRL {
public:
    int aux_control_end(void);
};

class classENEMY_PLOT {
public:
    int indicate_area_in_check(float *, EMPLOT_INDICATE_AREA_WORK *);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                  // +0x90
};

struct CTRL26_FREE {
    classCHARACTER *pPl;            // +0x0
    unsigned char _pad_4[0x32 - 4];
    unsigned short mMode;           // +0x32
};

struct EM31_FREE {
    unsigned char _pad_0[0xb];
    unsigned char mB;               // +0xb
    unsigned char _pad_c;
    unsigned char mD;               // +0xd
    unsigned char _pad_e[0x20 - 0xe];
    EMPLOT_INDICATE_AREA_WORK *pArea; // +0x20
    unsigned char _pad_24[0x30 - 0x24];
    float mPos[4];                  // +0x30
    unsigned char _pad_40[5];
    unsigned char m45;              // +0x45
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x9a0];
    EM31_FREE mFree;                // +0x9a0
};

class classCTRL {
public:
    unsigned char _pad_0[0x3a4];
    CTRL26_FREE *mpFree;            // +0x3a4
};

extern classCAMERA_CTRL DAT_00523230;
extern classENEMY_PLOT DAT_00556a10;

float Vu0_distance(float *, float *);

int camera_control_end_check(classCTRL * pCtrl, classEMNPC_CORE * pZed, classEMNPC_CORE * pGed)
{
    CTRL26_FREE * pFw;
    EM31_FREE * pZed_free;
    EM31_FREE * pGed_free;
    int ret;
    float dist;

    pFw = pCtrl->mpFree;
    pZed_free = &pZed->mFree;
    pGed_free = &pGed->mFree;
    ret = 0;
    switch (pFw->mMode) {
    case 0:
        if (pZed_free->mD == 0 || pZed_free->mD == 0) {
            if (DAT_00523230.aux_control_end() == 1)
                ret = 1;
        } else {
            if (pZed_free->mB == 1 || pGed_free->mB == 1) {
                if (DAT_00523230.aux_control_end() == 1)
                    ret = 1;
            }
        }
        break;
    case 1:
        dist = Vu0_distance(pFw->pPl->mPos, pZed_free->mPos);
        if (pZed_free->mD == 0 || pZed_free->mD == 0) {
            if (DAT_00523230.aux_control_end() == 1)
                ret = 1;
        } else {
            if (dist > 250.0f) {
                if (DAT_00523230.aux_control_end() == 1)
                    ret = 1;
            } else if (pFw->pPl->mCondition2 & 1) {
                if (DAT_00523230.aux_control_end() == 1)
                    ret = 1;
            }
        }
        break;
    case 2:
        if (!pZed_free->m45 && !pGed_free->m45) {
            if (DAT_00523230.aux_control_end() == 1)
                ret = 1;
        } else {
            if (pZed_free->pArea) {
                if (!DAT_00556a10.indicate_area_in_check(pFw->pPl->mPos, pZed_free->pArea)) {
                    if (DAT_00523230.aux_control_end() == 1)
                        ret = 1;
                }
            }
            if (pGed_free->pArea) {
                if (!DAT_00556a10.indicate_area_in_check(pFw->pPl->mPos, pGed_free->pArea)) {
                    if (DAT_00523230.aux_control_end() == 1)
                        ret = 1;
                }
            }
        }
        break;
    }
    if (pFw->pPl->mCondition & 0x8000000) {
        if (DAT_00523230.aux_control_end() == 1)
            ret = 1;
    }
    return ret;
}

#endif
