// Recovered from c_character.cpp: com_wep_motion_adrs_set at 0x1b7030, 280 bytes.
// group3 clean C

#ifndef RECOVERED_COM_WEP_MOTION_ADRS_SET_CPP
#define RECOVERED_COM_WEP_MOTION_ADRS_SET_CPP

struct WEP_MOTION_ID_TBL {
    short mWep_id;                 // +0x0
    unsigned short mMotion_id;     // +0x2
};

struct WEP_MOTION_ID_INDEX {
    short mId;                     // +0x0
    unsigned short mBase;          // +0x2
    WEP_MOTION_ID_TBL *pTbl;       // +0x4
};

class classCHARACTER {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;      // +0x8
    unsigned char mRes_id;         // +0x9
    unsigned char _pad_a[0x4e2 - 0xa];
    unsigned char mWep_motion_id_base;   // +0x4e2
    unsigned char mWep_motion_id_wep_rh; // +0x4e3
    unsigned char mWep_motion_id_wep_lh; // +0x4e4
    unsigned char mWep_motion_id_wep_rb; // +0x4e5
    unsigned char mWep_motion_id_wep_lb; // +0x4e6
    unsigned char _pad_4e7[1];
    WEP_MOTION_ID_TBL *pWep_motion_tbl;  // +0x4e8
    void com_wep_motion_adrs_set(void);
};

extern WEP_MOTION_ID_INDEX DAT_00434270[];
extern WEP_MOTION_ID_INDEX DAT_00434300[];
extern WEP_MOTION_ID_INDEX DAT_00434340[];
extern WEP_MOTION_ID_INDEX DAT_00434550[];

void classCHARACTER::com_wep_motion_adrs_set(void)
{
    WEP_MOTION_ID_INDEX *pWidx;
    WEP_MOTION_ID_TBL *pWtbl;
    short id;

    switch (mRes_group) {
    case 0:
        pWidx = DAT_00434270;
        break;
    case 1:
        pWidx = DAT_00434300;
        break;
    case 2:
        pWidx = DAT_00434340;
        break;
    case 3:
        pWidx = DAT_00434550;
        break;
    }
    while ((id = pWidx->mId) >= 0) {
        if (id == mRes_id) {
            pWep_motion_tbl = pWidx->pTbl;
            mWep_motion_id_base = pWidx->mBase;
            for (pWtbl = pWidx->pTbl; pWtbl->mWep_id >= 0; pWtbl++) {
            }
            mWep_motion_id_wep_rh = pWtbl->mMotion_id;
            mWep_motion_id_wep_lh = pWtbl->mMotion_id;
            mWep_motion_id_wep_rb = pWtbl->mMotion_id;
            mWep_motion_id_wep_lb = pWtbl->mMotion_id;
            return;
        }
        pWidx++;
    }
}

#endif
