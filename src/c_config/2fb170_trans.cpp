// Recovered from c_config.cpp: trans at 0x2fb170, 616 bytes.
// classCONFIG::trans: == 0 keeps the u8 mask; nested switches

#ifndef RECOVERED_TRANS_CPP
#define RECOVERED_TRANS_CPP

// classCONFIG::trans (0x2fb170): per-frame drawing of the config screen.
// Waits for the fade-in sprite when the screen is just opening, then draws
// by sub mode: the category and item lists through select_trans, and in a
// category the item editors (brightness, screen position, or the
// confirmation with its window sprite and message).

class classANM_SPR;
class classMESSAGE;
class _CONFIG_MENU_TBL;

class _CONFIG_MENU_TBL {
public:
    signed char menu_id;
    signed char menu_type;
    short mess_id;
    short mess_id2;
    unsigned char _pad1_2[2];
    _CONFIG_MENU_TBL *pTbl;
};

class classSYSTEM {
public:
    unsigned char _pad_0[0x28];
    unsigned int mFlag;             // +0x28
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

class classCONFIG {
public:
    classANM_SPR *mpAnm_spr;
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    unsigned char mSub_rno2;
    unsigned char mSub_rno3;
    signed char mSel_category;
    signed char mSel_id;
    signed char mCategory_num;
    signed char mId_num;
    signed char mSel_result;
    unsigned char mTrans_flag;
    unsigned char mBeep_trg;
    unsigned char pad;
    short mNext_pos_x;
    short mBack_pos_x;
    unsigned char *mpData_buf_adr;
    _CONFIG_MENU_TBL *mpCategory_tbl;

    void trans(void);
    void select_trans(void);
    void category_trans(void);
    void bright_trans(void);
    void scrpos_trans(unsigned char);
};

extern classSYSTEM System;
extern classCONFIGDATA Configdata;
extern char Message[];
extern char Anm_obj[];

extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

#define MESS_FLAG (Configdata.mMess_type ? 3 : 0)
#define COL(a, b) (Configdata.mLanguage != 1 ? b : a)

void classCONFIG::trans(void)
{
    if (mTrans_flag == 0) {
        return;
    }
    if ((mTrans_flag & 1) && (System.mFlag & 0x10000)
        && spr_gp_disp((classANM_SPR *)Anm_obj, 5, 72, 0, 0, 0xfffff9, 2, 0x80808080, 256, 256, 0) != 1) {
        return;
    }
    switch (mSub_rno1) {
    case 0:
    case 1:
        if (mTrans_flag & 1) {
            select_trans();
        }
        break;
    case 2:
        if (mTrans_flag & 1) {
            category_trans();
        }
        switch (mpCategory_tbl[mSel_id].menu_id) {
        case 6:
            if (mTrans_flag & 2) {
                bright_trans();
            }
            break;
        case 7:
            if (mTrans_flag & 2) {
                scrpos_trans(1);
            }
            break;
        case 8:
            if (mTrans_flag & 2) {
                if (System.mFlag & 0x8000) {
                    spr_gp_disp(mpAnm_spr, 0, 8, 0, 0, 0xfffff9, 2, 0x80808080, 256, 256, 0);
                }
                mess_print((classMESSAGE *)Message, 679, MESS_FLAG, mBack_pos_x, 400, COL(136, 153) | 0xc00, 0xfffffc, 80);
            }
            break;
        }
        break;
    case 3:
        if (mTrans_flag & 1) {
            select_trans();
        }
        break;
    case 4:
        break;
    }
}

#endif
