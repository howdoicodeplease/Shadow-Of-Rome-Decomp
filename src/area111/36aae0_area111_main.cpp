// Recovered from area111.cpp: area111_main at 0x36aae0, 392 bytes.
// big10 clean C

#ifndef RECOVERED_AREA111_MAIN_CPP
#define RECOVERED_AREA111_MAIN_CPP

class classAREA {
public:
    void area_jump_req_set(unsigned char req_id, unsigned short area_no,
                           unsigned char door_no, unsigned char scene_no);
};

class classSAVEDATA {
};

extern unsigned char DAT_004f0830[];
extern short DAT_004be2e0;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be2f5;
extern classSAVEDATA DAT_00551c00;

void area111_check_sub(classAREA *pArea);
extern "C" void set_scene_no__13classSAVEDATAFUsUs(classSAVEDATA *,
                                                   unsigned short,
                                                   unsigned short);
extern "C" void set__12classMESSAGEFsUcUi(void *, short, unsigned char,
                                          unsigned int);

void area111_main(classAREA *pArea)
{
    unsigned short ret;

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
        set_scene_no__13classSAVEDATAFUsUs(&DAT_00551c00, DAT_004be2e8, ret);
        DAT_004be2e0 = ret;
        set__12classMESSAGEFsUcUi(DAT_004f0830, 20, 255, 0);
        break;
    case 3:
    case 6:
    case 9:
    case 12:
    case 15:
    case 18:
        area111_check_sub(pArea);
        break;
    case 4:
        DAT_004be2e0 = 5;
        break;
    case 7:
        DAT_004be2e0 = 8;
        break;
    case 10:
        DAT_004be2e0 = 11;
        break;
    case 13:
        DAT_004be2e0 = 14;
        break;
    case 16:
        DAT_004be2e0 = 17;
        break;
    case 19:
        pArea->area_jump_req_set(1, 97, 0, 0);
        DAT_004be2f5 = 0;
        DAT_004be2f4 = 0;
        break;
    }
}

#endif
