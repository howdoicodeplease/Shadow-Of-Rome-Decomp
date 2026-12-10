// Recovered from c_title_task.cpp: title_trans at 0x13da70, 1272 bytes.
// clean C; needs -sdatathreshold=8 and --sdata 0x4b0aa0 (dif_spr template), data_check clean

// classTITLE_TASK::title_trans at 0x13da70 (c_title_task.cpp)
// Draws the title screen by mode: the blinking "press start" logo, the main
// menu items, the difficulty list or the yes/no choice, highlighting the
// selected entry, and then the title backdrop.

#ifndef RECOVERED_TITLE_TRANS_CPP
#define RECOVERED_TITLE_TRANS_CPP

class classANM_SPR {
public:
    int spr_gp_disp(unsigned int id, unsigned int sub, int x, int y, int z, int pri, unsigned int rgba, int sx, int sy, unsigned short rot);
    void get_spr_gp_size(int *size, unsigned int id, unsigned int sub, int no);
};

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

struct TITLE_MENU_TBL {
    unsigned char id;
    unsigned char spr_id;
    unsigned char next;
    unsigned char pad;
};

class classTITLE_TASK {
public:
    unsigned char _pad_0[8];
    classANM_SPR *mpSpr0;           // +0x8
    classANM_SPR *mpSpr1;           // +0xc
    unsigned char _pad_10[0xc];
    unsigned char mCnt;             // +0x1c
    unsigned char _pad_1d[7];
    signed char mDif_num;           // +0x24
    unsigned char _pad_25;
    signed char mMenu_num;          // +0x26
    unsigned char _pad_27;
    signed char mMenu[7];           // +0x28
    signed char mDif[4];            // +0x2f
    void title_trans(unsigned char type, unsigned char sel_id);
};

extern classCONFIGDATA Configdata;
extern TITLE_MENU_TBL DAT_00428350[];

void classTITLE_TASK::title_trans(unsigned char type, unsigned char sel_id)
{
    int i;

    switch (type) {
    case 0:
        break;
    case 1: {
        int a = mCnt - 128;
        a = a < 0 ? -a : a;
        mpSpr1->spr_gp_disp(0, 0, 0, 80, 0xfffff9, 3, (a << 24) | 0x808080, 256, 256, 0);
        if (Configdata.mRegion == 2)
            mpSpr0->spr_gp_disp(3, 0, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        else
            mpSpr0->spr_gp_disp(4, 0, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        break;
    }
    case 2: {
        int ivec[4];

        for (i = 0; i < mMenu_num; i++) {
            mpSpr1->get_spr_gp_size(ivec, DAT_00428350[mMenu[i]].spr_id, 0, -1);
            mpSpr1->spr_gp_disp(DAT_00428350[mMenu[i]].spr_id, 0, -(ivec[2] >> 1), 62 + i * 18, 0xfffff9, 3,
                                sel_id == i ? 0x80808080 : 0x40808080, 256, 256, 0);
        }
        break;
    }
    case 3: {
        int ivec[4];
        int ii;
        unsigned char dif_spr[4] = { 9, 10, 11, 8 };

        mpSpr1->get_spr_gp_size(ivec, 7, 0, -1);
        mpSpr1->spr_gp_disp(7, 0, -(ivec[2] >> 1), 62, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        for (ii = 0; ii < mDif_num; ii++) {
            mpSpr1->get_spr_gp_size(ivec, dif_spr[mDif[ii]], 0, -1);
            mpSpr1->spr_gp_disp(dif_spr[mDif[ii]], 0, -(ivec[2] >> 1), 94 + ii * 18, 0xfffff9, 3,
                                sel_id == ii ? 0x80808080 : 0x40808080, 256, 256, 0);
        }
        break;
    }
    case 4: {
        int ivec[4];

        mpSpr1->get_spr_gp_size(ivec, 12, 0, -1);
        mpSpr1->spr_gp_disp(12, 0, -(ivec[2] >> 1), 62, 0xfffff9, 3, 0x80808080, 256, 256, 0);
        mpSpr1->get_spr_gp_size(ivec, 13, 0, -1);
        mpSpr1->spr_gp_disp(13, 0, -(ivec[2] >> 1), 94, 0xfffff9, 3, sel_id == 0 ? 0x80808080 : 0x40808080, 256, 256, 0);
        mpSpr1->get_spr_gp_size(ivec, 14, 0, -1);
        mpSpr1->spr_gp_disp(14, 0, -(ivec[2] >> 1), 112, 0xfffff9, 3, sel_id == 1 ? 0x80808080 : 0x40808080, 256, 256, 0);
        break;
    }
    }
    mpSpr0->spr_gp_disp(2, 0, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256, 0);
}

#endif
