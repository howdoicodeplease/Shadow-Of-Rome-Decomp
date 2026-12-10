// Recovered from c_shop.cpp: trans at 0x30ac00, 796 bytes.
// classSHOP::trans, body inside if ((flag & 1) && m48)

#ifndef RECOVERED_TRANS_CPP
#define RECOVERED_TRANS_CPP

#include "include/vu0.h"

class classANM_SPR;
class classMESSAGE;

class classCONFIGDATA {
public:
    unsigned char mVersion;
    unsigned char mRegion;
    unsigned char mFreq_mode;
    unsigned char mAge_limit;
    unsigned char mLanguage;
    signed char mDisp_user_ofs_x;
    signed char mDisp_user_ofs_y;
    unsigned char mCaption;
    unsigned char mAudio;
    unsigned char mBgm_volume;
    unsigned char mSe_volume;
    unsigned char mVoice_volume;
    unsigned char mVibration;
    unsigned char mCam_type;
    unsigned char mPad_type;
    unsigned char mMess_type;
};

struct SHOP_GOODS {
    unsigned char mId;                      // +0x0
    unsigned char _pad_1;
    short mNum;                             // +0x2
};

class classSHOP {
public:
    classANM_SPR *mpAnm_spr;                // +0x0
    SHOP_GOODS mGoods[17];                  // +0x4
    int m48;                                // +0x48
    unsigned char _pad_4c[2];
    short mMoney;                           // +0x4e
    unsigned char _pad_50[2];
    unsigned char mTrans_flag;              // +0x52
    unsigned char mGoods_num;               // +0x53
    unsigned char mSel;                     // +0x54
    void trans(void);
};

extern classCONFIGDATA Configdata;
extern char Message[];

extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" short Num_print(int, short, short, unsigned int, unsigned int, unsigned char);
extern "C" int get_print_size(classMESSAGE *, int *, unsigned short, unsigned char, unsigned int);

#define MESS_FLAG (Configdata.mMess_type ? 3 : 0)
#define COL(a, b) (Configdata.mLanguage != 1 ? b : a)

void classSHOP::trans(void)
{
    sceVu0IVECTOR size;
    short x;
    int i;
    unsigned int style_flag;

    x = 448;
    if ((mTrans_flag & 1) && m48) {
        spr_gp_disp(mpAnm_spr, 0, 8, 240, 20, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        for (i = 0; i < mGoods_num; i++) {
            if (mSel == i) {
                style_flag = COL(118, 135) | 0x2600;
            } else {
                style_flag = COL(118, 135) | 0x2000;
            }
            mess_print((classMESSAGE *)Message, mGoods[i].mId, MESS_FLAG, 272, 105 + i * 20, style_flag, 0xfffffc, 96);
            Num_print(mGoods[i].mNum, 468, 105 + i * 20, style_flag | 0x200000, 0xfffffc, 96);
        }
        style_flag = COL(118, 135) | 0x2000;
        mess_print((classMESSAGE *)Message, 1, MESS_FLAG, 272, 76, style_flag, 0xfffffc, 96);
        Num_print(mMoney, 468, 76, style_flag | 0x200000, 0xfffffc, 96);
        style_flag = COL(119, 136) | 0x2000;
        get_print_size((classMESSAGE *)Message, size, 682, MESS_FLAG, style_flag);
        x -= size[2];
        mess_print((classMESSAGE *)Message, 682, MESS_FLAG, x, 245, style_flag, 0xfffffc, 88);
        x -= 32;
        get_print_size((classMESSAGE *)Message, size, 678, MESS_FLAG, style_flag);
        x -= size[2];
        mess_print((classMESSAGE *)Message, 678, MESS_FLAG, x, 245, style_flag, 0xfffffc, 88);
    }
}

#endif
