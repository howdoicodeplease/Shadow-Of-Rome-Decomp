// Recovered from c_savedata.cpp: reset at 0x2f22d0, 376 bytes.
// exact; classSAVEDATA::reset with emit_types DWARF layout

#ifndef RECOVERED_RESET_CPP
#define RECOVERED_RESET_CPP

class BRIEFING_MEMO_DATA;
class CAREERNUM;
class PL_CMN_DATA;
class PL_EQIP_WEP;
class SALNUM;
class classSCENARIO;

// class SALNUM, DWARF record 0x56ee9
class SALNUM {
public:
    unsigned short num;
};
// class classSCENARIO, DWARF record 0x5ce2a
class classSCENARIO {
public:
    int mGold[4];
    unsigned char mItem[4][256];
    SALNUM mSalvo_num[256];
    unsigned char mItem_1st_use[32];
    unsigned int mEvent_flag[8];
    unsigned int mMission_flag[2];
    unsigned int mDoor_flag[3];
    unsigned int mBreak_flag[16];
    unsigned int mWep_set_flag[128];
    unsigned int mContinue_point[8];
    unsigned int mUsed_flag[16];
    unsigned char mMemo_type;
    unsigned char mMemo_id;
    unsigned short pad16;
    unsigned char mMes_cnt[32];
    unsigned char mNpc_cnt[32];
    unsigned int mArea_flag[2];
    unsigned char mItem_sort[256];
    unsigned char mItem_sort_num;
    unsigned char _pad1_3[3];
    void item_init();
};
// class PL_EQIP_WEP, DWARF record 0x57a92
class PL_EQIP_WEP {
public:
    short id;
    unsigned short kind;
    unsigned short padding;
    unsigned short life;
};
// class PL_CMN_DATA, DWARF record 0x5d953
class PL_CMN_DATA {
public:
    unsigned short id;
    unsigned short kind;
    unsigned short type;
    unsigned char _pad3_2[2];
    unsigned long condition;
    short life;
    short life_max;
    short vital;
    short vital_max;
    signed char carry_flag;
    signed char torch_flag;
    signed char arrow_flag;
    signed char muteki_flag;
    PL_EQIP_WEP equip_wep[13];
    unsigned char _pad4_4[4];
};
// class BRIEFING_MEMO_DATA, DWARF record 0x686c9
class BRIEFING_MEMO_DATA {
public:
    signed char kind;
    signed char win_term;
    signed char lose_term;
    signed char important;
};
// class CAREERNUM, DWARF record 0x67874
class CAREERNUM {
public:
    unsigned int num;
};
// class classSAVEDATA, DWARF record 0x59da7
class classSAVEDATA : public classSCENARIO {
public:
    unsigned char mGame_mode;
    unsigned char Pad1;
    signed char mCheer_rank;
    unsigned char mDoor_type;
    unsigned int mPlay_time;
    unsigned int mKill_count;
    int mCheer_point;
    int mCheer_point_sum;
    unsigned char mPl_id;
    unsigned char mPl_kind;
    unsigned char mPl_type;
    unsigned char _pad2_1[1];
    short mArea_no;
    short mDoor_no;
    short mPopularity;
    short mVitality;
    short mPower;
    short mTechnique;
    short mBgm_default_id[4];
    unsigned short mBgm_default_vol[4];
    short mPos_x;
    short mPos_y;
    short mPos_z;
    unsigned short mDir_y;
    PL_CMN_DATA mPlayer[4];
    BRIEFING_MEMO_DATA mBreafing_memo;
    unsigned int mPerson_new_flag;
    unsigned char mSelect_pl_id[4];
    unsigned char mSelect_pl_hair[4];
    unsigned char mDifficulty;
    unsigned char mCostume;
    unsigned char mLap;
    unsigned char mNando_select;
    unsigned short mFreebattle_clear_flag;
    unsigned short pad16;
    unsigned int reserve[154];
    unsigned short mScenario_no;
    unsigned short Area_sce_type[256];
    unsigned char _pad5_2[2];
    CAREERNUM Career[138];
    unsigned char _pad6_4[4];
    void reset();
    void pl_reset();
};


extern "C" void *memset(void *, int, unsigned int);
extern unsigned char DAT_004be561;
extern short DAT_004be55a;

void classSAVEDATA::reset()
{
    unsigned char id;
    unsigned char kind;
    unsigned char type;

    id = mPl_id;
    kind = mPl_kind;
    type = mPl_type;
    memset(this, 0, sizeof(classSAVEDATA));
    mPl_id = id;
    mPl_kind = kind;
    mPl_type = type;
    mSelect_pl_id[1] = 16;
    mSelect_pl_hair[1] = 193;
    DAT_004be561 = 16;
    DAT_004be55a = 193;
    pl_reset();
    mBreafing_memo.kind = 0;
    mBreafing_memo.win_term = 0;
    mBreafing_memo.lose_term = 0;
    mBreafing_memo.important = 0;
    memset(mGold, 0, 16);
    item_init();
    memset(mSalvo_num, 0, 512);
    memset(mItem_1st_use, 0, 256);
    memset(mEvent_flag, 0, 32);
    memset(mMission_flag, 0, 8);
    memset(mArea_flag, 0, 8);
    memset(mDoor_flag, 0, 12);
    memset(mBreak_flag, 0, 64);
    memset(mMes_cnt, 0, 32);
    memset(mNpc_cnt, 0, 32);
    memset(mItem_sort, 0, 256);
    mItem_sort_num = 0;
    mMemo_type = 0;
    mMemo_id = 0;
    memset(mContinue_point, 0, 32);
    memset(mUsed_flag, 0, 64);
}

#endif
