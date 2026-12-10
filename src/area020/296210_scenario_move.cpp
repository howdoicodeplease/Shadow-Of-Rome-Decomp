// Recovered from area020.cpp: scenario_move at 0x296210, 528 bytes.
// group3 clean C

#ifndef RECOVERED_SCENARIO_MOVE_CPP
#define RECOVERED_SCENARIO_MOVE_CPP

struct ACT_ATR_DATA {
    unsigned char _pad_0[4];
    unsigned short m4;
};

class classACT_ATR {
public:
    ACT_ATR_DATA *data_get(unsigned char, unsigned char, unsigned char);
    ACT_ATR_DATA *act_atr_check(unsigned char, unsigned char, unsigned char, unsigned char);
};
class classAREA {
public:
    int area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
};
class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
};

extern classACT_ATR DAT_004e8080;
extern classAREA DAT_004ea0d0;
extern classMESSAGE DAT_004f0830;
extern short DAT_004be2e0;
extern short DAT_004f573e;
extern unsigned int DAT_00552240;
extern unsigned char DAT_0055140f;

#define JUMP_CHECK()                                         \
    if (DAT_004f573e == 5) {                                 \
        DAT_004ea0d0.area_jump_req_set(4, 15, 0, 255);       \
    }

int scenario_move()
{
    switch (DAT_004be2e0) {
    case 1:
        if (DAT_004e8080.act_atr_check(0, 5, 0, 255) && !(DAT_00552240 & 0x1000000)) {
            DAT_00552240 |= 0x1000000;
            ACT_ATR_DATA *p = DAT_004e8080.data_get(5, 0, 255);
            if (p) p->m4 |= 2;
            DAT_004f0830.set(3, DAT_0055140f ? 4 : 1, 0);
        }
        JUMP_CHECK();
        break;
    case 3:
        JUMP_CHECK();
        break;
    case 6:
        JUMP_CHECK();
        break;
    case 8:
        JUMP_CHECK();
        break;
    case 11:
        JUMP_CHECK();
        break;
    }
    return 0;
}

#endif
