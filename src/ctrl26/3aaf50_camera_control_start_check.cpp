// Recovered from ctrl26.cpp: camera_control_start_check at 0x3aaf50, 196 bytes.
// camera_control_start_check: single-case switch on camera state, aux_control_start gate

#ifndef RECOVERED_CAMERA_CONTROL_START_CHECK_CPP
#define RECOVERED_CAMERA_CONTROL_START_CHECK_CPP

struct CTRL26_FREE {
    char pad0[0x2a];
    unsigned short m2a;
    char pad2c[0x32 - 0x2c];
    unsigned short m32;
};

struct EM31_FREE {
    char pad0[9];
    unsigned char m9;
    char pada[0x45 - 10];
    unsigned char m45;
};

class classCTRL {
public:
    char pad0[0x3a4];
    void *mpFree;
};

class classEMNPC_CORE {
public:
    char pad0[0x9a0];
    int mFree[1];
};

class classCAMERA_CTRL {
public:
    int aux_control_start(float, unsigned char);
};

extern classCAMERA_CTRL DAT_00523230;

int camera_control_start_check(classCTRL *pCtrl, classEMNPC_CORE *pZed, classEMNPC_CORE *pGed)
{
    CTRL26_FREE *pFw;
    EM31_FREE *pZed_free;
    EM31_FREE *pGed_free;
    int ret;

    pZed_free = (EM31_FREE *)pZed->mFree;
    pFw = (CTRL26_FREE *)pCtrl->mpFree;
    ret = 0;
    pGed_free = (EM31_FREE *)pGed->mFree;
    switch (pFw->m2a) {
    case 2:
        if (pZed_free->m9 == 41 && pGed_free->m9 == 41) {
            pFw->m32 = 0;
            ret = 1;
        }
        break;
    }
    if (ret == 0 && (pZed_free->m45 || pGed_free->m45)) {
        pFw->m32 = 2;
        ret = 1;
    }
    if (ret && DAT_00523230.aux_control_start(0.0f, 0) == 0)
        ret = 0;
    return ret;
}

#endif
