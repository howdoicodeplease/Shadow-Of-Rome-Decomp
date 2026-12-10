// Recovered from area031.cpp: area031_check_sub at 0x3977b0, 440 bytes.
// group2: area031_check_sub

// area031_check_sub at 0x3977b0, 440 bytes.

#ifndef RECOVERED_AREA031_CHECK_SUB_CPP
#define RECOVERED_AREA031_CHECK_SUB_CPP

class classAREA;

class classSAVEDATA {
public:
    void pl_change(unsigned char no, unsigned char flag);
};

extern classSAVEDATA DAT_00551c00;
extern short DAT_004be2e0;
extern short DAT_004be2e6;
extern unsigned char DAT_00552527;
extern unsigned char DAT_00552526;
extern unsigned char DAT_005528c1;
extern unsigned char DAT_00507ec6;

extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);

void area031_check_sub(classAREA *pArea)
{
    unsigned short ret_no;
    unsigned char bre_no;
    unsigned short jmp_no;

    switch (DAT_004be2e0) {
    case 2:
    case 3:
        ret_no = 4;
        bre_no = 14;
        jmp_no = 48;
        break;
    case 5:
    case 6:
        ret_no = 7;
        bre_no = 15;
        jmp_no = 51;
        break;
    case 8:
    case 9:
        ret_no = 10;
        bre_no = 16;
        jmp_no = 52;
        break;
    case 11:
    case 12:
        ret_no = 13;
        bre_no = 18;
        jmp_no = 54;
        break;
    case 14:
    case 15:
        ret_no = 16;
        bre_no = 18;
        jmp_no = 54;
        break;
    default:
        return;
    }
    if (DAT_00552527) {
        DAT_00507ec6 = 0;
        if (DAT_005528c1)
            DAT_00551c00.pl_change(10, 0);
        else
            DAT_00551c00.pl_change(3, 0);
        DAT_00552527 = 0;
        DAT_004be2e6 = ret_no;
        DAT_004be2e0 = ret_no;
        area_jump_req_set(pArea, 1, jmp_no, 0, 255);
    } else if (DAT_00552526) {
        DAT_00552526 = 0;
        area_jump_req_set(pArea, 4, 13, bre_no, 255);
    }
}

#endif
