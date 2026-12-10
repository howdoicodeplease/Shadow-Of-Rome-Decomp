#ifndef RECOVERED_C_CAMERA_CTRL_GET_NORMAL_CAM_TYPE_CPP
#define RECOVERED_C_CAMERA_CTRL_GET_NORMAL_CAM_TYPE_CPP

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::get_normal_cam_type at
// 0x25be90, 176 bytes.  When the signed 0x4e6e70 byte is > 1 the type is 5;
// otherwise it is 7 for the 0x4be2e8 values 0x30/0x33/0x34/0x36/0x37 and 6
// otherwise.  The +0x182 byte gets bit 5 set for 0xc1/0xcf and cleared
// otherwise.  The 5-case must be the 	hen branch and the test written
// > 1 so slti lands in at.

class classCAMERA_CTRL {
public:
    char pad0[0x182];
    unsigned char m182;

    unsigned char get_normal_cam_type(unsigned short mode);
};

extern signed char DAT_004e6e70;
extern unsigned short DAT_004be2e8;

unsigned char classCAMERA_CTRL::get_normal_cam_type(unsigned short mode)
{
    unsigned char ctrl_type;

    if (DAT_004e6e70 > 1) {
        ctrl_type = 5;
    }
    else {
        if (DAT_004be2e8 == 0x30 || DAT_004be2e8 == 0x33 ||
            DAT_004be2e8 == 0x34 || DAT_004be2e8 == 0x36 ||
            DAT_004be2e8 == 0x37)
            ctrl_type = 7;
        else
            ctrl_type = 6;
    }
    if (DAT_004be2e8 == 0xc1 || DAT_004be2e8 == 0xcf)
        m182 |= 0x20;
    else
        m182 &= ~0x20;
    return ctrl_type;
}

#endif
