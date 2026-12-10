// Recovered from c_camera_ctrl.cpp: get_inclusion_cam_pos at 0x25bb90, 768 bytes.

#ifndef RECOVERED_GET_INCLUSION_CAM_POS_CPP
#define RECOVERED_GET_INCLUSION_CAM_POS_CPP

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::get_inclusion_cam_pos at 0x25bb90, 768 bytes.
// Finds the box in XZ that holds the player and every live character in the
// first two work lists (skipping ones flagged 0x1000000000), writes the box
// centre to center_pos, puts in center_pos[3] the camera distance that fits
// the box diagonal in the view angle, and returns the box's XZ direction
// (atan2f of its depth and width) in 4096-per-turn units.

#include "include/vu0.h"

class classPLAYER;

class classCHARACTER_BASE {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x2f];
    unsigned long mFlag64;          // +0x30
    unsigned char _pad_38[0x58];
    sceVu0FVECTOR mPos;             // +0x90
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;            // +0x0
    classCHARACTER_BASE *pChar;     // +0x4
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *mpList[16];
};

class classCAMERA_CTRL {
public:
    int get_inclusion_cam_pos(float * center_pos);
};

extern classWORK_MAN DAT_004e69e0;
extern float DAT_004c8b7c;

extern "C" classCHARACTER_BASE * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" float FUN_0011f140(float);
extern "C" float FUN_0011f798(float);
extern "C" float sqrtf(float);
extern "C" float atan2f(float, float);

int classCAMERA_CTRL::get_inclusion_cam_pos(float * center_pos)
{
    sceVu0FVECTOR min_pos;
    sceVu0FVECTOR max_pos;
    float dist;
    classCHARACTER_BASE * pPl;
    WORK_MAN_LIST * pList;
    classCHARACTER_BASE * pEm;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (pPl->mFlag) {
        sceVu0CopyVector(min_pos, pPl->mPos);
    } else {
        min_pos[0] = min_pos[1] = min_pos[2] = 0.0f;
        min_pos[3] = 1.0f;
    }
    sceVu0CopyVector(max_pos, min_pos);
    for (pList = DAT_004e69e0.mpList[0]; pList; pList = pList->next) {
        pPl = pList->pChar;
        if (pPl->mFlag && !(pPl->mFlag64 & 0x1000000000)) {
            if (pPl->mPos[0] < min_pos[0]) min_pos[0] = pPl->mPos[0];
            else if (pPl->mPos[0] > max_pos[0]) max_pos[0] = pPl->mPos[0];
            if (pPl->mPos[2] < min_pos[2]) min_pos[2] = pPl->mPos[2];
            else if (pPl->mPos[2] > max_pos[2]) max_pos[2] = pPl->mPos[2];
        }
    }
    for (pList = DAT_004e69e0.mpList[2]; pList; pList = pList->next) {
        pEm = pList->pChar;
        if (pEm->mFlag && !(pEm->mFlag64 & 0x1000000000)) {
            if (pEm->mPos[0] < min_pos[0]) min_pos[0] = pEm->mPos[0];
            else if (pEm->mPos[0] > max_pos[0]) max_pos[0] = pEm->mPos[0];
            if (pEm->mPos[2] < min_pos[2]) min_pos[2] = pEm->mPos[2];
            else if (pEm->mPos[2] > max_pos[2]) max_pos[2] = pEm->mPos[2];
        }
    }
    sceVu0SubVector(center_pos, max_pos, min_pos);
    sceVu0ScaleVectorXYZ(center_pos, center_pos, 0.5f);
    sceVu0AddVector(center_pos, center_pos, min_pos);
    dist = sqrtf((max_pos[0] - min_pos[0]) * (max_pos[0] - min_pos[0])
               + (max_pos[1] - min_pos[1]) * (max_pos[1] - min_pos[1])
               + (max_pos[2] - min_pos[2]) * (max_pos[2] - min_pos[2]));
    center_pos[3] = dist / FUN_0011f798(FUN_0011f140(224.0f / DAT_004c8b7c) / 2.0f) / 4.0f;
    return (int)(651.8986206054688f * atan2f(max_pos[2] - min_pos[2], max_pos[0] - min_pos[0]));
}

#endif
