// Recovered from area101.cpp: area101_main at 0x346e20, 500 bytes.
// exact

#ifndef RECOVERED_AREA101_MAIN_CPP
#define RECOVERED_AREA101_MAIN_CPP

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));

class classAREA;

class classSAVEDATA {
public:
    void set_scene_no(unsigned short, unsigned short);
};

class classMESSAGE {
public:
    void set(short, unsigned char, unsigned int);
};

extern classSAVEDATA DAT_00551c00;
extern classMESSAGE DAT_004f0830;
extern short DAT_004be2e0;
extern unsigned short DAT_004be2e8;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);
void area101_check_sub(classAREA *pArea);

void area101_main(classAREA *pArea)
{
    unsigned short ret;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR pos2;

    pos[0] = -1000.0f;
    pos[1] = 0.0f;
    pos[2] = 850.0f;
    pos[3] = 1.0f;
    pos2[0] = 950.0f;
    pos2[1] = -20.0f;
    pos2[2] = 370.0f;
    pos2[3] = 1.0f;
    se_call(0x2c0c00, 0x1011, pos, 4, 0, 0);
    se_call(0x1100c00, 0x1012, pos2, 4, 0, 0);
    switch (DAT_004be2e0) {
    case 2:
    case 5:
    case 8:
    case 11:
    case 14:
    case 17:
        switch (DAT_004be2e0) {
        case 2:
            ret = 3;
            break;
        case 5:
            ret = 6;
            break;
        case 8:
            ret = 9;
            break;
        case 11:
            ret = 12;
            break;
        case 14:
            ret = 15;
            break;
        case 17:
            ret = 18;
            break;
        }
        DAT_00551c00.set_scene_no(DAT_004be2e8, ret);
        DAT_004be2e0 = ret;
        DAT_004f0830.set(20, 255, 0);
        break;
    case 3:
    case 6:
    case 9:
    case 12:
    case 15:
    case 18:
        area101_check_sub(pArea);
        break;
    }
}

#endif
