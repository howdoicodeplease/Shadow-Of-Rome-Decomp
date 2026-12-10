// Recovered from area0e0.cpp: area0e0_prog at 0x3182a0, 1908 bytes.

#ifndef RECOVERED_AREA0E0_PROG_CPP
#define RECOVERED_AREA0E0_PROG_CPP

class classACT_ATR;

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short Flags;
};

class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
    int queue(short, unsigned char, unsigned int);
};

class classAREA {
public:
    unsigned char m0;
    unsigned char pad1[3];
    unsigned char m4;
    void area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
};

extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classAREA DAT_004ea0d0;
extern unsigned short DAT_00552b30;
extern unsigned short DAT_004be338;
extern short DAT_004be2e0;
extern short DAT_004f573e;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_00552230;
extern unsigned int DAT_00552234;
extern unsigned int DAT_00552238;
extern unsigned char DAT_00552526;
extern unsigned char DAT_0055251c;
extern unsigned char DAT_0055140f;

extern "C" ACT_ATR_PARAM *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" void *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void area0e0_prog(classAREA *pArea, int rno)
{
    ACT_ATR_PARAM *pAtr;

    if (rno == 0) {
        pArea->m0 = 0;
        pArea->m4 = 0;
        if ((pAtr = data_get(&DAT_004e8080, 9, 0, 1))) pAtr->Flags |= 2;
        if ((pAtr = data_get(&DAT_004e8080, 9, 0, 2))) pAtr->Flags |= 2;
        if ((pAtr = data_get(&DAT_004e8080, 9, 0, 3))) pAtr->Flags |= 2;
        if (DAT_00552b30 < 100 && DAT_004be338 == 20) {
            if ((pAtr = data_get(&DAT_004e8080, 9, 0, 1))) pAtr->Flags &= ~2;
            if ((pAtr = data_get(&DAT_004e8080, 9, 0, 2))) pAtr->Flags &= ~2;
            if ((pAtr = data_get(&DAT_004e8080, 9, 0, 3))) pAtr->Flags &= ~2;
            if ((pAtr = data_get(&DAT_004e8080, 9, 0, 0))) pAtr->Flags |= 2;
            if ((pAtr = data_get(&DAT_004e8080, 9, 0, 4))) pAtr->Flags |= 2;
            if ((pAtr = data_get(&DAT_004e8080, 3, 4, 0))) pAtr->Flags |= 2;
            if ((pAtr = data_get(&DAT_004e8080, 5, 2, 255))) pAtr->Flags |= 2;
        }
        switch (DAT_004be2e0) {
        case 3:
            if (!(DAT_00552b30 < 97)) DAT_00552238 &= ~1;
        case 1:
            se_call(0x200c00, 3584, 0, 0, 0, 0);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 1:
            if (act_atr_check(&DAT_004e8080, 0, 5, 3, 255)) DAT_004ea16c |= 0x8000;
            goto jump;
        case 3:
            if (pArea->m0 == 0) {
                if (++pArea->m4 >= 2) {
                    pArea->m0++;
                    if (DAT_00552b30 < 97 && !(DAT_00552230 & 4)) {
                        DAT_004f0830.set(69, 255, 0);
                        DAT_00552230 |= 4;
                    }
                }
            } else if (DAT_00552b30 < 97 && DAT_00552526) {
                DAT_00552b30 = 97;
            }
        case 4:
            if (DAT_00552b30 == 381 && DAT_0055251c) DAT_00552b30 = 382;
            break;
        }
jump:
        if (DAT_004f573e == 5) DAT_004ea0d0.area_jump_req_set(4, 15, 0, 255);
        if (DAT_00552234 & 0x40000000) {
            if ((pAtr = data_get(&DAT_004e8080, 3, 2, 255))) pAtr->Flags |= 2;
            if ((pAtr = data_get(&DAT_004e8080, 5, 0, 255))) pAtr->Flags &= ~2;
        } else {
            if ((pAtr = data_get(&DAT_004e8080, 3, 2, 255))) pAtr->Flags &= ~2;
            if ((pAtr = data_get(&DAT_004e8080, 5, 0, 255))) pAtr->Flags |= 2;
        }
        if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) DAT_004f0830.queue(730, DAT_0055140f ? 3 : 0, 0);
        if (DAT_00552234 & 0x80000000) {
            if ((pAtr = data_get(&DAT_004e8080, 3, 1, 255))) pAtr->Flags |= 2;
            if ((pAtr = data_get(&DAT_004e8080, 5, 1, 255))) pAtr->Flags &= ~2;
        } else {
            if ((pAtr = data_get(&DAT_004e8080, 3, 1, 255))) pAtr->Flags &= ~2;
            if ((pAtr = data_get(&DAT_004e8080, 5, 1, 255))) pAtr->Flags |= 2;
        }
        if (act_atr_check(&DAT_004e8080, 1, 5, 1, 255)) DAT_004f0830.queue(730, DAT_0055140f ? 3 : 0, 0);
        if (!(DAT_00552b30 < 100 && DAT_004be338 == 20)) {
            if (DAT_00552238 & 1) {
                if ((pAtr = data_get(&DAT_004e8080, 3, 4, 255))) pAtr->Flags |= 2;
                if ((pAtr = data_get(&DAT_004e8080, 5, 2, 255))) pAtr->Flags &= ~2;
            } else {
                if ((pAtr = data_get(&DAT_004e8080, 3, 4, 255))) pAtr->Flags &= ~2;
                if ((pAtr = data_get(&DAT_004e8080, 5, 2, 255))) pAtr->Flags |= 2;
            }
        }
        if (act_atr_check(&DAT_004e8080, 1, 5, 2, 255)) DAT_004f0830.queue(730, DAT_0055140f ? 3 : 0, 0);
    }
}

#endif
