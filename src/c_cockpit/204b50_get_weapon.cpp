// Recovered from c_cockpit.cpp: get_weapon at 0x204b50, 612 bytes.
// get_weapon

#ifndef RECOVERED_GET_WEAPON_CPP
#define RECOVERED_GET_WEAPON_CPP

// classITEM_DISP::get_weapon at 0x204b50 (c_cockpit.cpp).

class classWORK_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x4cc];
    signed char m4cc;               // +0x4cc
};

struct WEAPON_ATTR {
    unsigned long long attr;
};

class classITEM_DISP {
public:
    int mItem_id[2][2];             // +0x00
    short mTimer[2][2];             // +0x10
    unsigned int mWork_id[2][2];    // +0x18
    unsigned char mFlag[2][2];      // +0x28
    void get_weapon(unsigned int item_id, unsigned int item_work_id);
};

extern classWORK_MAN DAT_004e69e0;
extern WEAPON_ATTR DAT_00434570[];
extern unsigned char DAT_00436170[];
extern unsigned char DAT_004ff944[];

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);

void classITEM_DISP::get_weapon(unsigned int item_id, unsigned int item_work_id)
{
    unsigned int hand_id;
    classPLAYER * pPl;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (!pPl) {
        return;
    }
    if (pPl->m4cc >= 3) {
        return;
    }
    switch (DAT_00434570[item_id & 0xff].attr & 3) {
    case 0:
        return;
    case 1:
        hand_id = 0;
        break;
    case 2:
        hand_id = 1;
        break;
    case 3:
        hand_id = 128;
        break;
    }
    switch (item_id & 0xf0000000) {
    case 0:
        mItem_id[1][hand_id & 0xf] = DAT_00436170[item_id & 0xff];
        mTimer[1][hand_id & 0xf] = 20;
        mWork_id[1][hand_id & 0xf] = item_work_id;
        DAT_004ff944[hand_id & 1] = hand_id & 1;
        if (hand_id == 128) {
            mItem_id[0][1] = -1;
            mTimer[0][1] = 0;
            mWork_id[0][1] = 0;
            mFlag[0][1] = 0;
            mItem_id[1][1] = -1;
            mTimer[1][1] = 0;
            mWork_id[1][1] = 0;
            mFlag[1][1] = 0;
        }
        break;
    case 0x80000000:
        mItem_id[1][hand_id & 0xf] = mItem_id[0][hand_id & 0xf] | 0x80000000;
        mTimer[1][hand_id & 0xf] = 20;
        mWork_id[1][hand_id & 0xf] = mWork_id[0][hand_id & 0xf];
        mItem_id[0][hand_id & 0xf] = -1;
        mTimer[0][hand_id & 0xf] = 0;
        mWork_id[0][hand_id & 0xf] = 0;
        mFlag[0][hand_id & 0xf] = 0;
        DAT_004ff944[hand_id & 1] = hand_id & 1;
        break;
    case 0x40000000:
        mItem_id[1][hand_id & 0xf] = mItem_id[0][hand_id & 0xf] | 0x40000000;
        mTimer[1][hand_id & 0xf] = 60;
        mWork_id[1][hand_id & 0xf] = mWork_id[0][hand_id & 0xf];
        mItem_id[0][hand_id & 0xf] = -1;
        mTimer[0][hand_id & 0xf] = 0;
        mWork_id[0][hand_id & 0xf] = 0;
        mFlag[0][hand_id & 0xf] = 0;
        DAT_004ff944[hand_id & 1] = hand_id & 1;
        break;
    case 0x20000000:
        DAT_004ff944[(item_id >> 16) & 1] = (item_id >> 20) & 0xf;
        break;
    }
}

#endif
