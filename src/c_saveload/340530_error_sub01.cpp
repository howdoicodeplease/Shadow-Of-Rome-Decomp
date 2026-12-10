// Recovered from c_saveload.cpp: error_sub01 at 0x340530, 1528 bytes.
// fable2 clean C

// Recovered from c_saveload.cpp: classSAVELOAD::error_sub01 at 0x340530, 1528 bytes.
// Card error step for an unformatted card: asks whether to format, formats
// the card and reports the result.

#ifndef RECOVERED_ERROR_SUB01_CPP
#define RECOVERED_ERROR_SUB01_CPP

class classTEX_HANDLE;

struct SAVELOAD_INDEX {
    int mFile[120];                 // ten 48-byte file records
    char mName[24];                 // +0x1e0
    int mSum;                       // +0x1f8
    int mXor;                       // +0x1fc
};

// First byte of a file record: set once the file holds a save.
#define FILE_USED(pIdx, no) (((unsigned char *)(pIdx))[(no) * 48])

class classSAVELOAD {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mErr_rno;
    unsigned char mDisp_rno;
    unsigned char mStatus;
    signed char mSlot_no;
    signed char mFile_no;
    unsigned char mDisp_status;
    unsigned char mErr_proc_flag;
    unsigned char mCheck_slot;
    unsigned char mBoot_err_bit[2];
    unsigned short mTimer0;
    unsigned short mTimer1;
    short mProcess_id;
    short mErr_no;
    short mMsg_timer;
    unsigned short mFile_disp_cnt;
    short mExit_flag;
    classTEX_HANDLE *(mpTex_handle[2]);
    unsigned int mPad_trg;
    unsigned int mPad_rep;
    unsigned int mPad_on;
    unsigned char *(mpIcon_data[3]);
    int mIcon_file_size[3];
    unsigned short mSave_count;
    unsigned char mIcon_data_cnt;
    unsigned char mAccess_complite;
    unsigned char *mpSaveload_adr;
    unsigned short mArea_index_no;
    unsigned char mSys_save_comp_flag;
    unsigned char mSave_type;
    unsigned char *(mpResource_adr[2]);
    unsigned char mResource_count;
    signed char mDisp_top_file_no;
    unsigned char _pad_5e[0x8a8 - 0x5e];
    SAVELOAD_INDEX mIndex[2];       // +0x8a8

    int result_error_check();
    void error_sub01(void);
};

struct MCD_SLOT {
    char mDir[80];                  // +0x00
    int mState;                     // +0x50
    unsigned char _p[32];
};

class classMEMCARD {
public:
    unsigned char _p0[0x238];
    MCD_SLOT mSlot[2];              // +0x238
};

class classMESSAGE {
public:
    unsigned char _p0[0x4f0e];
    short mAnswer;                  // +0x4f0e
};

extern classMEMCARD Memcard;
extern classMESSAGE Message;
extern unsigned char DAT_0055140f;
// Pooled string first used by an earlier function of the file.
extern char DAT_004a1390[];

extern "C" int mcd_sys_info(classMEMCARD *, int, int);
extern "C" int mcd_sys_format(classMEMCARD *, int, int);
extern "C" char *FUN_00127870(char *, const char *);
extern "C" int set(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classSAVELOAD::error_sub01(void)
{
    switch (mErr_rno) {
    case 0:
        if (mMsg_timer) {
            break;
        }
        mErr_rno++;
        mProcess_id = 0;
        switch (mStatus) {
        case 0:
            if (mSlot_no == 0) {
                mMsg_timer = 100;
                set(&Message, 10, DAT_0055140f ? 5 : 2, 0);
            } else {
                mMsg_timer = 100;
                set(&Message, 11, DAT_0055140f ? 5 : 2, 0);
            }
            break;
        case 1:
            if (mSlot_no == 0) {
                mMsg_timer = 100;
                set(&Message, 36, DAT_0055140f ? 5 : 2, 0);
            } else {
                mMsg_timer = 100;
                set(&Message, 37, DAT_0055140f ? 5 : 2, 0);
            }
            mRno1 = 0;
            mRno2 = 3;
            mErr_proc_flag = 0;
            mErr_rno = 0;
            mRno3 = 0;
            break;
        case 2:
        case 3:
            if (mSlot_no == 0) {
                mMsg_timer = 100;
                set(&Message, 10, DAT_0055140f ? 5 : 2, 0);
            } else {
                mMsg_timer = 100;
                set(&Message, 11, DAT_0055140f ? 5 : 2, 0);
            }
            break;
        }
        se_call(0x5000400, (unsigned int)this, 0, 0, 0, 0);
        break;
    case 1:
        if (Memcard.mSlot[mSlot_no].mState) {
            mRno1 = 0;
            mErr_proc_flag = 0;
            mErr_rno = 0;
            mRno3 = 0;
            mRno2 = 0;
            break;
        }
        switch (Message.mAnswer) {
        case 1:
            mErr_rno++;
            mProcess_id = 1;
            if (mSlot_no == 0) {
                mMsg_timer = 100;
                set(&Message, 12, DAT_0055140f ? 5 : 2, 0);
            } else {
                mMsg_timer = 100;
                set(&Message, 13, DAT_0055140f ? 5 : 2, 0);
            }
            break;
        case 2:
            mRno1 = 0;
            mRno2 = mStatus ? 3 : 4;
            mErr_rno = 0;
            mRno3 = 0;
            mErr_proc_flag = 0;
            if (mStatus == 0) {
                mMsg_timer = 100;
                set(&Message, 7, DAT_0055140f ? 5 : 2, 0);
            }
            break;
        }
        break;
    case 2:
        if (mcd_sys_info(&Memcard, mSlot_no, 0) <= 0 && result_error_check() >= 0) {
            mErr_rno++;
        }
        break;
    case 3:
        if (mcd_sys_format(&Memcard, mSlot_no, 0) <= 0) {
            if (result_error_check() >= 0) {
                mErr_rno++;
                mMsg_timer = 100;
                set(&Message, 14, DAT_0055140f ? 5 : 2, 0);
                se_call(0x12000400, (unsigned int)this, 0, 0, 0, 0);
                mProcess_id = 0;
            } else {
                mMsg_timer = 100;
                set(&Message, 73, DAT_0055140f ? 5 : 2, 0);
                se_call(0x5000400, (unsigned int)this, 0, 0, 0, 0);
            }
        }
        break;
    case 4:
        if (Memcard.mSlot[mSlot_no].mState) {
            mRno1 = 0;
            mErr_proc_flag = 0;
            mErr_rno = 0;
            mRno3 = 0;
            mRno2 = 0;
            break;
        }
        if (mMsg_timer) {
            break;
        }
        mRno1 = 1;
        mRno3 = 0;
        mRno2 = 0;
        mErr_rno = 3;
        mErr_proc_flag = 1;
        mErr_no = 4;
        mProcess_id = 2;
        if (mSlot_no == 0) {
            mMsg_timer = 100;
            set(&Message, 4, DAT_0055140f ? 5 : 2, 0);
        } else {
            mMsg_timer = 100;
            set(&Message, 5, DAT_0055140f ? 5 : 2, 0);
        }
        FUN_00127870(Memcard.mSlot[mSlot_no].mDir, DAT_004a1390);
        break;
    }
}

#endif
