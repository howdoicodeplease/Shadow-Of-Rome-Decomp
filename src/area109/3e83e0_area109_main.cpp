// Recovered from area109.cpp: area109_main at 0x3e83e0, 300 bytes.
// area109_main: element-wise vector init, inner single-case switch

#ifndef RECOVERED_AREA109_MAIN_CPP
#define RECOVERED_AREA109_MAIN_CPP

// area109_main (0x3e83e0): per-frame main of area 109. Keeps two ambient
// sound sources playing at fixed positions; in event 1 it runs the area
// check, and in event 0 it advances the scenario to event 1 and shows
// message 20.

class classAREA;
class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
};
class classSAVEDATA {
public:
    void set_scene_no(unsigned short, unsigned short);
};

extern classSAVEDATA DAT_00551c00;
extern classMESSAGE DAT_004f0830;
extern short DAT_004be2e0;
extern unsigned short DAT_004be2e8;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void area109_check_sub(classAREA *);

void area109_main(classAREA * pArea)
{
    float pos0[4];
    float pos1[4];
    unsigned short next;

    pos0[0] = -1000.0f;
    pos0[1] = 0.0f;
    pos0[2] = 850.0f;
    pos0[3] = 1.0f;
    pos1[0] = 950.0f;
    pos1[1] = -20.0f;
    pos1[2] = 370.0f;
    pos1[3] = 1.0f;

    se_call(0x2c0c00, 0x1091, pos0, 4, 0, 0);
    se_call(0x1100c00, 0x1092, pos1, 4, 0, 0);
    switch (DAT_004be2e0) {
    case 0:
        switch (DAT_004be2e0) {
        case 0:
            next = 1;
            break;
        }
        DAT_00551c00.set_scene_no(DAT_004be2e8, next);
        DAT_004be2e0 = next;
        DAT_004f0830.set(20, 0xff, 0);
        break;
    case 1:
        area109_check_sub(pArea);
        break;
    }
}

#endif
