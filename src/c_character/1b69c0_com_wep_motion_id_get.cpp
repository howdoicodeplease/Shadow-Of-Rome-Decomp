// Recovered from c_character.cpp: com_wep_motion_id_get at 0x1b69c0, 224 bytes.
// group3 clean C

#ifndef RECOVERED_COM_WEP_MOTION_ID_GET_CPP
#define RECOVERED_COM_WEP_MOTION_ID_GET_CPP

struct WEP_MOTION_ID_TBL {
    short mWep_id;                 // +0x0
    unsigned short mMotion_id;     // +0x2
};

struct WEP_MOTION_ID_INDEX {
    short mId;                     // +0x0
    WEP_MOTION_ID_TBL *pTbl;       // +0x4
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;          // +0x1
    unsigned char mId;             // +0x2
    int com_wep_motion_id_get(int wep_id);
};

extern WEP_MOTION_ID_INDEX DAT_00434270[];
extern WEP_MOTION_ID_INDEX DAT_00434300[];
extern WEP_MOTION_ID_INDEX DAT_00434340[];
extern WEP_MOTION_ID_INDEX DAT_00434550[];

int classCHARACTER::com_wep_motion_id_get(int wep_id)
{
    WEP_MOTION_ID_INDEX *pWidx;
    WEP_MOTION_ID_TBL *pWtbl;
    short id;

    switch (mGroup) {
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
        if (id == mId) {
            for (pWtbl = pWidx->pTbl; pWtbl->mWep_id >= 0; pWtbl++) {
                if (pWtbl->mWep_id == wep_id)
                    return pWtbl->mMotion_id;
            }
        }
        pWidx++;
    }
    return -1;
}

#endif
