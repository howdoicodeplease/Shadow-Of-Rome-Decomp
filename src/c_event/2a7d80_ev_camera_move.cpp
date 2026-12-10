// Recovered from c_event.cpp: ev_camera_move at 0x2a7d80, 364 bytes.
// group1 clean C

#ifndef RECOVERED_EV_CAMERA_MOVE_CPP
#define RECOVERED_EV_CAMERA_MOVE_CPP

// Recovered from c_event.cpp: ev_camera_move at 0x2a7d80, 364 bytes.
// Steps the event camera's tracks (position, target, angle, ...) and then
// applies the result. Mode 0 runs all eight tracks; any other mode skips
// track 6.

struct _EVCAM_DATA {
    unsigned char _pad_0[0x10];
};

struct _EVCAM_DATA_LIST {
    unsigned char mMode;                // +0x00
    unsigned char _pad_1[0xf];
    _EVCAM_DATA mData[8];               // +0x10
    unsigned char mFlag[16];            // +0x90
};

class classEVENT {
public:
    unsigned char _pad_0[0x29c];
    _EVCAM_DATA_LIST *mpEvcam;          // +0x29c
    void ev_camera_sub(_EVCAM_DATA *pData, unsigned char *pFlag);
    void set_camera_info();
    void ev_camera_move();
};

void classEVENT::ev_camera_move()
{
    unsigned char *pFlag;

    if (mpEvcam != 0) {
        pFlag = mpEvcam->mFlag;
        if (mpEvcam->mMode == 0) {
            ev_camera_sub(&mpEvcam->mData[0], pFlag);
            ev_camera_sub(&mpEvcam->mData[1], pFlag);
            ev_camera_sub(&mpEvcam->mData[2], pFlag);
            ev_camera_sub(&mpEvcam->mData[3], pFlag);
            ev_camera_sub(&mpEvcam->mData[4], pFlag);
            ev_camera_sub(&mpEvcam->mData[5], pFlag);
            ev_camera_sub(&mpEvcam->mData[6], pFlag);
            ev_camera_sub(&mpEvcam->mData[7], pFlag);
        } else {
            ev_camera_sub(&mpEvcam->mData[0], pFlag);
            ev_camera_sub(&mpEvcam->mData[1], pFlag);
            ev_camera_sub(&mpEvcam->mData[2], pFlag);
            ev_camera_sub(&mpEvcam->mData[3], pFlag);
            ev_camera_sub(&mpEvcam->mData[4], pFlag);
            ev_camera_sub(&mpEvcam->mData[5], pFlag);
            ev_camera_sub(&mpEvcam->mData[7], pFlag);
        }
        set_camera_info();
    }
}

#endif
