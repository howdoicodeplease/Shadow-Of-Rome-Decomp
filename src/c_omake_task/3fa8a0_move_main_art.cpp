// Recovered from c_omake_task.cpp: move_main_art at 0x3fa8a0, 2540 bytes.
// fable2 clean C

// Recovered from c_omake_task.cpp: move_main_art at 0x3fa8a0, 2540 bytes.
// classOMAKE_TASK::move_main_art: the art gallery of the extras menu. Steps
// 0 to 3 run the thumbnail pages (six pictures a page, eight pages), steps 4
// to 7 load and show one picture full screen and move to the next or the
// previous one.

#ifndef RECOVERED_MOVE_MAIN_ART_CPP
#define RECOVERED_MOVE_MAIN_ART_CPP

class classTEX_HANDLE;

class classANM_SPR {
public:
    int init();
    int tex_data_set(classTEX_HANDLE *pTex);
};

class classFADE_TASK {
public:
    int fade_in(unsigned short time, unsigned int a, unsigned int b, unsigned char c, unsigned int col);
    int fade_out(unsigned short time, unsigned int a, unsigned int b, unsigned char c, unsigned int col);
    unsigned int fade_check();
};

class classVRAM {
public:
    void frame_free(unsigned char no);
    void frame_init(unsigned char no);
    classTEX_HANDLE *get_tex_handle(unsigned char no, unsigned int id);
};

class classRESOURCE {
public:
    void demo_data_load(unsigned char type, unsigned char no);
};

class classBGM_TASK {
public:
    int bgm_fade_ck_all();
    void bgm_play_start(unsigned char, unsigned char, unsigned short, float, unsigned short, char *);
    void bgm_play_end_all(unsigned char no, float vol);
};

class classSYSTEM {
public:
    unsigned char _p0[0xb];
    unsigned char mb;               // +0x0b
    unsigned char _pc[0x1c];
    unsigned int mSystem_flg;       // +0x28
};

class classGAME {
public:
    unsigned char _p0[0x106];
    unsigned char mArt_bgm;         // +0x106, which of the three gallery tunes plays next
};

class classOMAKE_TASK {
public:
    unsigned char mRno0;            // +0x0
    unsigned char mRno1;            // +0x1
    unsigned char mRno2;            // +0x2
    unsigned char mRno3;            // +0x3
    unsigned char _pad_4[4];
    classANM_SPR mSpr;              // +0x8
    unsigned char _pad_9[0xfb4 - 9];
    unsigned int mfb4;              // +0xfb4
    classANM_SPR *mpSpr;            // +0xfb8
    unsigned char _pad_fbc[4];
    unsigned char mCol;             // +0xfc0
    unsigned char mRow;             // +0xfc1
    unsigned char mPage;            // +0xfc2
    unsigned char mPage_next;       // +0xfc3
    unsigned char mPic_no;          // +0xfc4
    unsigned char mPic_next;        // +0xfc5
    unsigned char _pad_fc6;
    unsigned char mYes_no;          // +0xfc7
    void trans_top();
    void trans_art();
    void trans_pic();
    void move_main_art();
};

extern unsigned short DAT_00494c40[];
extern classFADE_TASK DAT_00503b40;
extern classVRAM DAT_004ecd50;
extern classRESOURCE DAT_004bf9c0;
extern classBGM_TASK DAT_00555680;
extern classSYSTEM DAT_004ea140;
extern classGAME DAT_004be200;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004bd31c;
extern unsigned int DAT_004bd2fc;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void classOMAKE_TASK::move_main_art()
{
    unsigned int trg;
    unsigned int rep;
    unsigned int on;
    int no;
    unsigned short bgm;

    trg = DAT_004bd318;
    rep = DAT_004bd31c;
    on = DAT_004bd2fc;
    switch (mRno3) {
    case 0:
        if (DAT_00555680.bgm_fade_ck_all()) {
            break;
        }
        if (DAT_00503b40.fade_check()) {
            break;
        }
        DAT_004ea140.mb = 0;
        mpSpr->init();
        DAT_004ecd50.frame_free(3);
        DAT_004ecd50.frame_init(3);
        DAT_004bf9c0.demo_data_load(13, 0);
        mpSpr->tex_data_set(DAT_004ecd50.get_tex_handle(3, 0x1123));
        DAT_00503b40.fade_in(15, 0, 0, 255, 0xfffffd);
        mRno3 = 1;
        bgm = DAT_004be200.mArt_bgm * 2;
        DAT_00555680.bgm_play_start(0, 8, DAT_00494c40[bgm], 0.0f, DAT_00494c40[(unsigned short)(bgm + 1)], 0);
        DAT_004be200.mArt_bgm++;
        DAT_004be200.mArt_bgm %= 3;
        break;
    case 1:
        if (trg & 2) {
            se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
            DAT_00555680.bgm_play_end_all(1, 0.5f);
            mRno3 = 2;
        } else if (trg & 1) {
            se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
            mRno3 = 4;
        } else if (rep & 0x20) {
            if (mRow > 0) {
                mRow--;
                se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            }
        } else if (rep & 0x10) {
            if (mRow < 1) {
                mRow++;
                se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            }
        } else if (rep & 8) {
            if (mCol > 0) {
                mCol--;
                se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            }
        } else if (rep & 4) {
            if (mCol < 2) {
                mCol++;
                se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            }
        } else if (on & 0x400) {
            if (mPage > 0) {
                mPage_next = mPage - 1;
            } else {
                mPage_next = 7;
            }
            se_call(0x9000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
            mRno3 = 3;
        } else if (on & 0x800) {
            if (mPage < 7) {
                mPage_next = mPage + 1;
            } else {
                mPage_next = 0;
            }
            se_call(0x9000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
            mRno3 = 3;
        }
        break;
    case 2:
        if (DAT_00555680.bgm_fade_ck_all()) {
            break;
        }
        if (DAT_00503b40.fade_check()) {
            break;
        }
        mpSpr->init();
        DAT_004ecd50.frame_free(3);
        DAT_004ecd50.frame_init(3);
        DAT_004bf9c0.demo_data_load(12, 0);
        mpSpr->tex_data_set(DAT_004ecd50.get_tex_handle(3, 0x1023));
        mRno0 = 1;
        mRno1 = 0;
        mRno2 = 0;
        mRno3 = 1;
        DAT_00555680.bgm_play_start(0, 8, 238, 0.0f, 0xf000, 0);
        break;
    case 3:
        if (DAT_00503b40.fade_check()) {
            break;
        }
        DAT_00503b40.fade_in(15, 0, 0, 255, 0xfffffd);
        mPage = mPage_next;
        mRno3 = 1;
        break;
    case 4:
        if (DAT_00503b40.fade_check()) {
            break;
        }
        DAT_004ea140.mb = 0;
        no = mPic_no + 1;
        mSpr.init();
        DAT_004ea140.mSystem_flg &= ~0x8000;
        DAT_004ecd50.frame_free(9);
        DAT_004ecd50.frame_init(9);
        mfb4 = 0xb30000;
        DAT_004bf9c0.demo_data_load(13, no);
        mSpr.tex_data_set(DAT_004ecd50.get_tex_handle(9, (no << 16) + 0x1123));
        DAT_00503b40.fade_in(15, 0, 0, 255, 0xfffffd);
        mRno3 = 5;
        mYes_no = 0;
        break;
    case 5:
        if (trg & 2) {
            se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
            mRno3 = 6;
        } else if (on & 0x400) {
            if (mPic_no > 0) {
                mPic_next = mPic_no - 1;
            } else {
                mPic_next = 47;
            }
            se_call(0x9000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
            mRno3 = 7;
        } else if (on & 0x800) {
            if (mPic_no < 47) {
                mPic_next = mPic_no + 1;
            } else {
                mPic_next = 0;
            }
            se_call(0x9000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
            mRno3 = 7;
        }
        if (trg & 1) {
            mYes_no ^= 1;
        }
        break;
    case 6:
        if (DAT_00503b40.fade_check()) {
            break;
        }
        DAT_00503b40.fade_in(15, 0, 0, 255, 0xfffffd);
        mRno3 = 1;
        break;
    case 7:
        if (DAT_00503b40.fade_check()) {
            break;
        }
        DAT_004ea140.mb = 0;
        no = mPic_next + 1;
        mSpr.init();
        DAT_004ea140.mSystem_flg &= ~0x8000;
        DAT_004ecd50.frame_free(9);
        DAT_004ecd50.frame_init(9);
        mfb4 = 0xb30000;
        DAT_004bf9c0.demo_data_load(13, no);
        mSpr.tex_data_set(DAT_004ecd50.get_tex_handle(9, (no << 16) + 0x1123));
        DAT_00503b40.fade_in(15, 0, 0, 255, 0xfffffd);
        mPage = mPic_next / 6;
        mCol = mPic_next % 3;
        mRow = mPic_next / 3 % 2;
        mRno3 = 5;
        break;
    }
    mPic_no = mCol + mRow * 3 + mPage * 6;
    if (mRno3 == 0) {
        trans_top();
    } else if ((mRno3 & 0xff) < 5) {
        trans_art();
    } else {
        trans_pic();
    }
}

#endif
