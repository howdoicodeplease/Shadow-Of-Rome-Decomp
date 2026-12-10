// Recovered from c_omake_task.cpp: move_main_game at 0x3f9160, 732 bytes.
// omake demo page; tail if (rno1==1 && rno3==0) trans_top else trans

// classOMAKE_TASK::move_main_game at 0x3f9160, 732 bytes.

#ifndef RECOVERED_MOVE_MAIN_GAME_CPP
#define RECOVERED_MOVE_MAIN_GAME_CPP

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

struct OMAKE_TBL {
    short mFlag_no;                 // +0x0
    short mSpr_no;                  // +0x2
    short mDemo_no;                 // +0x4
    short mName;                    // +0x6
    short mMess;                    // +0x8
    short mMess_lock;               // +0xa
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
    signed char mSelect;            // +0xfbc
    unsigned char _pad_fbd[0xfc7 - 0xfbd];
    unsigned char mYes_no;          // +0xfc7
    void trans_top();
    void trans_game();
    void move_main_game();
};

extern OMAKE_TBL DAT_00494b50[];
extern classFADE_TASK DAT_00503b40;
extern classVRAM DAT_004ecd50;
extern classRESOURCE DAT_004bf9c0;
extern unsigned int DAT_004bd318;
extern unsigned char DAT_004ea14b;
extern unsigned int DAT_004ea168;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void classOMAKE_TASK::move_main_game()
{
    OMAKE_TBL *pOmake;
    unsigned int trg;
    int no;

    pOmake = &DAT_00494b50[mSelect];
    trg = DAT_004bd318;
    switch (mRno3) {
    case 0:
        if (DAT_00503b40.fade_check()) {
            break;
        }
        DAT_004ea14b = 0;
        no = pOmake->mDemo_no;
        mSpr.init();
        DAT_004ea168 &= ~0x8000;
        DAT_004ecd50.frame_free(9);
        DAT_004ecd50.frame_init(9);
        mfb4 = 0xb30000;
        DAT_004bf9c0.demo_data_load(12, no);
        mSpr.tex_data_set(DAT_004ecd50.get_tex_handle(9, (no << 16) + 0x1023));
        DAT_00503b40.fade_in(15, 0, 0, 255, 0xfffffd);
        mRno3 = 1;
        mYes_no = 0;
        break;
    case 1:
        if (trg & 2) {
            se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
            mRno3 = 2;
        } else if (trg & 1) {
            if (mYes_no == 0) {
                se_call(0x12000e00, (unsigned int)this, 0, 0, 0, 0);
                mRno0 = 1;
                mRno1 = 2;
                mRno2 = 0;
                mRno3 = 0;
            } else {
                se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
                mRno3 = 2;
            }
        } else if (trg & 0x30) {
            se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            mYes_no ^= 1;
        }
        break;
    case 2:
        if (!DAT_00503b40.fade_check()) {
            mRno0 = 1;
            mRno1 = 0;
            mRno2 = 0;
            mRno3 = 1;
        }
        break;
    }
    if (mRno1 == 1 && mRno3 == 0)
        trans_top();
    else
        trans_game();
}

#endif
