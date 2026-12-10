// Recovered from c_camera_ctrl.cpp: cam_data_mapping at 0x268ad0, 284 bytes.
// big10 clean C

// Recovered from c_camera_data.cpp: classCAMERA_DATA::cam_data_mapping at
// 0x268ad0. Turns the offsets in a loaded camera data file into pointers:
// each control data block, each hit data entry and the first pointer of
// the crane/spiral/point/ladder parameters it refers to. Then selects the
// current control data.

#ifndef RECOVERED_CAM_DATA_MAPPING_CPP
#define RECOVERED_CAM_DATA_MAPPING_CPP

struct CAMERA_CTRL_DATA_CRANE {
    void *pData;                    // +0x0
};

struct CAMERA_CTRL_DATA_SPIRAL {
    void *pData;                    // +0x0
};

struct CAMERA_CTRL_DATA_POINT {
    void *pData;                    // +0x0
};

struct CAMERA_CTRL_DATA_LADDER {
    void *pData;                    // +0x0
};

struct CAMERA_HIT_DATA {
    unsigned char mType;            // +0x0
    unsigned char mMapped;          // +0x1
    unsigned char _pad_2[2];
    void *pCtrl;                    // +0x4
    unsigned char _pad_8[8];
};

class classCAMERA_CTRL_DATA {
public:
    unsigned int mHit_num;          // +0x0
    unsigned char _pad_4[0xc];
    CAMERA_HIT_DATA mHit[1];        // +0x10
};

class classCAMERA_DATA {
public:
    unsigned int mNum;                      // +0x0
    classCAMERA_CTRL_DATA *mpCurrent;       // +0x4
    classCAMERA_CTRL_DATA *mpData[1];       // +0x8

    void cam_data_mapping(int current_no);
};

void classCAMERA_DATA::cam_data_mapping(int current_no)
{
    CAMERA_CTRL_DATA_CRANE *pCrane;
    CAMERA_CTRL_DATA_SPIRAL *pSpiral;
    CAMERA_CTRL_DATA_POINT *pPoint;
    CAMERA_CTRL_DATA_LADDER *pLadder;
    CAMERA_HIT_DATA *pHit_data;
    classCAMERA_CTRL_DATA *pSrc;
    int j;
    int i;

    for (i = 0; i < mNum; i++) {
        pSrc = mpData[i] = (classCAMERA_CTRL_DATA *)((unsigned int)mpData[i] + (unsigned int)this);
        pHit_data = pSrc->mHit;
        for (j = 0; j < pSrc->mHit_num; j++, pHit_data++) {
            pHit_data->pCtrl = (void *)((unsigned int)this + (unsigned int)pHit_data->pCtrl);
            pHit_data->mMapped = 1;
            switch (pHit_data->mType) {
            case 0:
                pCrane = (CAMERA_CTRL_DATA_CRANE *)pHit_data->pCtrl;
                pCrane->pData = (void *)((unsigned int)pCrane->pData + (unsigned int)this);
                break;
            case 1:
                pSpiral = (CAMERA_CTRL_DATA_SPIRAL *)pHit_data->pCtrl;
                pSpiral->pData = (void *)((unsigned int)pSpiral->pData + (unsigned int)this);
                break;
            case 2:
                pPoint = (CAMERA_CTRL_DATA_POINT *)pHit_data->pCtrl;
                pPoint->pData = (void *)((unsigned int)pPoint->pData + (unsigned int)this);
                break;
            case 3:
                pLadder = (CAMERA_CTRL_DATA_LADDER *)pHit_data->pCtrl;
                pLadder->pData = (void *)((unsigned int)pLadder->pData + (unsigned int)this);
                break;
            }
        }
    }
    mpCurrent = mpData[current_no];
}

#endif
