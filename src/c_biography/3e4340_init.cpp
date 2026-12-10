// Recovered from c_biography.cpp: init at 0x3e4340, 252 bytes.
// table pointer set in the for initializer

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

struct BIOGRP_PERSON_DATA {
    unsigned short m0;
    unsigned char num; // +0x2
    unsigned char m3;
    unsigned short * pDay; // +0x4
};

class classBIOGRAPHY {
public:
    unsigned char _pad_0[4012];
    unsigned char mfac; // +0xfac
    unsigned char mfad; // +0xfad
    unsigned char mfae; // +0xfae
    unsigned char mfaf; // +0xfaf
    int mfb0; // +0xfb0
    unsigned char _pad_fb4[4];
    unsigned char mfb8; // +0xfb8
    unsigned char _pad_fb9[11];
    unsigned short mDay; // +0xfc4
    unsigned char mNew; // +0xfc6
    unsigned char _pad_fc7;
    unsigned char mfc8; // +0xfc8
    unsigned char _pad_fc9;
    unsigned char mfca; // +0xfca
    unsigned char _pad_fcb;
    unsigned char mCount[15]; // +0xfcc
    void init(void);
};

extern BIOGRP_PERSON_DATA DAT_00488720[];
extern unsigned short DAT_00552b30;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float * Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void classBIOGRAPHY::init(void)
{
    BIOGRP_PERSON_DATA * pTbl;
    short i;
    short j;

    mfac = 0;
    mfad = 0;
    mfae = 0;
    mfaf = 0;
    mfb8 = 1;
    mfb0 = 0;
    mDay = DAT_00552b30;
    mNew = 0;
    for (i = 0, pTbl = DAT_00488720; i < 15; i++, pTbl++) {
        mCount[i] = 0;
        for (j = 0; j < pTbl->num; j++) {
            if (pTbl->pDay[j] <= mDay) {
                mCount[i]++;
                if (!j) mNew++;
            }
        }
    }
    mfc8 = 0;
    mfca = 0;
    se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
}

#endif
