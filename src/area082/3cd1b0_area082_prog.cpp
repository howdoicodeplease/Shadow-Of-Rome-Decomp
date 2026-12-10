// Recovered from area082.cpp: area082_prog at 0x3cd1b0, 260 bytes.
// area078_prog recipe

#ifndef RECOVERED_AREA082_PROG_CPP
#define RECOVERED_AREA082_PROG_CPP

// area082_prog  0x3cd1b0  (260 bytes)  from area082.cpp
// Same recipe as area078_prog (0x3e7710); case 2 requests the jump to area
// 97 and clears the two flag bytes at 0x4be2f4/0x4be2f5, and every running
// path ends with the torch sound controller.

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

void area082_init(classAREA *pArea, int torch);
void area082_check_sub(classAREA *pArea);
void Torch_SE_Controler_082(int torch);
extern "C" void set_scene_no__13classSAVEDATAFUsUs(classSAVEDATA *,
                                                   unsigned short,
                                                   unsigned short);
extern "C" void set__12classMESSAGEFsUcUi(void *, short, unsigned char,
                                          unsigned int);

void area082_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        area082_init(pArea, rno);
        return;
    }
    switch (DAT_004be2e0) {
    case 0:
        {
            unsigned short s;
            switch (DAT_004be2e0) {
            case 0:
                s = 1;
                break;
            }
            set_scene_no__13classSAVEDATAFUsUs(&DAT_00551c00, DAT_004be2e8,
                                               s);
            DAT_004be2e0 = s;
            set__12classMESSAGEFsUcUi(DAT_004f0830, 20, 255, 0);
        }
        break;
    case 1:
        area082_check_sub(pArea);
        break;
    case 2:
        pArea->area_jump_req_set(1, 97, 0, 0);
        DAT_004be2f5 = 0;
        DAT_004be2f4 = 0;
        break;
    }
    Torch_SE_Controler_082(rno);
}

#endif
