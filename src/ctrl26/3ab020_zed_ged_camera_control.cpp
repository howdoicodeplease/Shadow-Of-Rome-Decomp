// Recovered from ctrl26.cpp: zed_ged_camera_control at 0x3ab020, 372 bytes.
// exact; m2e = m32 = 0 chain

#ifndef RECOVERED_ZED_GED_CAMERA_CONTROL_CPP
#define RECOVERED_ZED_GED_CAMERA_CONTROL_CPP

// zed_ged_camera_control (0x3ab020): drives the Zed/Ged camera event:
// wait for the start, move until the end check, then wait for both to
// finish their actions.

struct CTRL26_FREE {
    unsigned char _pad_0[0x2e];
    unsigned char mRno0;                // +0x2e
    unsigned char mRno1;                // +0x2f
    unsigned char mRno2;                // +0x30
    unsigned char _pad_31;
    unsigned short mMode;               // +0x32
};

struct EM31_FREE {
    unsigned char _pad_0[0xd];
    unsigned char mAct;                 // +0x0d
    unsigned char _pad_e[0x45 - 0xe];
    unsigned char mSpecial;             // +0x45
};

class classCTRL {
public:
    unsigned char _pad_0[0x3a4];
    CTRL26_FREE *mpFree;                // +0x3a4
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x9a0];
    EM31_FREE mFree;                    // +0x9a0
};

int camera_control_start_check(classCTRL *, classEMNPC_CORE *, classEMNPC_CORE *);
void camera_control_move(classCTRL *, classEMNPC_CORE *, classEMNPC_CORE *);
int camera_control_end_check(classCTRL *, classEMNPC_CORE *, classEMNPC_CORE *);

extern unsigned int DAT_005233a4;
extern unsigned char DAT_0052323f;

void zed_ged_camera_control(classCTRL *pCtrl, classEMNPC_CORE *pZed, classEMNPC_CORE *pGed)
{
    CTRL26_FREE *pFw = pCtrl->mpFree;
    EM31_FREE *pZed_free = &pZed->mFree;
    EM31_FREE *pGed_free = &pGed->mFree;

    switch (pFw->mRno0) {
    case 0:
        if (camera_control_start_check(pCtrl, pZed, pGed)) {
            pFw->mRno0++;
        } else if (!(DAT_005233a4 & 0x4000)) {
            DAT_005233a4 |= 0x4000;
            DAT_0052323f = 2;
        }
        break;
    case 1:
        camera_control_move(pCtrl, pZed, pGed);
        if (camera_control_end_check(pCtrl, pZed, pGed)) {
            pFw->mRno0++;
            pFw->mRno2 = 0;
            pFw->mRno1 = 0;
        }
        break;
    case 2:
        switch (pFw->mMode) {
        case 0:
        case 1:
            if (!pZed_free->mAct && !pGed_free->mAct)
                pFw->mRno0 = pFw->mMode = 0;
            break;
        case 2:
            if (!pZed_free->mSpecial && !pGed_free->mSpecial)
                pFw->mRno0 = pFw->mMode = 0;
            break;
        }
        break;
    }
}

#endif
