// Recovered from c_config.cpp: select_category at 0x2faca0, 760 bytes.
// clean C; area check in a static inline with its own ret local

// classCONFIG::select_category at 0x2faca0 (c_config.cpp)
// Category menu: the first frame picks the operation table for the stage
// and counts the categories; then O opens the selected category (counting
// its items), X closes the menu (or jumps to the exit category) and up or
// down moves the cursor.

#ifndef RECOVERED_SELECT_CATEGORY_CPP
#define RECOVERED_SELECT_CATEGORY_CPP

class _CONFIG_MENU_TBL {
public:
    signed char menu_id;
    signed char menu_type;
    short mess_id;
    short mess_id2;
    unsigned char _pad1_2[2];
    _CONFIG_MENU_TBL *pTbl;
};

class classANM_SPR;

class classCONFIG {
public:
    int select_category(void);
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
};

class classPAD {
public:
    int input_data(int, unsigned int, unsigned int, int, int, int, unsigned char, unsigned int);
};

extern classPAD DAT_004bc400;
extern unsigned int DAT_004bd31c;
extern unsigned int DAT_004ecd30;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_00551401;
extern _CONFIG_MENU_TBL DAT_00466850[];
extern _CONFIG_MENU_TBL DAT_00466790[];
extern _CONFIG_MENU_TBL DAT_004667c0[];

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

static inline int area_check(void)
{
    unsigned int area;
    int ret = 0;

    if (DAT_004ecd30 & 1) {
        area = DAT_004be2e8 & 0xff0;
        if (area == 112 || area == 128 || area == 240 || area == 256 || area == 272 || area == 48)
            ret = 1;
    }
    return ret;
}

int classCONFIG::select_category(void)
{
    int i;
    int ret;
    unsigned int trg;

    ret = 0;
    trg = DAT_004bd31c;
    switch (mSub_rno2) {
    case 0:
        mSub_rno2++;
        mCategory_num = 0;
        i = area_check();
        if (i == 1)
            DAT_00466850[4].pTbl = DAT_004667c0;
        else
            DAT_00466850[4].pTbl = DAT_00466790;
        mpCategory_tbl = DAT_00466850;
        for (i = 0; mpCategory_tbl[i].menu_id >= 0; i++)
            mCategory_num++;
        break;
    case 1:
        if (trg & 1) {
            mpCategory_tbl = DAT_00466850[mSel_category].pTbl;
            mId_num = 0;
            for (i = 0; mpCategory_tbl[i].menu_id >= 0; i++)
                mId_num++;
            if (mpCategory_tbl->menu_id < 0)
                ret = 2;
            else if (mpCategory_tbl->menu_id == 16)
                ret = 3;
            else
                ret = 1;
        } else if (trg & 2) {
            ret = 2;
            se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
            if (DAT_00551401 != 1 && DAT_00466850[mSel_category].menu_id != 7) {
                for (i = 0; DAT_00466850[i].menu_id >= 0; i++) {
                    if (DAT_00466850[i].menu_id == 7) {
                        mSel_category = i;
                        ret = 0;
                        break;
                    }
                }
            }
        } else if (trg & 0x30) {
            se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            mSel_category = DAT_004bc400.input_data(mSel_category, 16, 32, mCategory_num - 1, 0, 1, 0, 0);
        }
        break;
    }
    return ret;
}

#endif
