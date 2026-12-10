// Recovered from area0c6.cpp: area0c6_prog at 0x3e4a00, 1204 bytes.

#ifndef RECOVERED_AREA0C6_PROG_CPP
#define RECOVERED_AREA0C6_PROG_CPP

// Draft for area0c6_prog at 0x3e4a00, 1204 bytes.

class classAREA;

struct ACT_ATR {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classPLAYER {
public:
    unsigned char _pad_0[0x6c2];
    unsigned char mPad_no;          // +0x6c2
};

extern unsigned int DAT_00552230[];
extern unsigned int DAT_004887d0[];
extern unsigned char DAT_004b19a4[] __attribute__((section(".sdata")));
extern unsigned char DAT_004bc400[];
extern unsigned char DAT_004e6980[];
extern unsigned char DAT_004e69e0[];
extern unsigned char DAT_004e8080[];
extern unsigned char DAT_004ea0d0[];

extern "C" ACT_ATR *act_atr_check__12classACT_ATRFUcUcUcUc(void *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int area_jump_req_set(void *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" classPLAYER *get_pl_work_adr(void *, int, void *);
extern "C" void quake_on__18classSCREEN_EFFECTFUcUsUsUs(void *, unsigned char, unsigned short, unsigned short, unsigned short);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void vib_set_large__8classPADFiUcUcUs(void *, int, unsigned char, unsigned char, unsigned short);
extern "C" void Sailorman_SE_Controler_0c6__Fi(int);

void area0c6_prog(classAREA *pArea, int rno)
{
    ACT_ATR *pAtr;
    classPLAYER *pPl;

    if (rno == 0) {
        DAT_00552230[3] &= ~(1 << 18);
        DAT_00552230[3] &= ~(1 << 19);
        DAT_00552230[3] &= ~(1 << 20);
        DAT_00552230[3] &= ~(1 << 21);
        se_call(0x380c00, 0xc60, 0, 0, 0, 0);
        Sailorman_SE_Controler_0c6__Fi(rno);
    } else {
        pAtr = act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 0, 5, DAT_004b19a4[0], 255);
        if (pAtr) {
            pPl = get_pl_work_adr(DAT_004e69e0, 0, 0);
            DAT_00552230[DAT_004887d0[0] >> 5] |= 1 << (DAT_004887d0[0] & 31);
            if (pAtr) {
                pAtr->mFlag |= 2;
            }
            if (pPl) {
                vib_set_large__8classPADFiUcUcUs(DAT_004bc400, pPl->mPad_no, 255, 84, 60);
            }
            quake_on__18classSCREEN_EFFECTFUcUsUsUs(DAT_004e6980, 0, 0, 4096, 60);
            se_call(0x480c00, 0xc61, 0, 0, 0, 0);
        }
        pAtr = act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 0, 5, DAT_004b19a4[1], 255);
        if (pAtr) {
            pPl = get_pl_work_adr(DAT_004e69e0, 0, 0);
            DAT_00552230[DAT_004887d0[1] >> 5] |= 1 << (DAT_004887d0[1] & 31);
            if (pAtr) {
                pAtr->mFlag |= 2;
            }
            if (pPl) {
                vib_set_large__8classPADFiUcUcUs(DAT_004bc400, pPl->mPad_no, 255, 84, 60);
            }
            quake_on__18classSCREEN_EFFECTFUcUsUsUs(DAT_004e6980, 0, 0, 4096, 60);
            se_call(0x480c00, 0xc61, 0, 0, 0, 0);
        }
        pAtr = act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 0, 5, DAT_004b19a4[2], 255);
        if (pAtr) {
            pPl = get_pl_work_adr(DAT_004e69e0, 0, 0);
            DAT_00552230[DAT_004887d0[2] >> 5] |= 1 << (DAT_004887d0[2] & 31);
            if (pAtr) {
                pAtr->mFlag |= 2;
            }
            if (pPl) {
                vib_set_large__8classPADFiUcUcUs(DAT_004bc400, pPl->mPad_no, 255, 84, 60);
            }
            quake_on__18classSCREEN_EFFECTFUcUsUsUs(DAT_004e6980, 0, 0, 4096, 60);
            se_call(0x480c00, 0xc61, 0, 0, 0, 0);
        }
        pAtr = act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 0, 5, DAT_004b19a4[3], 255);
        if (pAtr) {
            pPl = get_pl_work_adr(DAT_004e69e0, 0, 0);
            DAT_00552230[DAT_004887d0[3] >> 5] |= 1 << (DAT_004887d0[3] & 31);
            if (pAtr) {
                pAtr->mFlag |= 2;
            }
            if (pPl) {
                vib_set_large__8classPADFiUcUcUs(DAT_004bc400, pPl->mPad_no, 255, 84, 60);
            }
            quake_on__18classSCREEN_EFFECTFUcUsUsUs(DAT_004e6980, 0, 0, 4096, 60);
            se_call(0x480c00, 0xc61, 0, 0, 0, 0);
        }
        Sailorman_SE_Controler_0c6__Fi(rno);
        if (act_atr_check__12classACT_ATRFUcUcUcUc(DAT_004e8080, 1, 5, 4, 255)) {
            area_jump_req_set(DAT_004ea0d0, 1, 199, 0, 255);
        }
    }
}

#endif
