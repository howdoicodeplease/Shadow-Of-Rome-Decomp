// Recovered from area0e5.cpp: area0e5_prog at 0x317c70, 1584 bytes.

#ifndef RECOVERED_AREA0E5_PROG_CPP
#define RECOVERED_AREA0E5_PROG_CPP

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));

class classACT_ATR;
class classWORK_MAN;
class classCOCKPIT;

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short Flags;
};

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

class classAREA {
public:
    char pad0[0x3b];
    unsigned char m3b;
};

extern classWORK_MAN DAT_004e69e0;
extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classCOCKPIT DAT_004ff610;
extern unsigned short DAT_00552b30;
extern short DAT_004be2e0;
extern short DAT_004be35c;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_00552234;
extern unsigned int DAT_00552244;
extern unsigned char DAT_00552508;
extern unsigned char DAT_0055140f;

extern "C" classPLAYER *get_pl_work_adr__13classWORK_MANFiPA4_f(classWORK_MAN *, int, float (*)[4]);
extern "C" ACT_ATR_PARAM *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" void *hit_check_direct__12classACT_ATRFPfsUcUcUc(classACT_ATR *, float *, short, unsigned char, unsigned char, unsigned char);
extern "C" void Set_Erase_MessageId__12classCOCKPITFs(classCOCKPIT *, short);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void area0e5_prog(classAREA *pArea, int rno)
{
    classPLAYER *pPl = get_pl_work_adr__13classWORK_MANFiPA4_f(&DAT_004e69e0, 0, 0);
    ACT_ATR_PARAM *pAtr;
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR pos2;

    if (rno == 0) {
        pArea->m3b = 1;
        if (DAT_00552b30 < 100) {
            if ((pAtr = data_get(&DAT_004e8080, 3, 1, 255))) pAtr->Flags |= 2;
            if ((pAtr = data_get(&DAT_004e8080, 3, 2, 255))) pAtr->Flags |= 2;
            if ((pAtr = data_get(&DAT_004e8080, 5, 0, 255))) pAtr->Flags &= ~2;
            if ((pAtr = data_get(&DAT_004e8080, 9, 1, 1))) pAtr->Flags |= 2;
            pos1[0] = 10542.0f;
            pos1[1] = 250.0f;
            pos1[2] = -3505.0f;
            pos1[3] = 1.0f;
            se_call(0x430c00, 3665, pos1, 0, 0, 0);
            pos2[0] = 8624.0f;
            pos2[1] = 250.0f;
            pos2[2] = -5208.0f;
            pos2[3] = 1.0f;
            se_call(0x1430c00, 3666, pos2, 0, 0, 0);
            if ((DAT_00552244 & 0x1000) && (pAtr = data_get(&DAT_004e8080, 5, 2, 255))) pAtr->Flags |= 2;
        } else {
            if ((pAtr = data_get(&DAT_004e8080, 3, 1, 255))) pAtr->Flags |= 2;
            if ((pAtr = data_get(&DAT_004e8080, 3, 2, 255))) pAtr->Flags |= 2;
            if ((pAtr = data_get(&DAT_004e8080, 5, 0, 255))) pAtr->Flags |= 2;
            if ((pAtr = data_get(&DAT_004e8080, 9, 1, 1))) pAtr->Flags &= ~2;
            if ((pAtr = data_get(&DAT_004e8080, 5, 1, 255))) pAtr->Flags |= 2;
        }
        switch (DAT_004be2e0) {
        case 0:
        case 2:
            se_call(0x210c00, 3664, 0, 0, 0, 0);
            pos1[0] = 8455.0f;
            pos1[1] = 394.0f;
            pos1[2] = -5319.0f;
            pos1[3] = 1.0f;
            se_call(0x20c00, 3667, pos1, 0, 0, 0);
            break;
        }
    } else {
        if (DAT_00552b30 < 100) {
            switch (DAT_004be2e0) {
            case 0:
                if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
                    DAT_004ea16c |= 0x8000;
                }
                if (hit_check_direct__12classACT_ATRFPfsUcUcUc(&DAT_004e8080, pPl->m90, pPl->mb2, 8, 0, 0)
                    && DAT_00552508 == 0 && (pPl->m20 & 0x10000000000000ULL)) {
                    DAT_004f0830.queue(33, DAT_0055140f ? 4 : 1, 0);
                    Set_Erase_MessageId__12classCOCKPITFs(&DAT_004ff610, 33);
                }
                if (act_atr_check(&DAT_004e8080, 0, 5, 2, 255)) {
                    DAT_004f0830.queue(13, DAT_0055140f ? 4 : 1, 0);
                    if ((pAtr = data_get(&DAT_004e8080, 5, 2, 255))) pAtr->Flags |= 2;
                    DAT_00552244 |= 0x1000;
                }
                break;
            }
            if (!(DAT_00552234 & 0x2000) && DAT_004be35c == 198) {
                DAT_00552234 |= 0x2000;
                DAT_004f0830.queue(12, 255, 0);
            }
            pos1[0] = 10542.0f;
            pos1[1] = 250.0f;
            pos1[2] = -3505.0f;
            pos1[3] = 1.0f;
            se_call(0x430c00, 3665, pos1, 4, 0, 0);
            pos2[0] = 8624.0f;
            pos2[1] = 250.0f;
            pos2[2] = -5208.0f;
            pos2[3] = 1.0f;
            se_call(0x1430c00, 3666, pos2, 4, 0, 0);
        }
        switch (DAT_004be2e0) {
        case 0:
        case 2:
            pos1[0] = 8455.0f;
            pos1[1] = 394.0f;
            pos1[2] = -5319.0f;
            pos1[3] = 1.0f;
            se_call(0x20c00, 3667, pos1, 4, 0, 0);
            break;
        }
    }
}

#endif
