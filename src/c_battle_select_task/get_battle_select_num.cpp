#ifndef RECOVERED_BATTLE_SELECT_NUM_CPP
#define RECOVERED_BATTLE_SELECT_NUM_CPP

// Recovered from c_battle_select_task.cpp: get_battle_select_num at 0x3f7060,
// 136 bytes.  Counts the stages of the requested difficulty (or of every tier
// when difficulty is negative) whose _RANK_DAT::mClear is set.
//
//   for (ii = 0; ii < 4; ii++)
//       if (difficulty == ii || difficulty < 0)
//           for (pBtbl = battle_select_tbl; pBtbl->id >= 0; pBtbl++)
//               if (Configdata.mRank_data[ii][pBtbl->id].mClear) stg_num++;
//
// The tier test is `difficulty != ii && difficulty >= 0` (continue), not a
// zero test: the compiler compares the sign-extended difficulty against the
// loop counter in a3, so difficulty == ii selects that tier and a negative
// difficulty scans all four.  battle_select_tbl is _BATTLE_SELECT_TBL[30] at
// 0x494250 with a negative id sentinel; Configdata is at 0x551400 and its
// mRank_data is _RANK_DAT[4][48] at +0x20 (8 bytes each, mClear at +5).

struct _RANK_DAT {
    int mCheer_point;
    unsigned char mCheer_rank;
    unsigned char mClear;
    unsigned char pad[2];
};

class classCONFIGDATA {
public:
    unsigned char mVersion;
    unsigned char pad0[0x20 - 1];
    _RANK_DAT mRank_data[4][48];
};

extern classCONFIGDATA Configdata;

struct _BATTLE_SELECT_TBL {
    short id;
    unsigned short stg_id;
    short mess_id;
    unsigned short btl_area_no;
    unsigned short area_no;
    unsigned char door_no;
    unsigned char scene_no;
    unsigned short scenario_no;
    unsigned char memo_id;
    unsigned char memo_type;
};

extern _BATTLE_SELECT_TBL battle_select_tbl[];

class classBATTLE_SELECT_TASK {
public:
    signed char get_battle_select_num(signed char difficulty);
};

signed char classBATTLE_SELECT_TASK::get_battle_select_num(signed char difficulty)
{
    _BATTLE_SELECT_TBL *pBtbl;
    signed char stg_num = 0;
    int ii;
    for (ii = 0; ii < 4; ii++) {
        if (difficulty != ii && difficulty >= 0)
            continue;
        for (pBtbl = battle_select_tbl; pBtbl->id >= 0; pBtbl++) {
            if (Configdata.mRank_data[ii][pBtbl->id].mClear != 0)
                stg_num++;
        }
    }
    return stg_num;
}

#endif
