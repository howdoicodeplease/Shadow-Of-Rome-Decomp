// Recovered from c_cockpit.cpp: entry at 0x205440, 3148 bytes.
// classITEM_DISP::entry, group2

#ifndef RECOVERED_ENTRY_CPP
#define RECOVERED_ENTRY_CPP

// classITEM_DISP::entry at 0x205440 (c_cockpit.cpp)

class classWORK_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x02
};

class classCHARACTER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x02
};

class classWEAPON {
public:
    unsigned char _pad_0[0x380];
    short mDurability_max;         // +0x380
    short mDurability;             // +0x382
};

class classCOCKPIT {
public:
    void entry_number(unsigned int num, unsigned int pos_x, unsigned int pos_y, unsigned char type);
};

class classITEM_DISP {
public:
    unsigned int mItem_id[2][2];    // +0x00
    short mTimer[2][2];             // +0x10
    unsigned int mWork_id[2][2];    // +0x18
    unsigned char mFlag[2][2];      // +0x28
    unsigned char _pad_2c[8];
    float mRate;                    // +0x34
    void item_entry(float rate, unsigned int item_id, unsigned int pos_x, unsigned int pos_y, unsigned char unused, unsigned int fade_timer, unsigned int disp_flg);
    void entry(void);
};

struct WEAPON_ATTR {
    unsigned long long attr;
};

struct CKP_WORK {
    unsigned char mHand_item[2][8]; // +0x00, +0x08
    unsigned char _pad_10[0x43ce];
    signed char mKey_x;             // +0x43de
};

extern CKP_WORK Cockpit;
extern WEAPON_ATTR DAT_00434570[];
extern unsigned char DAT_00436270[];
extern int DAT_004e69e0;
extern classCHARACTER * DAT_004e6e60;
extern unsigned short DAT_004be2e8;
extern unsigned int posx_tbl[];
extern unsigned int posy_tbl[];
extern unsigned int num_posx_tbl[];
extern unsigned int num_posy_tbl[];

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);

#define WEP_ATTR(no) (DAT_00434570[DAT_00436270[no]].attr & 3)

void classITEM_DISP::entry(void)
{
    classWEAPON * wppointer;
    classCHARACTER * pChr = DAT_004e6e60;
    float icon_alpha;
    classPLAYER * pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);

    if ((pPl->mId & 0xf0) == 0x10) {
        if (mWork_id[1][0]) {
            switch (mItem_id[1][0] & 0xffffff00) {
            case 0:
                item_entry(mRate * (float)(40 - mTimer[1][0]) / 40.0f, mItem_id[1][0] & 0xff, posx_tbl[4] - Cockpit.mKey_x, posy_tbl[4], 0, mTimer[1][0], 0);
                break;
            case 0x80000000:
                item_entry(mRate * (float)(mTimer[1][0] + 20) / 40.0f, mItem_id[1][0] & 0xff, posx_tbl[4] - Cockpit.mKey_x, posy_tbl[4], 0, mTimer[1][0], 0x80000000);
                break;
            case 0x40000000:
                item_entry(mRate * (float)(mTimer[1][0] + 20) / 40.0f, mItem_id[1][0] & 0xff, posx_tbl[4] - Cockpit.mKey_x, posy_tbl[4], 0, mTimer[1][0], 0x40000000);
                break;
            }
        } else if ((wppointer = (classWEAPON *)mWork_id[0][0])) {
            int max;
            if ((max = wppointer->mDurability_max)) {
                if (max < wppointer->mDurability) {
                    wppointer->mDurability = max;
                }
                ((classCOCKPIT *)&Cockpit)->entry_number(wppointer->mDurability * 26 / wppointer->mDurability_max, num_posx_tbl[4] - Cockpit.mKey_x, num_posy_tbl[4], 0);
            }
            item_entry(mRate, mItem_id[0][0] & 0xff, posx_tbl[4] - Cockpit.mKey_x, posy_tbl[4], mFlag[0][0], 0, 0);
        }
        if (mWork_id[1][1]) {
            switch (mItem_id[1][1] & 0xffffff00) {
            case 0:
                item_entry(mRate * (float)(40 - mTimer[1][1]) / 40.0f, mItem_id[1][1] & 0xff, posx_tbl[5] - Cockpit.mKey_x, posy_tbl[5], 0, mTimer[1][1], 0);
                break;
            case 0x80000000:
                item_entry(mRate * (float)(mTimer[1][1] + 20) / 40.0f, mItem_id[1][1] & 0xff, posx_tbl[5] - Cockpit.mKey_x, posy_tbl[5], 0, mTimer[1][1], 0x80000000);
                break;
            case 0x40000000:
                item_entry(mRate * (float)(mTimer[1][1] + 20) / 40.0f, mItem_id[1][1] & 0xff, posx_tbl[5] - Cockpit.mKey_x, posy_tbl[5], 0, mTimer[1][1], 0x40000000);
                break;
            }
        } else if ((wppointer = (classWEAPON *)mWork_id[0][1])) {
            int max;
            if ((max = wppointer->mDurability_max)) {
                if (max < wppointer->mDurability) {
                    wppointer->mDurability = max;
                }
                ((classCOCKPIT *)&Cockpit)->entry_number(wppointer->mDurability * 26 / wppointer->mDurability_max, num_posx_tbl[5] - Cockpit.mKey_x, num_posy_tbl[5], 1);
            }
            item_entry(mRate, mItem_id[0][1] & 0xff, posx_tbl[5] - Cockpit.mKey_x, posy_tbl[5], mFlag[0][1], 0, 0);
        }
    } else if (DAT_004be2e8 != 55) {
        if (mWork_id[1][0]) {
            switch (mItem_id[1][0] & 0xffffff00) {
            case 0:
                icon_alpha = mRate * (float)(40 - mTimer[1][0]) / 40.0f;
                if (WEP_ATTR(Cockpit.mHand_item[1][0]) == 3) {
                    item_entry(icon_alpha, mItem_id[1][0] & 0xff, posx_tbl[2], posy_tbl[2], 0, mTimer[1][0], 0);
                } else {
                    item_entry(icon_alpha, mItem_id[1][0] & 0xff, posx_tbl[0], posy_tbl[0], 0, mTimer[1][0], 0);
                }
                break;
            case 0x80000000:
                icon_alpha = mRate * (float)(mTimer[1][0] + 20) / 40.0f;
                if (WEP_ATTR(Cockpit.mHand_item[1][0]) == 3) {
                    item_entry(icon_alpha, mItem_id[1][0] & 0xff, posx_tbl[2], posy_tbl[2], 0, mTimer[1][0], 0x80000000);
                } else {
                    item_entry(icon_alpha, mItem_id[1][0] & 0xff, posx_tbl[0], posy_tbl[0], 0, mTimer[1][0], 0x80000000);
                }
                break;
            case 0x40000000:
                icon_alpha = mRate * (float)(mTimer[1][0] + 20) / 40.0f;
                if (WEP_ATTR(Cockpit.mHand_item[1][0]) == 3) {
                    item_entry(icon_alpha, mItem_id[1][0] & 0xff, posx_tbl[2], posy_tbl[2], 0, mTimer[1][0], 0x40000000);
                } else {
                    item_entry(icon_alpha, mItem_id[1][0] & 0xff, posx_tbl[0], posy_tbl[0], 0, mTimer[1][0], 0x40000000);
                }
                break;
            }
        } else if ((wppointer = (classWEAPON *)mWork_id[0][0])) {
            int max;
            if ((max = wppointer->mDurability_max)) {
                if (max < wppointer->mDurability) {
                    wppointer->mDurability = max;
                }
                if (WEP_ATTR(Cockpit.mHand_item[0][0]) != 3) {
                    if (pChr->mId == 3 || pChr->mId == 10) {
                        ((classCOCKPIT *)&Cockpit)->entry_number(wppointer->mDurability * 26 / wppointer->mDurability_max, num_posx_tbl[3], num_posy_tbl[3], 0);
                    } else {
                        ((classCOCKPIT *)&Cockpit)->entry_number(wppointer->mDurability * 26 / wppointer->mDurability_max, num_posx_tbl[0], num_posy_tbl[0], 0);
                    }
                } else {
                    ((classCOCKPIT *)&Cockpit)->entry_number(wppointer->mDurability * 56 / wppointer->mDurability_max, num_posx_tbl[2], num_posy_tbl[2], 2);
                }
            }
            if (WEP_ATTR(Cockpit.mHand_item[0][0]) == 3) {
                item_entry(mRate, mItem_id[0][0] & 0xff, posx_tbl[2], posy_tbl[2], mFlag[0][0], 0, 0);
            } else if (pChr->mId == 3 || pChr->mId == 10) {
                item_entry(mRate, mItem_id[0][0] & 0xff, posx_tbl[3], posy_tbl[3], mFlag[0][0], 0, 0);
            } else {
                item_entry(mRate, mItem_id[0][0] & 0xff, posx_tbl[0], posy_tbl[0], mFlag[0][0], 0, 0);
            }
        }
        if (WEP_ATTR(Cockpit.mHand_item[0][0]) != 3 && WEP_ATTR(Cockpit.mHand_item[1][0]) != 3) {
            if (mWork_id[1][1]) {
                switch (mItem_id[1][1] & 0xffffff00) {
                case 0:
                    item_entry(mRate * (float)(40 - mTimer[1][1]) / 40.0f, mItem_id[1][1] & 0xff, posx_tbl[1], posy_tbl[1], 0, mTimer[1][1], 0);
                    break;
                case 0x80000000:
                    item_entry(mRate * (float)(mTimer[1][1] + 20) / 40.0f, mItem_id[1][1] & 0xff, posx_tbl[1], posy_tbl[1], 0, mTimer[1][1], 0x80000000);
                    break;
                case 0x40000000:
                    item_entry(mRate * (float)(mTimer[1][1] + 20) / 40.0f, mItem_id[1][1] & 0xff, posx_tbl[1], posy_tbl[1], 0, mTimer[1][1], 0x40000000);
                    break;
                }
            } else if (pChr->mId == 3 || pChr->mId == 10) {
                return;
            } else if ((wppointer = (classWEAPON *)mWork_id[0][1])) {
                int max;
                if ((max = wppointer->mDurability_max)) {
                    if (max < wppointer->mDurability) {
                        wppointer->mDurability = max;
                    }
                    ((classCOCKPIT *)&Cockpit)->entry_number(wppointer->mDurability * 26 / wppointer->mDurability_max, num_posx_tbl[1], num_posy_tbl[1], 1);
                }
                item_entry(mRate, mItem_id[0][1] & 0xff, posx_tbl[1], posy_tbl[1], mFlag[0][1], 0, 0);
            }
        }
    }
}

#endif
