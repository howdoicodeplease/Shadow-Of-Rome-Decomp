// Recovered from c_result_task.cpp: salvo_paper_entry at 0x3db080, 256 bytes.
// salvo_paper_entry matched (group2)

#ifndef RECOVERED_SALVO_PAPER_ENTRY_CPP
#define RECOVERED_SALVO_PAPER_ENTRY_CPP

// classRESULT_TASK::salvo_paper_entry at 0x3db080 (c_result_task.cpp).

class classANM_SPR;

class classPAPER {
public:
    int mX;                        // +0x0
    int mY;                        // +0x4
    unsigned char _pad_8[0x18 - 8];
    int mOfs_x;                    // +0x18
    int mOfs_y;                    // +0x1c
    unsigned char _pad_20[0x2e - 0x20];
    unsigned char mNo;             // +0x2e
    unsigned char _pad_2f[52 - 0x2f];
};

class classRESULT_TASK {
public:
    unsigned char _pad_0[0x10];
    classANM_SPR * mpSpr;          // +0x10
    classPAPER mPaper[3];          // +0x14
    unsigned char _pad_b0[0xcc - 0xb0];
    unsigned int mcc;              // +0xcc
    unsigned char _pad_d0[0x129 - 0xd0];
    unsigned char m129;            // +0x129
    void salvo_paper_entry(void);
};

extern "C" void salvo_entry(classPAPER *, unsigned int, unsigned int, unsigned int);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

void classRESULT_TASK::salvo_paper_entry(void)
{
    classPAPER * pPaper;
    int no;
    int i;

    for (no = 0; no < 3; no++) {
        for (i = 0; i < 3; i++) {
            pPaper = &mPaper[i];
            if (pPaper->mNo == no) {
                salvo_entry(pPaper, (2 - pPaper->mNo) * 2 + 7, m129, mcc);
                spr_gp_disp(mpSpr, 1, 12, (pPaper->mX + pPaper->mOfs_x) >> 16, (pPaper->mY + pPaper->mOfs_y) >> 16,
                            (2 - pPaper->mNo) * 2 + 6, 1, 0x80808080, 256, 256, 0);
            }
        }
    }
}

#endif
