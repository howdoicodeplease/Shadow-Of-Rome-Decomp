// Recovered from c_saveload.cpp: sys_save_sub01 at 0x341090, 768 bytes.
// group2 clean C: load_sub01 template; return in the last inner case

// classSAVELOAD::sys_save_sub01 at 0x341090 (768 bytes, c_saveload.cpp).
// System save, card check: opens the card directory, makes sure both the
// system and index files exist, loads the index block into the slot and
// asks whether to overwrite.

#ifndef RECOVERED_SYS_SAVE_SUB01_CPP
#define RECOVERED_SYS_SAVE_SUB01_CPP

class classTEX_HANDLE;

struct SAVELOAD_FILES {
    int mFile[120];
};

struct SAVELOAD_NAME {
    signed char mName[24];
};

struct SAVELOAD_INDEX {
    SAVELOAD_FILES mFiles;          // ten 48-byte file records
    SAVELOAD_NAME mName;            // +0x1e0
    int mSum;                       // +0x1f8
    int mXor;                       // +0x1fc
};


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
    void sys_save_sub01(void);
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

void classSAVELOAD::sys_save_sub01(void)
{
    switch (mRno2) {
    case 0:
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
        if (load_index_file()) {
            mRno2++;
            mIndex[mSlot_no] = tmpIndex_data;
        }
        break;
    case 4:
        if (mMsg_timer == 0) {
            mRno2++;
            mMsg_timer = 100;
            set(&Message, 93, DAT_0055140f ? 5 : 2, 0);
        }
        break;
    case 5:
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
            mRno1 = 0;
            mErr_proc_flag = 0;
            mRno3 = 0;
            mRno2 = 0;
            return;
        }
        break;
    }
}

#endif
