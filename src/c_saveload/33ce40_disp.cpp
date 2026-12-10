// Recovered from c_saveload.cpp: disp at 0x33ce40, 572 bytes.
// group3 clean C

#ifndef RECOVERED_DISP_CPP
#define RECOVERED_DISP_CPP

class classMESSAGE {
public:
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

struct SVLD_INDEX {
    unsigned char _pad_0[0x30];
};

struct SVLD_PORT {
    SVLD_INDEX mIdx[10];
    unsigned char _pad_1e0[0x20];
};

class classSAVELOAD {
public:
    unsigned char mRno0;                // +0x00
    unsigned char mRno1;                // +0x01
    unsigned char mRno2;                // +0x02
    unsigned char mRno3;                // +0x03
    unsigned char mRno4;                // +0x04
    unsigned char mDisp_rno;            // +0x05
    unsigned char mMode;                // +0x06
    signed char mPort;                  // +0x07
    unsigned char _pad_8;
    unsigned char m9;                   // +0x09
    unsigned char _pad_a[4];
    short mE;                           // +0x0e
    unsigned char _pad_10[0x5d - 0x10];
    signed char m5d;                    // +0x5d
    unsigned char _pad_5e[0x8a8 - 0x5e];
    SVLD_PORT mIndex[2];                // +0x8a8

    void disp_sub(unsigned int, int, int);
    void disp_slot_cursor();
    void disp_button_help();
    void disp_marker();
    void disp_info_cursor();
    void disp_info(SVLD_INDEX *pIdx, unsigned char disp_no);
    void disp();
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;

#define MESS_FLAG (DAT_0055140f ? 9 : 8)
#define COL(a, b) (DAT_00551404 != 1 ? b : a)

void classSAVELOAD::disp()
{
    if (mMode == 2) {
        disp_sub(1, 0, 0);
    } else if (mMode == 1) {
        disp_sub(2, 0, 0);
    } else if (mMode == 3) {
        disp_sub(1, 0, 0);
    }
    switch (mDisp_rno) {
    case 0:
        mDisp_rno++;
        mE = 10;
    case 1:
        DAT_004f0830.mess_print(377, MESS_FLAG, 200, 33, COL(0x77, 0x88) | 0xc00, 0xfffffc, 96);
        DAT_004f0830.mess_print(378, MESS_FLAG, 200, 57, COL(0x77, 0x88) | 0xc00, 0xfffffc, 96);
        disp_slot_cursor();
        disp_button_help();
        if (mMode != 3 && (m9 == 2 || m9 == 3)) {
            SVLD_INDEX *p = mIndex[mPort].mIdx;
            for (int i = m5d; i < m5d + 4; i++) {
                if (mRno1) disp_info(&p[i], i - m5d);
            }
            disp_marker();
            disp_info_cursor();
        }
        break;
    }
    disp_sub(0, 0, 0);
}

#endif
