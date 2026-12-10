// Recovered from ctrl26.cpp: camera_control_move at 0x3aac20, 812 bytes.
// big10 clean C

#ifndef RECOVERED_CAMERA_CONTROL_MOVE_CPP
#define RECOVERED_CAMERA_CONTROL_MOVE_CPP

// camera_control_move at 0x3aac20: Zed/Ged event camera, fixed start shots,
// a slow pan, then the shot picked by the special move.

struct CTRL26_FREE {
    unsigned char _pad_0[0x2f];
    unsigned char mRno1;                // +0x2f
    unsigned char _pad_30[2];
    unsigned short mMode;               // +0x32
    unsigned short mNo;                 // +0x34
    unsigned char _pad_36[0x40 - 0x36];
    float mPos[4];                      // +0x40
    short mDir_x;                       // +0x50
    short mDir_y;                       // +0x52
    unsigned char _pad_54[0x60 - 0x54];
    unsigned short mTimer;              // +0x60
};

struct EM31_ACT {
    unsigned char _pad_0[2];
    unsigned char mNo;                  // +0x2
};

struct EM31_FREE {
    unsigned char _pad_0[0x20];
    EM31_ACT *mpAct;                    // +0x20
    unsigned char _pad_24[4];
    unsigned short *mpSide;             // +0x28
    unsigned char _pad_2c[0x45 - 0x2c];
    unsigned char mSpecial;             // +0x45
};

class classCTRL {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0xb0 - 0xa0];
    short mDir_x;                       // +0xb0
    short mDir_y;                       // +0xb2
    unsigned char _pad_b4[0x248 - 0xb4];
    float mSpd;                         // +0x248
    unsigned char _pad_24c[0x3a4 - 0x24c];
    CTRL26_FREE *mpFree;                // +0x3a4
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x9a0];
    EM31_FREE mFree;                    // +0x9a0
};

class classCAMERA_CTRL;

struct CAMERA_TBL {
    float pos[4];
    short dir_x;
    short dir_y;
    int _pad[3];
};

extern CAMERA_TBL DAT_00484090[];
extern CAMERA_TBL DAT_004840d0[];
extern char DAT_00523230;

extern "C" void aux_control_move(classCAMERA_CTRL *, float *, short, short, float, unsigned char);

void camera_control_move(classCTRL *pCtrl, classEMNPC_CORE *pZed, classEMNPC_CORE *pGed)
{
    CTRL26_FREE *pFw = pCtrl->mpFree;
    EM31_FREE *pZed_free = &pZed->mFree;
    EM31_FREE *pGed_free = &pGed->mFree;
    float pos[4];
    short dir_x;
    short dir_y;

    switch (pFw->mMode) {
    case 0:
        if (pFw->mRno1 == 0) {
            pFw->mRno1++;
            pFw->mTimer = 60;
            if (*pZed_free->mpSide == 0) {
                pFw->mNo = 0;
                pCtrl->mSpd = -10.0f;
            } else {
                pFw->mNo = 1;
                pCtrl->mSpd = 10.0f;
            }
            pos[0] = pCtrl->mPos[0] = DAT_00484090[pFw->mNo].pos[0];
            pos[1] = pCtrl->mPos[1] = DAT_00484090[pFw->mNo].pos[1];
            pos[2] = pCtrl->mPos[2] = DAT_00484090[pFw->mNo].pos[2];
            pos[3] = pCtrl->mPos[3] = DAT_00484090[pFw->mNo].pos[3];
            dir_x = pCtrl->mDir_x = DAT_00484090[pFw->mNo].dir_x;
            dir_y = pCtrl->mDir_y = DAT_00484090[pFw->mNo].dir_y;
        } else {
            pos[0] = pCtrl->mPos[0];
            pos[1] = pCtrl->mPos[1];
            if (pFw->mTimer) {
                pFw->mTimer--;
            } else {
                pCtrl->mPos[2] += pCtrl->mSpd;
                if (pFw->mNo == 0) {
                    if (pCtrl->mPos[2] < -1280.0f) {
                        pCtrl->mPos[2] = -1280.0f;
                        pCtrl->mSpd = 0.0f;
                    }
                } else {
                    if (pCtrl->mPos[2] > 1280.0f) {
                        pCtrl->mPos[2] = 1280.0f;
                        pCtrl->mSpd = 0.0f;
                    }
                }
            }
            pos[2] = pCtrl->mPos[2];
            pos[3] = pCtrl->mPos[3];
            dir_x = pCtrl->mDir_x;
            dir_y = pCtrl->mDir_y;
        }
        break;
    case 1:
        pos[0] = pFw->mPos[0];
        pos[1] = pFw->mPos[1];
        pos[2] = pFw->mPos[2];
        pos[3] = pFw->mPos[3];
        dir_x = pFw->mDir_x;
        dir_y = pFw->mDir_y;
        break;
    case 2:
        if (pZed_free->mSpecial) {
            pFw->mNo = pZed_free->mpAct->mNo;
        } else if (pGed_free->mSpecial) {
            pFw->mNo = pGed_free->mpAct->mNo;
        }
        pos[0] = DAT_004840d0[pFw->mNo].pos[0];
        pos[1] = DAT_004840d0[pFw->mNo].pos[1];
        pos[2] = DAT_004840d0[pFw->mNo].pos[2];
        pos[3] = DAT_004840d0[pFw->mNo].pos[3];
        dir_x = DAT_004840d0[pFw->mNo].dir_x;
        dir_y = DAT_004840d0[pFw->mNo].dir_y;
        break;
    }
    aux_control_move((classCAMERA_CTRL *)&DAT_00523230, pos, dir_x, dir_y, 0.1f, 0);
}

#endif
