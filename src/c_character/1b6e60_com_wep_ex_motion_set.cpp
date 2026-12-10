// Recovered from c_character.cpp: com_wep_ex_motion_set at 0x1b6e60, 224 bytes.

// Recovered from c_character.cpp: classCHARACTER::com_wep_ex_motion_set at 0x1b6e60, 224 bytes.
// Picks the weapon extra motion by mode: the right/left hand or right/left
// back weapon motion, an explicit id, or a lookup of mot_id in the
// character's (id, motion) table ending at a negative id (falling back to the
// base motion). Unknown modes select 255. Then applies it.

#ifndef RECOVERED_COM_WEP_EX_MOTION_SET_CPP
#define RECOVERED_COM_WEP_EX_MOTION_SET_CPP

struct WEP_EX_MOTION_TBL {
    short mId;
    unsigned short mMotion;
};

class classCHARACTER {
public:
    unsigned char _pad_0[1248];
    unsigned char mWep_motion_id_use; // +0x4e0
    unsigned char mWep_motion_id_use_old; // +0x4e1
    unsigned char mWep_motion_id_base; // +0x4e2
    unsigned char mWep_motion_id_wep_rh; // +0x4e3
    unsigned char mWep_motion_id_wep_lh; // +0x4e4
    unsigned char mWep_motion_id_wep_rb; // +0x4e5
    unsigned char mWep_motion_id_wep_lb; // +0x4e6
    unsigned char _pad_4e7[1];
    WEP_EX_MOTION_TBL *mpWep_ex_motion_tbl; // +0x4e8

    void com_wep_ex_motion_set(int mode, int mot_id);
    void com_wep_ex_motion_set_sub(int flag, int id0, int id1, int id2, int id3);
};

void classCHARACTER::com_wep_ex_motion_set(int mode, int mot_id)
{
    mWep_motion_id_use_old = mWep_motion_id_use;
    switch (mode) {
    case 0:
        mWep_motion_id_use = mWep_motion_id_wep_rh;
        break;
    case 1:
        mWep_motion_id_use = mWep_motion_id_wep_lh;
        break;
    case 2:
        mWep_motion_id_use = mWep_motion_id_wep_rb;
        break;
    case 3:
        mWep_motion_id_use = mWep_motion_id_wep_lb;
        break;
    case 4:
        mWep_motion_id_use = mot_id;
        break;
    case 5: {
        WEP_EX_MOTION_TBL *pTbl = mpWep_ex_motion_tbl;
        int id = mWep_motion_id_base;
        if (pTbl != 0) {
            for (;; pTbl++) {
                if (pTbl->mId < 0) {
                    id = pTbl->mMotion;
                    break;
                }
                if (mot_id == pTbl->mId) {
                    id = pTbl->mMotion;
                    break;
                }
            }
        }
        mWep_motion_id_use = id;
        break;
    }
    default:
        mWep_motion_id_use = 255;
        break;
    }
    com_wep_ex_motion_set_sub(1, mWep_motion_id_use, -1, -1, -1);
}

#endif
