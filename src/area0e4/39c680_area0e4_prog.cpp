// Recovered from area0e4.cpp: area0e4_prog at 0x39c680, 608 bytes.
// big10 clean C

// Recovered from area0e4.cpp: area0e4_prog at 0x39c680. On entry it starts
// the area ambience and sets event flag 62. Each frame of the first scene
// it shows message 33 when the player stands in the hint area, swaps which
// of the two gate attributes (3 or 5) blocks depending on flag 62, and
// queues message 730 when the player enters attribute area 5.

#ifndef RECOVERED_AREA0E4_PROG_CPP
#define RECOVERED_AREA0E4_PROG_CPP

class classACT_ATR;
class classWORK_MAN;
class classCOCKPIT;

class classAREA {
public:
    char pad0[0x3b];
    unsigned char m3b;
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

struct ACT_ATR_DATA {
    char pad0[4];
    unsigned short mFlag;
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
extern unsigned int DAT_00552234;
extern unsigned char DAT_00552508;
extern unsigned char DAT_0055140f;

extern "C" classPLAYER *get_pl_work_adr__13classWORK_MANFiPA4_f(classWORK_MAN *, int, float (*)[4]);
extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" ACT_ATR_DATA *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" void *hit_check_direct__12classACT_ATRFPfsUcUcUc(classACT_ATR *, float *, short, unsigned char, unsigned char, unsigned char);
extern "C" void Set_Erase_MessageId__12classCOCKPITFs(classCOCKPIT *, short);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void area0e4_prog(classAREA *pArea, int rno)
{
    classPLAYER *pPl = get_pl_work_adr__13classWORK_MANFiPA4_f(&DAT_004e69e0, 0, 0);
    ACT_ATR_DATA *pAtr;

    if (rno == 0) {
        pArea->m3b = 1;
        se_call(0x210c00, 3648, 0, 0, 0, 0);
        DAT_00552234 |= 0x40000000;
    } else {
        switch (DAT_00551c00.get_scene_no(DAT_004be2e8)) {
        case 0:
            if (hit_check_direct__12classACT_ATRFPfsUcUcUc(&DAT_004e8080, pPl->m90, pPl->mb2, 8, 0, 0)
                && DAT_00552508 == 0 && (pPl->m20 & 0x10000000000000ULL)) {
                DAT_004f0830.queue(33, DAT_0055140f ? 4 : 1, 0);
                Set_Erase_MessageId__12classCOCKPITFs(&DAT_004ff610, 33);
            }
            if (DAT_00552234 & 0x40000000) {
                pAtr = data_get(&DAT_004e8080, 3, 1, 255);
                if (pAtr) {
                    pAtr->mFlag |= 2;
                }
                pAtr = data_get(&DAT_004e8080, 5, 1, 255);
                if (pAtr) {
                    pAtr->mFlag &= ~2;
                }
            } else {
                pAtr = data_get(&DAT_004e8080, 3, 1, 255);
                if (pAtr) {
                    pAtr->mFlag &= ~2;
                }
                pAtr = data_get(&DAT_004e8080, 5, 1, 255);
                if (pAtr) {
                    pAtr->mFlag |= 2;
                }
            }
            if (act_atr_check(&DAT_004e8080, 1, 5, 1, 255)) {
                DAT_004f0830.queue(730, DAT_0055140f ? 3 : 0, 0);
            }
            break;
        }
    }
}

#endif
