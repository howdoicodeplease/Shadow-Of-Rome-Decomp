// Recovered from c_title_task.cpp: move_init_sub at 0x13f680, 580 bytes.
// big10 clean C

#ifndef RECOVERED_MOVE_INIT_SUB_CPP
#define RECOVERED_MOVE_INIT_SUB_CPP

// classTITLE_TASK::move_init_sub  0x13f680  (580 bytes)
// from c_title_task.cpp.  Builds the title menu: the difficulty list (with
// the unlocked ones) and the main menu entries, and puts the cursor on the
// entry the player came back from.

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

class classBATTLE_SELECT_TASK {
public:
    int get_battle_select_num(signed char no);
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
    unsigned char _pad_27;
    signed char mSel_menu[7];       // +0x28
    signed char mDifficulty[4];     // +0x2f

    void move_init_sub();
};

extern unsigned char DAT_004be2d8;
extern unsigned char DAT_004c4590;
extern unsigned char DAT_00551401;
extern unsigned int DAT_00551418;
extern unsigned int DAT_0055141c;
extern unsigned char DAT_00568d7c;
extern unsigned char DAT_00568d7d;
extern unsigned char DAT_00568d7e;
extern unsigned char DAT_00568d7f;
extern classBATTLE_SELECT_TASK DAT_00568d70;

void classTITLE_TASK::move_init_sub()
{
    mCursor_pos = 0;
    mSel_menu_num = 0;
    mDifficulty_num = 0;
    if (DAT_00551401 == 1)
        DAT_0055141c |= 0x2000000;
    if (DAT_0055141c & 0x2000000)
        mDifficulty[mDifficulty_num++] = 3;
    mDifficulty[mDifficulty_num++] = 0;
    mDifficulty[mDifficulty_num++] = 1;
    if (DAT_00551418 & 0x1000)
        mDifficulty[mDifficulty_num++] = 2;
    mSel_menu[mSel_menu_num] = 0;
    mSel_menu_num++;
    mSel_menu[mSel_menu_num] = 2;
    mSel_menu_num++;
    if (DAT_004be2d8 & 1)
        mCursor_pos = mSel_menu_num - 1;
    if (DAT_004be2d8 & 2) {
        mSel_menu[mSel_menu_num] = 1;
        mSel_menu_num++;
        mCursor_pos = 2;
    }
    if (DAT_00568d70.get_battle_select_num(-1)) {
        mSel_menu[mSel_menu_num] = 4;
        mSel_menu_num++;
        if (mReturn_menu == 4)
            mCursor_pos = mSel_menu_num - 1;
    }
    mSel_menu[mSel_menu_num] = 5;
    mSel_menu_num++;
    if (mReturn_menu == 5)
        mCursor_pos = mSel_menu_num - 1;
    DAT_004c4590 = 0;
    mSel_menu[mSel_menu_num] = 3;
    mSel_menu_num++;
    mCursor_pos_back = mCursor_pos;
    DAT_00568d7e = 0;
    DAT_00568d7f = 0;
    DAT_00568d7d = 0;
    DAT_00568d7c = 0;
}

#endif
