// Recovered from area0b0.cpp: area0b0_prog at 0x39bb60, 2636 bytes.
// big10 clean C

#ifndef RECOVERED_AREA0B0_PROG_CPP
#define RECOVERED_AREA0B0_PROG_CPP

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *act_atr_check(unsigned char a0, unsigned char a1, unsigned char a2,
                                 unsigned char a3);
    ACT_ATR_PARAM *data_get(unsigned char a0, unsigned char a1, unsigned char a2);
};

class classAREA {
public:
    unsigned char mMode;            // +0x0
    int area_jump_req_set(unsigned char type, unsigned short no, unsigned char pos,
                          unsigned char fade);
};

class classMESSAGE {
public:
    int queue(short no, unsigned char pri, unsigned int flag);
    void queue_update(short no, unsigned char pri);
};

class classSCENARIO {
public:
    unsigned char item_check(unsigned char lv, unsigned int no);
};

extern classAREA Area;
extern classACT_ATR DAT_004e8080;
extern classSCENARIO DAT_00551c00;
extern classMESSAGE DAT_004f0830;
extern unsigned short DAT_004be338;
extern short DAT_004f5742;
extern unsigned short DAT_00552b30;
extern volatile unsigned int DAT_00552234;
extern unsigned int DAT_00552244;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern unsigned char DAT_0055140f;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Item_mess_queue(unsigned char no, int type, unsigned int flag);
void Call_Keyopen_SE(void);

static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

static inline unsigned char pl_item_lv(void)
{
    unsigned char lv;

    if (pl_kind_is_main()) {
        return 0;
    }
    if (((DAT_004be338 >> 4) & 0xf) == 1) {
        lv = 1;
    } else {
        lv = 2;
    }
    return lv;
}

#define ATR_ON(a, b, c) if ((pAtr = DAT_004e8080.data_get(a, b, c))) pAtr->mFlag |= 2
#define ATR_OFF(a, b, c) if ((pAtr = DAT_004e8080.data_get(a, b, c))) pAtr->mFlag &= ~2
#define PRI() (DAT_0055140f ? 3 : 0)

void area0b0_prog(classAREA *, int rno)
{
    ACT_ATR_PARAM *pAtr;
    unsigned char c;

    if (rno == 0) {
        se_call(0x200c00, 2816, 0, 0, 0, 0);
        if (DAT_00552b30 >= 450) {
            c = DAT_00552505;
            if (c == 64) {
                DAT_00552234 |= 0x100000;
            }
            c = *(volatile unsigned char *)&DAT_00552505;
            if (c < 64) {
                DAT_00552505 = 64;
                DAT_00552504 = 1;
                DAT_00552234 &= ~0x100000;
                DAT_00552234 &= ~0x200000;
                DAT_00552234 &= ~0x400000;
                DAT_00552234 &= ~0x800000;
                DAT_00552234 &= ~0x1000000;
                DAT_00552234 &= ~0x2000000;
            } else if (c == 64 && DAT_00552504 < 1) {
                DAT_00552504 = 1;
                DAT_00552234 &= ~0x2000000;
            }
            ATR_ON(5, 3, 255);
            ATR_ON(3, 3, 255);
            ATR_OFF(5, 4, 255);
        } else {
            c = DAT_00552505;
            if (c == 48) {
                DAT_00552234 |= 0x200000;
            }
            c = *(volatile unsigned char *)&DAT_00552505;
            if (c < 48) {
                DAT_00552505 = 48;
                DAT_00552504 = 2;
                DAT_00552234 &= ~0x100000;
                DAT_00552234 &= ~0x200000;
                DAT_00552234 &= ~0x400000;
                DAT_00552234 &= ~0x800000;
                DAT_00552234 &= ~0x1000000;
                DAT_00552234 &= ~0x2000000;
            } else if (c == 48 && DAT_00552504 < 2) {
                DAT_00552504 = 2;
                DAT_00552234 &= ~0x2000000;
            }
            ATR_ON(5, 3, 255);
            ATR_OFF(3, 3, 255);
            ATR_ON(5, 4, 255);
        }
        ATR_ON(3, 1, 255);
        ATR_OFF(5, 0, 255);
    } else {
        if (DAT_00552b30 >= 450) {
            switch (Area.mMode) {
            case 0:
                if (DAT_00552244 & 0x80) {
                    Area.mMode = 4;
                } else {
                    Area.mMode = 1;
                }
                break;
            case 1:
                if (DAT_00551c00.item_check(pl_item_lv(), 137)) {
                    Area.mMode = 2;
                }
                if (DAT_004e8080.act_atr_check(1, 5, 2, 255)) {
                    DAT_004f0830.queue_update(-1, 255);
                    Item_mess_queue(137, 1, 3);
                }
                break;
            case 2:
                if (DAT_004e8080.act_atr_check(1, 5, 2, 255)) {
                    DAT_00552244 |= 0x80;
                    DAT_004f0830.queue_update(-1, 255);
                    Item_mess_queue(137, 1, 1);
                    Area.mMode = 3;
                    Call_Keyopen_SE();
                }
                break;
            case 3:
                if (DAT_004f5742 == 0) {
                    Area.area_jump_req_set(1, 183, 0, 255);
                    Area.mMode = 4;
                }
                break;
            case 4:
            default:
                if (DAT_004e8080.act_atr_check(1, 5, 0, 255)) {
                    Area.area_jump_req_set(1, 183, 0, 255);
                }
                break;
            }
            if (DAT_00551c00.item_check(pl_item_lv(), 137) == 1) {
                ATR_ON(3, 2, 255);
                ATR_OFF(5, 1, 255);
            } else {
                ATR_OFF(3, 2, 255);
                ATR_ON(5, 1, 255);
            }
            if (DAT_004e8080.act_atr_check(1, 5, 1, 255)) {
                DAT_004f0830.queue(731, PRI(), 0);
            }
            if (DAT_004e8080.act_atr_check(1, 5, 4, 255)) {
                DAT_004f0830.queue(730, PRI(), 0);
            }
        } else {
            if (DAT_004e8080.act_atr_check(1, 5, 2, 255)) {
                DAT_004f0830.queue_update(-1, 255);
                DAT_004f0830.queue(726, PRI(), 2);
                DAT_004f0830.queue(137, PRI(), 2);
                DAT_004f0830.queue(727, PRI(), 0);
            }
            if (DAT_00552234 & 0x80000000) {
                ATR_ON(3, 2, 255);
                ATR_OFF(5, 1, 255);
            } else {
                ATR_OFF(3, 2, 255);
                ATR_ON(5, 1, 255);
            }
            if (DAT_004e8080.act_atr_check(1, 5, 1, 255)) {
                DAT_004f0830.queue(730, PRI(), 0);
            }
        }
        if (DAT_004e8080.act_atr_check(1, 5, 0, 255)) {
            DAT_004f0830.queue(730, PRI(), 0);
        }
    }
}

#endif
