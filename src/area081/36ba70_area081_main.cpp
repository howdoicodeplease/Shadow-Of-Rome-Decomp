// Recovered from area081.cpp: area081_main at 0x36ba70, 364 bytes.
// area081_main (rodata 0x4a2250)

#ifndef RECOVERED_AREA081_MAIN_CPP
#define RECOVERED_AREA081_MAIN_CPP

// area081_main  0x36ba70  (364 bytes)  from area081.cpp
// Area 081 state switch (same recipe as area080_main): the entry states
// 3/6/9/12 set the next scene number and show message 20, the play states
// run area081_check_sub, states 5/8/11 advance to the next entry state;
// the torch sounds run in every state but 0.

class classAREA;

class classSAVEDATA {
public:
    void set_scene_no(unsigned short stage, unsigned short scene);
};

class classMESSAGE {
public:
    void set(short no, unsigned char, unsigned int);
};

extern classMESSAGE DAT_004f0830;
extern short DAT_004be2e0;
extern unsigned short DAT_004be2e8;
extern classSAVEDATA DAT_00551c00;

void area081_check_sub(classAREA *pArea);
void Torch_SE_Controler_081(int rno);

void area081_main(classAREA *pArea, int rno)
{
    unsigned short ret;

    switch (DAT_004be2e0) {
    case 3:
    case 6:
    case 9:
    case 12:
        switch (DAT_004be2e0) {
        case 3:
            ret = 4;
            break;
        case 6:
            ret = 7;
            break;
        case 9:
            ret = 10;
            break;
        case 12:
            ret = 13;
            break;
        }
        DAT_00551c00.set_scene_no(DAT_004be2e8, ret);
        DAT_004be2e0 = ret;
        DAT_004f0830.set(20, 255, 0);
        Torch_SE_Controler_081(rno);
        break;
    case 4:
    case 7:
    case 10:
    case 13:
        area081_check_sub(pArea);
        Torch_SE_Controler_081(rno);
        break;
    case 5:
        DAT_004be2e0 = 6;
        Torch_SE_Controler_081(rno);
        break;
    case 8:
        DAT_004be2e0 = 9;
        Torch_SE_Controler_081(rno);
        break;
    case 11:
        DAT_004be2e0 = 12;
        Torch_SE_Controler_081(rno);
        break;
    case 1:
    case 2:
        Torch_SE_Controler_081(rno);
        break;
    }
}

#endif
