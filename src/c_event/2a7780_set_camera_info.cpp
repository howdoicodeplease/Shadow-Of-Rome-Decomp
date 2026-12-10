// Recovered from c_event.cpp: set_camera_info at 0x2a7780, 1012 bytes.
// classEVENT::set_camera_info; tanf at 0x11f798 as FUN_0011f798

#ifndef RECOVERED_SET_CAMERA_INFO_CPP
#define RECOVERED_SET_CAMERA_INFO_CPP

struct EVENT_CAMERA {
    unsigned char mType;            // +0x0
    unsigned char mAspect;          // +0x1
    unsigned char _pad_2[0x14 - 2];
    float mPos_x;                   // +0x14
    unsigned char _pad_18[0xc];
    float mPos_y;                   // +0x24
    unsigned char _pad_28[0xc];
    float mPos_z;                   // +0x34
    unsigned char _pad_38[0xc];
    float mInt_x;                   // +0x44
    unsigned char _pad_48[0xc];
    float mInt_y;                   // +0x54
    unsigned char _pad_58[0xc];
    float mInt_z;                   // +0x64
    unsigned char _pad_68[0xc];
    float mRoll;                    // +0x74
    unsigned char _pad_78[0xc];
    float mFov;                     // +0x84
};

class classCAMERA {
public:
    float mPos[4];                  // +0x00
    float mInt[4];                  // +0x10
    short mAng[4];                  // +0x20
    unsigned char _pad_28[8];
    float mRoll;                    // +0x30
    unsigned char _pad_34[8];
    float mProj;                    // +0x3c
    void set(unsigned short mode);
};

class classEVENT {
public:
    unsigned char _pad_0[0x29c];
    EVENT_CAMERA *mpCamera;         // +0x29c
    unsigned char _pad_2a0[0x3b0 - 0x2a0];
    short mOfs[3];                  // +0x3b0
    void set_camera_info(void);
};

extern classCAMERA DAT_004c8b40;
extern "C" float FUN_0011f798(float);

void classEVENT::set_camera_info(void)
{
    if (mpCamera->mType == 0) {
        DAT_004c8b40.mPos[0] = mpCamera->mPos_x + mOfs[0];
        DAT_004c8b40.mPos[1] = mpCamera->mPos_y + mOfs[1];
        DAT_004c8b40.mPos[2] = mpCamera->mPos_z + mOfs[2];
        DAT_004c8b40.mPos[3] = 1.0f;
        DAT_004c8b40.mInt[0] = mpCamera->mInt_x + mOfs[0];
        DAT_004c8b40.mInt[1] = mpCamera->mInt_y + mOfs[1];
        DAT_004c8b40.mInt[2] = mpCamera->mInt_z + mOfs[2];
        DAT_004c8b40.mInt[3] = 1.0f;
        DAT_004c8b40.mAng[2] = (short)(4096.0f * mpCamera->mRoll / 360.0f) & 0xfff;
        DAT_004c8b40.mRoll = (1.0f / 180.0f) * (3.1415927f * mpCamera->mRoll);
        if (mpCamera->mAspect)
            DAT_004c8b40.mProj = 320.0f / FUN_0011f798(3.1415927f * (0.5f * mpCamera->mFov) / 180.0f);
        else
            DAT_004c8b40.mProj = 224.0f / FUN_0011f798(3.1415927f * (0.5f * mpCamera->mFov) / 180.0f);
        DAT_004c8b40.set(4);
    } else {
        DAT_004c8b40.mPos[0] = mpCamera->mPos_x;
        DAT_004c8b40.mPos[1] = mpCamera->mPos_y;
        DAT_004c8b40.mPos[2] = mpCamera->mPos_z;
        DAT_004c8b40.mPos[3] = 1.0f;
        DAT_004c8b40.mAng[0] = (short)(4096.0f * mpCamera->mInt_x / 360.0f) & 0xfff;
        DAT_004c8b40.mAng[1] = (short)(4096.0f * mpCamera->mInt_y / 360.0f) & 0xfff;
        DAT_004c8b40.mAng[2] = (short)(4096.0f * mpCamera->mInt_z / 360.0f) & 0xfff;
        DAT_004c8b40.mAng[3] = 1;
        if (mpCamera->mAspect)
            DAT_004c8b40.mProj = 320.0f / FUN_0011f798(3.1415927f * (0.5f * mpCamera->mFov) / 180.0f);
        else
            DAT_004c8b40.mProj = 224.0f / FUN_0011f798(3.1415927f * (0.5f * mpCamera->mFov) / 180.0f);
        DAT_004c8b40.set(1);
    }
}

#endif
