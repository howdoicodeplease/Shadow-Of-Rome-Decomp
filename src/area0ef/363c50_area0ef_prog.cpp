// Recovered from area0ef.cpp: area0ef_prog at 0x363c50, 552 bytes.

#ifndef RECOVERED_AREA0EF_PROG_CPP
#define RECOVERED_AREA0EF_PROG_CPP

class classACT_ATR;
class classWORK_MAN;
class classCOCKPIT;
class classAREA;

class classPLAYER {
public:
    char pad0[0x20];
    unsigned long m20;
    char pad28[0x90 - 0x28];
    float m90[4];
    char pada0[0xb2 - 0xa0];
    short mb2;
};

class classMESSAGE {
public:
    int queue(short, unsigned char, unsigned int);
};

class classSAVEDATA {
public:
    unsigned short get_scene_no(unsigned short);
};

extern classWORK_MAN DAT_004e69e0;
extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classCOCKPIT DAT_004ff610;
extern classSAVEDATA DAT_00551c00;
extern unsigned short DAT_004be2e8;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_00552230;
extern unsigned char DAT_00552508;
extern unsigned char DAT_0055140f;

extern "C" classPLAYER *get_pl_work_adr__13classWORK_MANFiPA4_f(classWORK_MAN *, int, float (*)[4]);
extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" void *hit_check_direct__12classACT_ATRFPfsUcUcUc(classACT_ATR *, float *, short, unsigned char, unsigned char, unsigned char);
extern "C" void Set_Erase_MessageId__12classCOCKPITFs(classCOCKPIT *, short);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Torch_SE_Controler_0Ef(int);
void area0e1_alert_check(classAREA *);

void area0ef_prog(classAREA *pArea, int rno)
{
    classPLAYER *pPl = get_pl_work_adr__13classWORK_MANFiPA4_f(&DAT_004e69e0, 0, 0);

    if (rno == 0) {
        switch (DAT_00551c00.get_scene_no(DAT_004be2e8)) {
        case 0:
        case 1:
            se_call(0x210c00, 3824, 0, 0, 0, 0);
            Torch_SE_Controler_0Ef(rno);
            break;
        }
    } else {
        switch (DAT_00551c00.get_scene_no(DAT_004be2e8)) {
        case 0:
            if (hit_check_direct__12classACT_ATRFPfsUcUcUc(&DAT_004e8080, pPl->m90, pPl->mb2, 8, 0, 0)
                && DAT_00552508 == 0 && (pPl->m20 & 0x10000000000000ULL)) {
                DAT_004f0830.queue(33, DAT_0055140f ? 4 : 1, 0);
                Set_Erase_MessageId__12classCOCKPITFs(&DAT_004ff610, 33);
            }
            Torch_SE_Controler_0Ef(rno);
            break;
        case 1:
            area0e1_alert_check(pArea);
            if ((DAT_00552230 & 0x4000) && act_atr_check(&DAT_004e8080, 0, 5, 0, 255)) {
                DAT_004ea16c |= 0x8000;
            }
            if (act_atr_check(&DAT_004e8080, 1, 5, 1, 255)) {
                DAT_004f0830.queue(724, DAT_0055140f ? 3 : 0, 0);
            }
            Torch_SE_Controler_0Ef(rno);
            break;
        }
    }
}

#endif
