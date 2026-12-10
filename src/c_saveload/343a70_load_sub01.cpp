// Recovered from c_saveload.cpp: load_sub01 at 0x343a70, 1532 bytes.
// fable2 clean C

// Recovered from c_saveload.cpp: classSAVELOAD::load_sub01 at 0x343a70, 1532 bytes.
// Load screen, file select: checks the card and its directory, loads the
// system and index blocks, then lets the player pick one of the files that
// hold a save and confirms the choice.

#ifndef RECOVERED_LOAD_SUB01_CPP
#define RECOVERED_LOAD_SUB01_CPP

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
    int load_system_file();
    int load_index_file();
    void load_sub01(void);
};

struct MCD_SLOT {
    int mState;
    unsigned char _p[112];
};

class classMEMCARD {
public:
    unsigned char _p0[0x288];
    MCD_SLOT mSlot[2];              // +0x288
};

class classMESSAGE {
public:
    unsigned char _p0[0x4f0e];
    short mAnswer;                  // +0x4f0e
};

extern classMEMCARD Memcard;
extern classMESSAGE Message;
extern SAVELOAD_INDEX tmpIndex_data;
extern unsigned char DAT_0055140f;
// Pooled strings first used by earlier functions of the file.
extern char DAT_004a1330[];
extern char DAT_004a1410[];

extern "C" int mcd_sys_info(classMEMCARD *, int, int);
extern "C" int mcd_sys_chgdir(classMEMCARD *, int, int);
extern "C" int mcd_sys_getdir(classMEMCARD *, int, int);
extern "C" int mcd_search_dir_entry(classMEMCARD *, int, char *);
extern "C" int set(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classSAVELOAD::load_sub01(void)
{
    SAVELOAD_INDEX *pIdx;

    pIdx = &mIndex[mSlot_no];
    switch (mRno2) {
    case 0:
        mDisp_top_file_no = 0;
        if (mcd_sys_info(&Memcard, mSlot_no, 0) <= 0 && result_error_check() >= 0) {
            mRno2++;
        }
        break;
    case 1:
        if (mcd_sys_chgdir(&Memcard, mSlot_no, 0) <= 0 && result_error_check() >= 0) {
            mRno2++;
        }
        break;
    case 2:
        if (!mcd_sys_getdir(&Memcard, mSlot_no, 0) && result_error_check() >= 0) {
            if (mcd_search_dir_entry(&Memcard, mSlot_no, DAT_004a1330) < 0 ||
                mcd_search_dir_entry(&Memcard, mSlot_no, DAT_004a1410) < 0) {
                mRno2 = 0;
                mErr_proc_flag = 1;
                mErr_no = 4;
            } else {
                mRno2++;
            }
        }
        break;
    case 3:
        if (load_system_file()) {
            mRno2++;
            mFile_no = 0;
        }
        break;
    case 4:
        if (load_index_file()) {
            int i;
            unsigned int on_data;

            on_data = 0;
            mIndex[mSlot_no] = tmpIndex_data;
            for (i = 0; i < 10; i++) {
                if (on_data == 0 && FILE_USED(pIdx, i)) {
                    mFile_no = i;
                }
                on_data = (unsigned short)(on_data | FILE_USED(pIdx, i));
            }
            if (mFile_no - mDisp_top_file_no > 3) {
                mDisp_top_file_no = mFile_no - 3;
            }
            if (on_data == 0) {
                mRno2 = 0;
                mErr_proc_flag = 1;
                mErr_no = 4;
            } else {
                mRno2++;
            }
        }
        break;
    case 5:
        if (mMsg_timer == 0) {
            mRno2++;
            mDisp_status = 2;
            mMsg_timer = 100;
            set(&Message, 39, DAT_0055140f ? 5 : 2, 0);
        }
        break;
    case 6:
        int i;

        if (Memcard.mSlot[mSlot_no].mState) {
            mRno1 = 0;
            mErr_proc_flag = 0;
            mRno3 = 0;
            mRno2 = 0;
            break;
        }

        if ((mPad_rep & 0x20) && mFile_no) {
            for (i = mFile_no - 1; i >= 0; i--) {
                if (((FILE_USED(pIdx, i) != 0) ^ 1) == 0) {
                    mFile_no = i;
                    if (mFile_no < mDisp_top_file_no) {
                        mDisp_top_file_no = mFile_no;
                    }
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    break;
                }
            }
        }
        if ((mPad_rep & 0x10) && mFile_no < 9) {
            for (i = mFile_no + 1; i < 10; i++) {
                if (((FILE_USED(pIdx, i) != 0) ^ 1) == 0) {
                    mFile_no = i;
                    if (mFile_no - mDisp_top_file_no > 3) {
                        mDisp_top_file_no = mFile_no - 3;
                    }
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    break;
                }
            }
        }
        if (mPad_trg & 1) {
            mRno2++;
            mMsg_timer = 100;
            set(&Message, 40, DAT_0055140f ? 5 : 2, 0);
            se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
        } else if (mPad_trg & 2) {
            mRno1 = 0;
            mRno2 = 3;
            mMsg_timer = 0;
            se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    case 7:
        if (Memcard.mSlot[mSlot_no].mState) {
            mRno1 = 0;
            mErr_proc_flag = 0;
            mRno3 = 0;
            mRno2 = 0;
            break;
        }
        switch (Message.mAnswer) {
        case 1:
            mRno1 = 2;
            mRno3 = 0;
            mRno2 = 0;
            mErr_proc_flag = 0;
            break;
        case 2:
            mRno1 = 1;
            mRno2 = 5;
            mMsg_timer = 0;
            break;
        }
        break;
    }
}

#endif
