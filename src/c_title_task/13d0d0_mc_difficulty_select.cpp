// Recovered from c_title_task.cpp: mc_difficulty_select at 0x13d0d0, 740 bytes.
// big10 clean C

#ifndef RECOVERED_MC_DIFFICULTY_SELECT_CPP
#define RECOVERED_MC_DIFFICULTY_SELECT_CPP

// classTITLE_TASK::mc_difficulty_select  0x13d0d0  (740 bytes)
// from c_title_task.cpp.  New game setup: asks for the difficulty, then
// (when unlocked) whether to play the second character, stores the
// choices and saves.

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

    int mc_difficulty_select();
};

class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
};

class classSAVEDATA {
public:
    void Save_SaveData(void);
};

extern classMESSAGE DAT_004f0830;
extern classSAVEDATA DAT_00551c00;
extern unsigned char DAT_0055140f;
extern unsigned int DAT_00551418;
extern unsigned int DAT_0055141c;
extern short DAT_004f573e;
extern short DAT_004f5742;
extern unsigned char DAT_004be304;
extern unsigned short DAT_004be338;
extern unsigned char DAT_005528c1;

// The player character kind is bits 4..7 of the save word.
static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

// The item level is 0 for the two main characters, 1 for kind 1 and 2 otherwise.
static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

int classTITLE_TASK::mc_difficulty_select()
{
    int ret = 1;
    int dif;

    switch (mSub_rno) {
    case 0:
        mSub_rno++;
        if (DAT_0055141c & 0x2000000) {
            if (DAT_00551418 & 0x1000)
                DAT_004f0830.set(71, DAT_0055140f ? 5 : 2, 0);
            else
                DAT_004f0830.set(70, DAT_0055140f ? 5 : 2, 0);
        } else {
            if (DAT_00551418 & 0x1000)
                DAT_004f0830.set(69, DAT_0055140f ? 5 : 2, 0);
            else
                DAT_004f0830.set(68, DAT_0055140f ? 5 : 2, 0);
        }
        break;
    case 1:
        if (DAT_004f5742)
            break;
        mSub_rno++;
        dif = DAT_004f573e - 1;
        if (dif < 0 || dif >= 4)
            dif = 0;
        DAT_004be304 = dif;
        break;
    case 2:
        if (DAT_00551418 & 0x8000) {
            mSub_rno++;
            DAT_004f0830.set(72, DAT_0055140f ? 5 : 2, 0);
        } else {
            mSub_rno = 4;
            DAT_005528c1 = 0;
        }
        break;
    case 3:
        if (DAT_004f5742)
            break;
        mSub_rno++;
        dif = DAT_004f573e - 1;
        if (dif < 0 || dif > 1)
            dif = 0;
        DAT_005528c1 = dif;
        break;
    case 4:
        mSub_rno = 0;
        if (pl_item_lv() == 0) {
            if (DAT_005528c1)
                DAT_004be338 = 6;
            else
                DAT_004be338 = 0;
        }
        DAT_00551c00.Save_SaveData();
        ret = 0;
        break;
    }
    return ret;
}

#endif
