// Recovered from c_saveload.cpp: disp_marker at 0x33c2b0, 348 bytes.
// disp_marker

#ifndef RECOVERED_DISP_MARKER_CPP
#define RECOVERED_DISP_MARKER_CPP

// classSAVELOAD::disp_marker at 0x33c2b0.

struct SAVE_SLOT {
    unsigned char mUse;            // +0x0
    unsigned char _pad_1[0x30 - 1];
};

class classSAVELOAD {
public:
    unsigned char _pad_0[6];
    unsigned char mMode;           // +0x6
    unsigned char _pad_7[1];
    signed char mCur;              // +0x8
    void disp_marker(void);
    void disp_sub(unsigned int id, int x, int y);
};

extern SAVE_SLOT DAT_0055c160[];

void classSAVELOAD::disp_marker(void)
{
    int i;
    int j;
    int flag;

    for (i = 0; i < 2; i++) {
        flag = 0;
        if (mMode == 1) {
            if (i == 0) {
                for (j = mCur - 1; j >= 0; j--) {
                    flag |= DAT_0055c160[j].mUse;
                }
                if (flag == 0) continue;
            } else {
                for (j = mCur + 1; j <= 9; j++) {
                    flag |= DAT_0055c160[j].mUse;
                }
                if (flag == 0) continue;
            }
        } else if (mMode == 2) {
            if (i == 0) {
                if (mCur == 0) continue;
            } else {
                if (mCur == 9) continue;
            }
        }
        disp_sub(i == 0 ? 3 : 4, 0, 0);
    }
}

#endif
