// Recovered from area0cd.cpp: area0cd_prog at 0x3eba50, 532 bytes.

#ifndef RECOVERED_AREA0CD_PROG_CPP
#define RECOVERED_AREA0CD_PROG_CPP

// Draft for area0cd_prog at 0x3eba50, 532 bytes.

class classAREA;

extern unsigned int DAT_004ea16c;
extern short DAT_004be2e0;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern unsigned char DAT_004e7080[];
extern unsigned char DAT_004e7ce0[];
extern unsigned char DAT_004e8080[];
extern unsigned char DAT_004ea0d0[];
extern unsigned char DAT_004f0830[];
extern unsigned char DAT_0055f830[];

extern "C" void pl_check_model_set__15classLOCKON_MANFi(void *, int);
extern "C" void unit_call__14classENEMY_MANFiii(void *, int, int, int);
extern "C" void *act_atr_check__12classACT_ATRFUcUcUcUc(void *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int area_jump_req_set(void *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" signed char Get_Npc_situation__FUcUcUiUc(unsigned char, unsigned char, unsigned int, unsigned char);
extern "C" int queue__12classMESSAGEFsUcUi(void *, short, unsigned char, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void battle_ctrl__14classCOLOSSEUMFv(void *);
extern "C" void battle_ctrl_set__14classCOLOSSEUMFi(void *, int);
extern "C" void Torch_SE_Controler_0cd_49__Fi(int);

void area0cd_prog(classAREA *pArea, int rno)
{
    signed char situation;

    if (rno == 0) {
        pl_check_model_set__15classLOCKON_MANFi(DAT_004e7080, 0);
        switch (DAT_004be2e0) {
        case 0:
            se_call(0x350c00, 0xcd0, 0, 0, 0, 0);
            Torch_SE_Controler_0cd_49__Fi(rno);
            if (DAT_004be2f4 == 0) {
                unit_call__14classENEMY_MANFiii(DAT_004e7ce0, 4, 194, 0);
            }
            break;
        }
        battle_ctrl_set__14classCOLOSSEUMFi(DAT_0055f830, 6);
    } else {
        situation = Get_Npc_situation__FUcUcUiUc(2, 53, 500, 255);
        if (act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 0, 5, 0, 255)) {
            if (situation == 1) {
                DAT_004ea16c |= 0x8000;
            } else {
                queue__12classMESSAGEFsUcUi(DAT_004f0830, 15, 255, 0);
            }
        }
        if (situation == -1) {
            DAT_004ea16c |= 0x800;
            DAT_004be2f8 = 2;
            DAT_004be2f9 = 5;
            DAT_004be2fa = 3;
        }
        if (act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 1, 5, 1, 255)) {
            if (situation == 1) {
                area_jump_req_set(DAT_004ea0d0, 1, 194, 4, 255);
            } else {
                queue__12classMESSAGEFsUcUi(DAT_004f0830, 15, 255, 0);
            }
        }
        switch (DAT_004be2e0) {
        case 0:
            Torch_SE_Controler_0cd_49__Fi(rno);
            break;
        }
        battle_ctrl__14classCOLOSSEUMFv(DAT_0055f830);
    }
}

#endif
