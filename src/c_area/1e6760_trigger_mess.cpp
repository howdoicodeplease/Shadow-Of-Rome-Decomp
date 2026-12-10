// Recovered from c_area.cpp: trigger_mess at 0x1e6760, 964 bytes.
// action-trigger message; two file-local static inlines (mode get, list mess no) expanded several times in retail

// classAREA::trigger_mess  0x1e6760  (964 bytes)
// Shows the message of the action trigger the player stands in: the
// current line of its list is queued in the message window (with the
// voice/subtitle mode of its type), then the list position advances
// according to the trigger's play mode (stop at the end, loop, or loop
// once and mark the trigger as read).

#ifndef RECOVERED_TRIGGER_MESS_CPP
#define RECOVERED_TRIGGER_MESS_CPP

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x382 - 0x28];
    short mLife;                    // +0x382
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int, float (*)[4]);
};

struct ACT_ATR_PARAM {
    unsigned char m0;
    unsigned char mPlay_mode;       // +0x1
    unsigned char _pad_2[2];
    unsigned short mFlag;           // +0x4
    unsigned char _pad_6[0x60 - 6];
    signed char mList_no;           // +0x60
    signed char mMess_b[5];         // +0x61
    unsigned char mWin;             // +0x66
    unsigned char _pad_67;
    unsigned char mType;            // +0x68
    unsigned char _pad_69;
    short mMess_s[3];               // +0x6a
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *mess_check();
};

class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
};

class classCONFIGDATA {
public:
    unsigned char _pad_0[0xf];
    unsigned char mF;               // +0x0f
};

class classAREA {
public:
    unsigned char _pad_0[5];
    unsigned char m5;               // +0x5
    unsigned int trigger_mess(void);
};

extern classWORK_MAN DAT_004e69e0;
extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classCONFIGDATA Configdata;
extern unsigned int DAT_004ea16c;
extern short DAT_004e7cf4;

static inline int mess_mode_get(ACT_ATR_PARAM *pAp)
{
    if (pAp->mType == 0)
        return Configdata.mF ? 4 : 1;
    if (pAp->mType == 1)
        return Configdata.mF ? 3 : 0;
    if (pAp->mType == 2)
        return Configdata.mF ? 5 : 2;
    if (pAp->mType == 3)
        return Configdata.mF ? 7 : 6;
    if (pAp->mType == 4)
        return Configdata.mF ? 9 : 8;
    return 255;
}

static inline short mess_no_get(ACT_ATR_PARAM *pAp, unsigned char no)
{
    if (pAp != 0) {
        if (pAp->mType == 0)
            return pAp->mMess_b[no];
        return pAp->mMess_s[no];
    }
    return -1;
}

unsigned int classAREA::trigger_mess(void)
{
    classPLAYER *pPl;
    short list_no;
    ACT_ATR_PARAM *pAp;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    if (DAT_004ea16c & 0x40000000)
        return 0;
    if (DAT_004ea16c & 0x8000000)
        return 0;
    if (pPl == 0 || pPl->mLife < 0)
        return 0;
    if (pPl->mCondition & 0x400000000UL)
        return 0;
    pAp = DAT_004e8080.mess_check();
    if (pAp != 0) {
    if (pAp->mList_no < 3) {
        int mode = mess_mode_get(pAp);

        list_no = mess_no_get(pAp, pAp->mList_no);
        if (list_no >= 0 && (DAT_004e7cf4 <= 2 || (pAp->mFlag & 1))) {
            if (DAT_004f0830.set(list_no, mode, 0) >= 0)
                m5 = pAp->mWin;
        }
    }
    switch (pAp->mPlay_mode) {
    case 0:
        if (pAp->mList_no < 2) {
            pAp->mList_no++;
            if (mess_no_get(pAp, pAp->mList_no) < 0)
                pAp->mList_no--;
        }
        break;
    case 1:
        pAp->mList_no++;
        list_no = mess_no_get(pAp, pAp->mList_no);
        if (pAp->mList_no >= 3 || list_no < 0)
            pAp->mList_no = 0;
        break;
    case 2:
        pAp->mList_no++;
        list_no = mess_no_get(pAp, pAp->mList_no);
        if (pAp->mList_no >= 3 || list_no < 0) {
            pAp->mList_no = 0;
            pAp->mFlag |= 2;
        }
        break;
    }
    return 1;
    }
    return 0;
}

#endif
