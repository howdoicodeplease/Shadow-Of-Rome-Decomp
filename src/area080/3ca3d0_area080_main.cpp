// Recovered from area080.cpp: area080_main at 0x3ca3d0, 264 bytes.
// area082_prog state switch recipe

#ifndef RECOVERED_AREA080_MAIN_CPP
#define RECOVERED_AREA080_MAIN_CPP

// area080_main  0x3ca3d0  (264 bytes)  from area080.cpp
// Same recipe as area082_prog's state switch (0x3cd1b0): states 0 and 3 set
// the scene number (1 or 4) and show message 20, states 1 and 4 run
// area080_check_sub, state 2 requests the jump to area 97.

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

void area080_check_sub(classAREA *pArea);
extern "C" void set_scene_no__13classSAVEDATAFUsUs(classSAVEDATA *,
                                                   unsigned short,
                                                   unsigned short);
extern "C" void set__12classMESSAGEFsUcUi(void *, short, unsigned char,
                                          unsigned int);

void area080_main(classAREA *pArea)
{
    switch (DAT_004be2e0) {
    case 0:
    case 3:
        {
            unsigned short s;
            switch (DAT_004be2e0) {
            case 0:
                s = 1;
                break;
            case 3:
                s = 4;
                break;
            }
            set_scene_no__13classSAVEDATAFUsUs(&DAT_00551c00, DAT_004be2e8,
                                               s);
            DAT_004be2e0 = s;
            set__12classMESSAGEFsUcUi(DAT_004f0830, 20, 255, 0);
        }
        break;
    case 1:
    case 4:
        area080_check_sub(pArea);
        break;
    case 2:
        pArea->area_jump_req_set(1, 97, 0, 0);
        DAT_004be2f5 = 0;
        DAT_004be2f4 = 0;
        break;
    }
}

#endif
