// Recovered from c_status.cpp: exit at 0x2ff360, 464 bytes.
// exact; CAREERNUM seen:1 bitfield

#ifndef RECOVERED_EXIT_CPP
#define RECOVERED_EXIT_CPP

// classSTATUS::exit (0x2ff360): marks the careers that were shown on the
// status screen as seen, then plays the close sound.

struct STA_DISP_TBL {
    unsigned int m0;
    short mCareer_no;                   // +0x4
    unsigned short mAttr;               // +0x6
};

class CAREERNUM {
public:
    unsigned int num : 31;
    unsigned int seen : 1;
};

class classSAVEDATA {
public:
    unsigned char _pad_0[0x1134];
    CAREERNUM Career[138];

    int get_career(int);
};

class classSTATUS {
public:
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    unsigned char mSub_rno2;
    unsigned char mCount;
    signed char mCursor_no;
    signed char mDetail_no;
    signed char mDetail_num;
    unsigned char mDetail_cnt;
    int mDetail_pos_x;
    int mDetail_pos_y;
    signed char mDisp_num[9];
    unsigned char mNormal_no[9];
    unsigned char mDetail_flg[9];
    unsigned char mNormal_num;

    void exit();
};

extern STA_DISP_TBL *DAT_004696f0[9];
extern unsigned char DAT_00469718[9];
extern STA_DISP_TBL DAT_00469290[];
extern classSAVEDATA Savedata;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classSTATUS::exit()
{
    STA_DISP_TBL *pDisp;
    int i;
    int j;
    int n;

    for (i = 0; i < 9; i++) {
        if (mDetail_flg[i]) {
            n = 0;
            for (j = 0; j < DAT_00469718[i]; j++) {
                pDisp = &DAT_004696f0[i][j];
                if (Savedata.get_career(pDisp->mCareer_no) > 0 || (pDisp->mAttr & 1)) {
                    Savedata.Career[pDisp->mCareer_no].seen = 1;
                    n++;
                    if (n >= mDetail_flg[i])
                        break;
                }
            }
        }
    }
    for (i = 0; i < mNormal_num; i++) {
        Savedata.Career[DAT_00469290[mNormal_no[i]].mCareer_no].seen = 1;
    }
    se_call(0x8000400, (unsigned int)this, 0, 0, 0, 0);
}

#endif
