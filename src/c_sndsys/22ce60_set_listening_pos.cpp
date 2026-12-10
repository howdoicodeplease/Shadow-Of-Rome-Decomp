// Recovered from c_sndsys.cpp: set_listening_pos at 0x22ce60, 232 bytes.
// big10 clean C

// Recovered from c_sndsys.cpp: classSNDSYS::set_listening_pos at 0x22ce60.
// Chooses where the listener sits: the camera (mode 0), the player with the
// camera direction (mode 1) or a fixed origin (modes 2/128, and 129 with the
// player flags set).

#ifndef RECOVERED_SET_LISTENING_POS_CPP
#define RECOVERED_SET_LISTENING_POS_CPP

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
};

class classSNDSYS {
public:
    unsigned char _pad_0[0x3160];
    float *mpListen_pos;            // +0x3160
    float *mpListen_dir;            // +0x3164
    float *mpListen_cam;            // +0x3168
    unsigned char _pad_316c[0x3172 - 0x316c];
    unsigned char mPl_flag0;        // +0x3172
    unsigned char mPl_flag1;        // +0x3173

    void set_listening_pos(unsigned char mode);
};

extern float DAT_004c8b40[4];
extern float DAT_004c8b50[4];
extern float DAT_00458740[4];
extern classCHARACTER *DAT_004e6e60;

void classSNDSYS::set_listening_pos(unsigned char mode)
{
    switch (mode) {
    case 0:
        mpListen_pos = DAT_004c8b40;
        mpListen_dir = DAT_004c8b50;
        mpListen_cam = DAT_004c8b40;
        mPl_flag1 = 0;
        mPl_flag0 = 0;
        break;
    case 1:
        mpListen_pos = DAT_004e6e60->mPos;
        mpListen_dir = DAT_004c8b50;
        mpListen_cam = DAT_004c8b40;
        mPl_flag1 = 1;
        mPl_flag0 = 1;
        break;
    case 2:
    case 128:
        mpListen_pos = DAT_00458740;
        mpListen_dir = DAT_00458740;
        mpListen_cam = DAT_00458740;
        mPl_flag1 = 0;
        mPl_flag0 = 0;
        break;
    case 129:
        mpListen_pos = DAT_00458740;
        mpListen_dir = DAT_00458740;
        mpListen_cam = DAT_00458740;
        mPl_flag1 = 1;
        mPl_flag0 = 1;
        break;
    }
}

#endif
