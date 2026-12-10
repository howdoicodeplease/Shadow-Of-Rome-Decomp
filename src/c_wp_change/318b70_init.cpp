// Recovered from c_wp_change.cpp: init at 0x318b70, 1120 bytes.
// classWP_CHANGE::init

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// Recovered from c_wp_change.cpp: init at 0x318b70, 1120 bytes.
// classWP_CHANGE::init: sets up the forced weapon change of a stage. It
// finds the stage's change list, counts its entries, clears the carried
// items of all four players and puts the listed weapons in the player's
// hands (or, for the type 16 list, in the saved data).

#ifndef RECOVERED_WP_CHANGE_INIT_CPP
#define RECOVERED_WP_CHANGE_INIT_CPP

class classSAVEDATA;

struct WEP_CHG_PARAM {
    unsigned char mId;              // +0x0
    unsigned char mKind;            // +0x1
    unsigned char _pad_2[2];
};

struct WEP_CHG_LIST {
    WEP_CHG_PARAM *pParam;          // +0x0
    unsigned char mType;            // +0x4
    unsigned char _pad_5;
    unsigned short m6;              // +0x6
    unsigned short m8;              // +0x8
    unsigned char _pad_a[6];
};

struct WEP_CHG_TBL {
    WEP_CHG_LIST *pList;            // +0x0
    unsigned short mStage_no;       // +0x4
    unsigned char _pad_6[2];
};

struct WPCHG_EQUIP_LIST {
    WEP_CHG_PARAM *pSel_wep;
    WEP_CHG_PARAM *(pWep[8]);
    short Wep_num;
    unsigned char _pad136_2[2];
};

struct WEP_TBL {
    short m0;
    unsigned char _pad_2[38];
};

struct PL_EQUIP {
    short mId;                      // +0x0
    short mKind;                    // +0x2
    unsigned char _pad_4[2];
    unsigned short m6;              // +0x6
};

struct PL_DATA {
    unsigned short mType;           // +0x00
    unsigned char _pad_2[0x1a];
    PL_EQUIP mEquip[13];            // +0x1c
    unsigned char _pad_84[4];
};

struct GAME {
    unsigned char _pad_0[0xe8];
    unsigned short mStage_no;       // +0x0e8
    unsigned short mea;             // +0x0ea
    unsigned char _pad_ec[9];
    unsigned char mf5;              // +0x0f5
    unsigned char _pad_f6[6];
    unsigned char mfc;              // +0x0fc
    unsigned char _pad_fd;
    unsigned char mWep_chg_no;      // +0x0fe
    unsigned char _pad_ff[0x138 - 0xff];
    PL_DATA mPl[4];                 // +0x138
    short m358;                     // +0x358
    short m35a;                     // +0x35a
    unsigned char _pad_35c[5];
    unsigned char m361;             // +0x361
};

class classSYSTEM {
public:
    unsigned char _p0[0xb];
    unsigned char m0b;              // +0x0b
    unsigned char _p1[0x28 - 0xc];
    unsigned int mSystem_flg;       // +0x28
    unsigned int mStatus_flg;       // +0x2c
};

extern GAME DAT_004be200;
extern classSYSTEM System;
extern WEP_CHG_TBL DAT_0046b170[];
extern WEP_TBL DAT_00451fc0[];
extern int DAT_00551c00;

extern "C" void Save_SaveData(classSAVEDATA *);

inline void save_main_wep_set(unsigned char id)
{
    if (id != 255) {
        DAT_004be200.mPl[0].mType = id;
        DAT_004be200.m361 = id;
    }
}

inline void save_sub_wep_set(unsigned char id, unsigned char kind)
{
    if (id != 255) {
        DAT_004be200.m35a = id;
        DAT_004be200.mPl[0].mEquip[12].m6 = DAT_00451fc0[id].m0;
    } else {
        DAT_004be200.m35a = -1;
        DAT_004be200.mPl[0].mEquip[12].m6 = 0xffff;
    }
    DAT_004be200.mPl[0].mEquip[12].mKind = kind;
    DAT_004be200.mPl[0].mEquip[12].mId = DAT_004be200.m35a;
}

inline void pl_equip_set(int no, unsigned char kind, unsigned char id)
{
    if (id != 255) {
        DAT_004be200.mPl[0].mEquip[no].mId = id;
        DAT_004be200.mPl[0].mEquip[no].mKind = kind;
        DAT_004be200.mPl[0].mEquip[no].m6 = DAT_00451fc0[id].m0;
    }
}

inline bool pl_type_normal(int type)
{
    bool ret = true;

    if (type != 0 && type != 3) {
        ret = false;
    }
    return ret;
}

inline int pl_type_get(int no)
{
    int type = (DAT_004be200.mPl[no].mType >> 4) & 0xf;

    return pl_type_normal(type) ? 0 : (type == 1 ? 1 : 2);
}

class classWP_CHANGE {
public:
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    unsigned char mSub_rno2;
    unsigned char mSub_rno3;
    signed char mParam_num;
    unsigned char _pad135_3[3];
    WPCHG_EQUIP_LIST mWep_list[4];
    WEP_CHG_LIST *mpList;           // +0xa8
    WEP_CHG_PARAM *mpParam;         // +0xac
    unsigned char mChg_wep_id[4];   // +0xb0
    unsigned char mChg_wep_kind[4]; // +0xb4

    unsigned char equip_ex_armor();

    void chg_wep_set(int no, unsigned char id, unsigned char kind)
    {
        mChg_wep_id[no] = id;
        mChg_wep_kind[no] = kind;
    }

    int init();
};

int classWP_CHANGE::init()
{
    WEP_CHG_TBL *pTbl;
    WEP_CHG_LIST *pList;
    unsigned char no;
    WEP_CHG_PARAM *pParam;
    WEP_CHG_PARAM *p;
    signed char num;
    int j = 0;
    int i;

    System.m0b = 1;
    mSub_rno0 = 0;
    mSub_rno1 = 0;
    mSub_rno2 = 0;
    mSub_rno3 = 0;
    // the stage's list; the table has no end mark, so a stage without one
    // is not expected here
    no = (DAT_004be200.mWep_chg_no & 0xf0) >> 4;
    pTbl = DAT_0046b170;
    while (pTbl) {
        if (pTbl->mStage_no == DAT_004be200.mStage_no) {
            pList = pTbl->pList;
            pList += no;
            break;
        }
        pTbl++;
    }
    mpList = pList;
    if (!mpList) {
        return 0;
    }
    for (j = 0; j < 4; j++) {
        mWep_list[j].pSel_wep = 0;
        mWep_list[j].Wep_num = 0;
    }
    pParam = mpList->pParam;
    num = 0;
    p = pParam;
    while (p->mId != 254) {
        p++;
        num++;
    }
    mParam_num = num;
    if (mParam_num > (DAT_004be200.mWep_chg_no & 0xf) * 3) {
        pParam += (DAT_004be200.mWep_chg_no & 0xf) * 3;
    }
    mSub_rno0 = 4;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 13; j++) {
            DAT_004be200.mPl[i].mEquip[j].mId = -1;
            DAT_004be200.mPl[i].mEquip[j].mKind = 0;
            DAT_004be200.mPl[i].mEquip[j].m6 = 0xffff;
        }
        if ((unsigned char)pl_type_get(i) == 1) {
            DAT_004be200.mPl[i].mEquip[12].mId = DAT_004be200.m35a;
            DAT_004be200.mPl[i].mEquip[12].mKind = 0;
            DAT_004be200.mPl[i].mEquip[12].m6 = 0xffff;
        }
    }
    DAT_004be200.mfc = 0;
    chg_wep_set(1, pParam[0].mId, pParam[0].mKind);
    chg_wep_set(0, pParam[1].mId, pParam[1].mKind);
    chg_wep_set(3, pParam[2].mId, pParam[2].mKind);
    if (mpList->mType == 16) {
        save_main_wep_set(mChg_wep_id[1]);
        save_sub_wep_set(mChg_wep_id[3], mChg_wep_kind[3]);
        Save_SaveData((classSAVEDATA *)&DAT_00551c00);
    } else {
        equip_ex_armor();
        pl_equip_set(0, mChg_wep_kind[1], mChg_wep_id[1]);
        pl_equip_set(1, mChg_wep_kind[0], mChg_wep_id[0]);
        pl_equip_set(10, mChg_wep_kind[3], mChg_wep_id[3]);
    }
    System.mStatus_flg |= 0x1000000;
    DAT_004be200.mea = mpList->m6;
    DAT_004be200.mf5 = mpList->m8;
    return 1;
}

#endif

#endif
