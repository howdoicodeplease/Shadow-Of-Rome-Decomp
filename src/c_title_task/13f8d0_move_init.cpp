// Recovered from c_title_task.cpp: move_init at 0x13f8d0, 240 bytes.
// exact

#ifndef RECOVERED_MOVE_INIT_CPP
#define RECOVERED_MOVE_INIT_CPP

// classTITLE_TASK::move_init (0x13f8d0): resets the title menu state and
// picks the first title routine from the config flags.

class classCONFIGDATA {
public:
    unsigned char _pad_0[0x13];
    unsigned char m13;

    void config_update();
};

class classTASK_MODULE {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mCnt0;
    unsigned char mCnt1;
    unsigned char mCnt2;
    unsigned char mCnt3;
};

class classTITLE_TASK : public classTASK_MODULE {
public:
    void *mpAnm_spr;
    void *mpAnm_spr2;
    void *mpArea_jump_tbl;
    unsigned int *mpAnm_data;
    unsigned int *mpAnm_data2;
    short mTimer16;
    unsigned char mCnt8;
    unsigned char mCnt82;
    signed char mReturn_menu;
    unsigned char mTrans_flag;
    signed char mCursor_pos;
    signed char mCursor_pos_back;
    signed char mDifficulty_num;
    unsigned char mSub_rno;
    signed char mSel_menu_num;

    void move_init();
    void move_init_sub();
};

extern classCONFIGDATA Configdata;
extern unsigned char DAT_004be318;

void classTITLE_TASK::move_init()
{
    mTrans_flag = 0;
    mCnt8 = 0;
    mTimer16 = 0;
    mCursor_pos = 0;
    mSel_menu_num = 0;
    mSub_rno = 0;
    Configdata.config_update();
    move_init_sub();
    mRno0 = 1;
    mRno1 = 1;
    mRno2 = 0;
    mRno3 = 0;
    DAT_004be318 = 0;
    if (!(Configdata.m13 & 0x20)) {
        if (Configdata.m13 & 2) {
            Configdata.m13 &= ~2;
            if (Configdata.m13 & 8) {
                Configdata.m13 &= ~8;
                mRno0 = 1;
                mRno1 = 1;
                mRno2 = 0;
                mRno3 = 0;
            } else {
                mRno0 = 1;
                mRno1 = 2;
                mRno2 = 0;
                mRno3 = 0;
            }
        } else {
            mRno0 = 1;
            mRno1 = 5;
            mRno2 = 0;
            mRno3 = 0;
        }
    }
}

#endif
