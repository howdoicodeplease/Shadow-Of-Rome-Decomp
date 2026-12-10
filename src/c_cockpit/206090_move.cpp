// Recovered from c_cockpit.cpp: move at 0x206090, 944 bytes.
// move

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

// classITEM_DISP::move at 0x206090 (c_cockpit.cpp)

#ifndef RECOVERED_ITEM_DISP_MOVE_CPP
#define RECOVERED_ITEM_DISP_MOVE_CPP

struct WEAPON_ATTR {
    unsigned long long attr;
};

class classITEM_DISP {
public:
    int mItem_id[2][2];             // +0x00
    short mTimer[2][2];             // +0x10
    unsigned int mWork_id[2][2];    // +0x18
    unsigned char mFlag[2][2];      // +0x28
    unsigned char move(void);
};

struct CKP_WORK {
    unsigned char mHand_item[2][8]; // +0x00, +0x08
};

extern CKP_WORK Cockpit;
extern WEAPON_ATTR DAT_00434570[];
extern unsigned char DAT_00436270[];

#define WEP_ATTR(no) (DAT_00434570[DAT_00436270[no]].attr & 3)

unsigned char classITEM_DISP::move(void)
{
    if (mWork_id[1][0]) {
        switch (mItem_id[1][0] & 0xffffff00) {
        case 0:
            mTimer[1][0]--;
            if (mTimer[1][0] == 0) {
                mItem_id[0][0] = mItem_id[1][0];
                mTimer[0][0] = mTimer[1][0];
                mWork_id[0][0] = mWork_id[1][0];
                mFlag[0][0] = mFlag[1][0];
                mItem_id[1][0] = -1;
                mTimer[1][0] = 0;
                mWork_id[1][0] = 0;
                mFlag[1][0] = 0;
            }
            if (WEP_ATTR(Cockpit.mHand_item[1][0]) == 3 && mTimer[1][0] == 0) {
                mItem_id[0][1] = mItem_id[1][0];
                mTimer[0][1] = mTimer[1][0];
                mWork_id[0][1] = mWork_id[1][0];
                mFlag[0][1] = mFlag[1][0];
                mItem_id[1][1] = -1;
                mTimer[1][1] = 0;
                mWork_id[1][1] = 0;
                mFlag[1][1] = 0;
            }
            break;
        case 0x80000000:
            mTimer[1][0]--;
            if (mTimer[1][0] == 0) {
                mItem_id[1][0] = -1;
                mTimer[1][0] = 0;
                mWork_id[1][0] = 0;
                mFlag[1][0] = 0;
            }
            if (WEP_ATTR(Cockpit.mHand_item[1][0]) == 3 && mTimer[1][0] == 0) {
                mItem_id[0][1] = mItem_id[1][0];
                mTimer[0][1] = mTimer[1][0];
                mWork_id[0][1] = mWork_id[1][0];
                mFlag[0][1] = mFlag[1][0];
                mItem_id[1][1] = -1;
                mTimer[1][1] = 0;
                mWork_id[1][1] = 0;
                mFlag[1][1] = 0;
            }
            break;
        case 0x40000000:
            mTimer[1][0]--;
            if (mTimer[1][0] == 0) {
                mItem_id[1][0] = -1;
                mTimer[1][0] = 0;
                mWork_id[1][0] = 0;
                mFlag[1][0] = 0;
            }
            if (WEP_ATTR(Cockpit.mHand_item[1][0]) == 3 && mTimer[1][0] == 0) {
                mItem_id[0][1] = mItem_id[1][0];
                mTimer[0][1] = mTimer[1][0];
                mWork_id[0][1] = mWork_id[1][0];
                mFlag[0][1] = mFlag[1][0];
                mItem_id[1][1] = -1;
                mTimer[1][1] = 0;
                mWork_id[1][1] = 0;
                mFlag[1][1] = 0;
            }
            break;
        }
    }
    if (WEP_ATTR(Cockpit.mHand_item[0][0]) != 3 && WEP_ATTR(Cockpit.mHand_item[1][0]) != 3 && mWork_id[1][1]) {
        switch (mItem_id[1][1] & 0xffffff00) {
        case 0:
            mTimer[1][1]--;
            if (mTimer[1][1] == 0) {
                mItem_id[0][1] = mItem_id[1][1];
                mTimer[0][1] = mTimer[1][1];
                mWork_id[0][1] = mWork_id[1][1];
                mFlag[0][1] = mFlag[1][1];
                mItem_id[1][1] = -1;
                mTimer[1][1] = 0;
                mWork_id[1][1] = 0;
                mFlag[1][1] = 0;
            }
            break;
        case 0x80000000:
            mTimer[1][1]--;
            if (mTimer[1][1] == 0) {
                mItem_id[1][1] = -1;
                mTimer[1][1] = 0;
                mWork_id[1][1] = 0;
                mFlag[1][1] = 0;
            }
            break;
        case 0x40000000:
            mTimer[1][1]--;
            if (mTimer[1][1] == 0) {
                mItem_id[1][1] = -1;
                mTimer[1][1] = 0;
                mWork_id[1][1] = 0;
                mFlag[1][1] = 0;
            }
            break;
        }
    }
    return 1;
}

#endif

#endif
