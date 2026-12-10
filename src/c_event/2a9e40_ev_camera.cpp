// Recovered from c_event.cpp: ev_camera at 0x2a9e40, 352 bytes.
// big10 clean C

#ifndef RECOVERED_EV_CAMERA_CPP
#define RECOVERED_EV_CAMERA_CPP

// classEVENT::ev_camera at 0x2a9e40, 352 bytes.
// Event command: switch to camera <no>. When skipping it just steps over
// the command. Otherwise it reads the camera number, looks up its data,
// sets the frame base and length from it, counts the camera cut and, in
// the first two cuts, shows the type 3 parts not flagged hidden.

class EV_CAMERA_DATA {
public:
    char pad0[0x10];
    unsigned short mStart;          // +0x10
    unsigned short mEnd;            // +0x12
};

class EV_PARTS {
public:
    char pad0;
    unsigned char mType;            // +0x1
    char pad2[4];
    unsigned short mFlag;           // +0x6
};

extern unsigned int DAT_004bfb2c;
extern EV_CAMERA_DATA *DAT_004bfa8c[];

class classEVENT {
public:
    int ev_camera();
    char pad0[0x284];
    unsigned int m284;
    char pad1[0x28e - 0x288];
    unsigned char m28e;
    unsigned char m28f;
    char pad2[0x294 - 0x290];
    unsigned char mCam_no;          // +0x294
    char pad3[0x29c - 0x295];
    EV_CAMERA_DATA *mpCam;          // +0x29c
    unsigned short m2a0;
    char pad4[0x2a6 - 0x2a2];
    short m2a6;
    char pad5[0x2b0 - 0x2a8];
    unsigned char *mp2b0;
    char pad6[0x2be - 0x2b4];
    unsigned char mParts_num;       // +0x2be
    char pad7;
    EV_PARTS *mpParts[0x20];        // +0x2c0
    unsigned char mParts_attr[0x40]; // +0x340
    unsigned char mParts_hide[0x38]; // +0x380
    int m3b8;
    int m3bc;
};

static inline EV_CAMERA_DATA *camera_get(unsigned int no)
{
    if (DAT_004bfb2c <= no) {
        return 0;
    }
    return DAT_004bfa8c[no];
}

int classEVENT::ev_camera()
{
    EV_PARTS *p;
    int i;

    if (m284 & 0x800) {
        mp2b0 += 3;
        return 1;
    }
    mp2b0++;
    mCam_no = *mp2b0++;
    mpCam = camera_get(mCam_no);
    m3b8 = m2a0;
    m3bc = mpCam->mEnd - mpCam->mStart;
    m3bc++;
    m28f++;
    m2a6 = 0;
    mp2b0++;
    if (m28e < 2) {
        for (i = 0; i < mParts_num; i++) {
            p = mpParts[i];
            if (p) {
                switch (p->mType) {
                case 4:
                    break;
                case 3:
                    if (!(mParts_hide[i] & 1)) {
                        p->mFlag &= ~2;
                    }
                    break;
                }
            }
        }
    }
    return 1;
}

#endif
