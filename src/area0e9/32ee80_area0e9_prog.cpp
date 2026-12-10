// Recovered from area0e9.cpp: area0e9_prog at 0x32ee80, 540 bytes.

#ifndef RECOVERED_AREA0E9_PROG_CPP
#define RECOVERED_AREA0E9_PROG_CPP

class classAREA {
public:
    char pad0[8];
    unsigned short m8;
    char pad1[0x10 - 0xa];
    unsigned char m10;
    char pad2[0x3b - 0x11];
    unsigned char m3b;
};
struct ACT_ATR_DATA {
    char pad0[4];
    unsigned short m4;
};

extern unsigned char DAT_004e8080[];
extern unsigned char DAT_004f0830[];
extern unsigned char DAT_00551c00[];
extern unsigned char DAT_004ea0d0[];
extern unsigned short DAT_00552b30;
extern unsigned short DAT_004be2e8;
extern unsigned int DAT_00552244;
extern unsigned int DAT_004ea16c;

extern "C" ACT_ATR_DATA *data_get__12classACT_ATRFUcUcUc(void *, unsigned char, unsigned char, unsigned char);
extern "C" int act_atr_check__12classACT_ATRFUcUcUcUc(void *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int area_jump_req_set__9classAREAFUcUsUcUc(void *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" int set__12classMESSAGEFsUcUi(void *, short, unsigned char, unsigned int);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned short get_scene_no__13classSAVEDATAFUs(void *, unsigned short);
void Torch_SE_Controler_0E9(int rno);
int area0e9_scenario_move(void);

void area0e9_prog(classAREA *pArea, int rno)
{
    ACT_ATR_DATA *pData;

    if (rno == 0) {
        pArea->m3b = 1;
        pArea->m8 = 0;
        if (DAT_00552b30 < 97) {
            DAT_00552b30 = 97;
        }
        switch (get_scene_no__13classSAVEDATAFUs(DAT_00551c00, DAT_004be2e8)) {
        case 0:
            se_call__FUiUiPfUiScUc(0x210c00, 3728, 0, 0, 0, 0);
            Torch_SE_Controler_0E9(rno);
            break;
        }
        pArea->m10 = 0;
        return;
    }
    area0e9_scenario_move();
    Torch_SE_Controler_0E9(rno);
    switch (get_scene_no__13classSAVEDATAFUs(DAT_00551c00, DAT_004be2e8)) {
    case 0:
        if (!(DAT_00552244 & 0x800) && act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 0, 5, 1, 255)) {
            pData = data_get__12classACT_ATRFUcUcUc(DAT_004e8080, 5, 1, 255);
            if (pData) {
                pData->m4 |= 2;
            }
            set__12classMESSAGEFsUcUi(DAT_004f0830, 12, 255, 0);
            DAT_00552244 |= 0x800;
        }
        if (act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 0, 5, 0, 255)) {
            area_jump_req_set__9classAREAFUcUsUcUc(DAT_004ea0d0, 5, 233, 0, 1);
            DAT_004ea16c |= 0x8000;
        }
        break;
    case 2:
        if (!(DAT_00552244 & 0x10)) {
            DAT_00552244 |= 0x10;
            set__12classMESSAGEFsUcUi(DAT_004f0830, 5, 255, 0);
        }
        break;
    }
}

#endif
