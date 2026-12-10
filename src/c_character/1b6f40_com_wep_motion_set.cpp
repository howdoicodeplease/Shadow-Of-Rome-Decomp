// Recovered from c_character.cpp: com_wep_motion_set at 0x1b6f40, 232 bytes.
// classCHARACTER::com_wep_motion_set

#ifndef RECOVERED_COM_WEP_MOTION_SET_CPP
#define RECOVERED_COM_WEP_MOTION_SET_CPP

// classCHARACTER::com_wep_motion_set  0x1b6f40  (232 bytes)
// Sets the weapon motion (and its extra motion) for the weapon held in the
// right hand, else the left hand, else the bare-hand motion.

class classCHARACTER {
public:
    unsigned char _pad_0[0x4e2];
    unsigned char mWep_mot_no;      // +0x4e2
    unsigned char mWep_mot_no_r;    // +0x4e3
    unsigned char mWep_mot_no_l;    // +0x4e4
    unsigned char _pad_4e5[0x51c - 0x4e5];
    void *mpWep_r;                  // +0x51c
    void *mpWep_l;                  // +0x520
    void com_wep_motion_set();
    void com_wep_motion_set_sub(int, int, int, int, int);
    void com_wep_ex_motion_set_sub(int, int, int, int, int);
};

void classCHARACTER::com_wep_motion_set()
{
    if (mpWep_r) {
        com_wep_motion_set_sub(1, mWep_mot_no_r, -1, -1, -1);
        com_wep_ex_motion_set_sub(1, mWep_mot_no_r, -1, -1, -1);
    } else if (mpWep_l) {
        com_wep_motion_set_sub(1, mWep_mot_no_l, -1, -1, -1);
        com_wep_ex_motion_set_sub(1, mWep_mot_no_l, -1, -1, -1);
    } else {
        com_wep_motion_set_sub(1, mWep_mot_no, -1, -1, -1);
        com_wep_ex_motion_set_sub(1, mWep_mot_no, -1, -1, -1);
    }
}

#endif
