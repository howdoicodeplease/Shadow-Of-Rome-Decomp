// Recovered from c_saveload.cpp: boot_sub00 at 0x345540, 1344 bytes.
// fable2 clean C

// Recovered from c_saveload.cpp: classSAVELOAD::boot_sub00 at 0x345540, 1344 bytes.
// Boot check, card step: looks at both slots in turn, notes what is wrong
// with each in mBoot_err_bit, and goes on when a slot holds the save folder.

#ifndef RECOVERED_BOOT_SUB00_CPP
#define RECOVERED_BOOT_SUB00_CPP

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
    int boot_error_check();
    void mess_set(int no);
    void boot_sub00(void);
};

struct MCD_SLOT {
    int mStatus;                    // +0x00
    int mFree;                      // +0x04
    int mResult;                    // +0x08
    int mFormat;                    // +0x0c
    char mDir[80];                  // +0x10
    int mState;                     // +0x60
    unsigned char _p[16];
};

class classMEMCARD {
public:
    unsigned char _p0[0x228];
    MCD_SLOT mSlot[2];              // +0x228

    // The inline accessors matter: they give the retail register use.
    int get_status(int no) { return mSlot[no].mStatus; }
    int get_free(int no) { return mSlot[no].mFree; }
    int get_result(int no) { return mSlot[no].mResult; }
};

class classMESSAGE {
public:
    unsigned char _p0[0x4f0e];
    short mAnswer;                  // +0x4f0e
};

extern classMEMCARD Memcard;
extern classMESSAGE Message;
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

inline void classSAVELOAD::mess_set(int no)
{
    mMsg_timer = 100;
    set(&Message, no, DAT_0055140f ? 5 : 2, 0);
}

void classSAVELOAD::boot_sub00(void)
{
    int ret;

    switch (mRno2) {
    case 0:
        mRno2++;
        mFile_no = 0;
        mSlot_no = 0;
        mBoot_err_bit[1] = 0;
        mBoot_err_bit[0] = 0;
        mess_set(29);
        break;
    case 1:
        ret = mcd_sys_info(&Memcard, mSlot_no, 0);
        if (ret > 0) {
            break;
        }
        if (ret <= -5 || Memcard.get_status(mSlot_no) != 2) {
            mBoot_err_bit[mSlot_no] |= 1;
            if (mSlot_no == 0) {
                mSlot_no++;
            } else {
                boot_error_check();
            }
        } else {
            mRno2++;
        }
        break;
    case 2:
        ret = mcd_sys_chgdir(&Memcard, mSlot_no, 0);
        if (ret > 0) {
            break;
        }
        if (ret != 0) {
            switch (ret) {
            case -2:
                mBoot_err_bit[mSlot_no] |= 2;
                break;
            case -4:
                if (Memcard.get_free(mSlot_no) < 166) {
                    mBoot_err_bit[mSlot_no] |= 0x10;
                } else {
                    mBoot_err_bit[mSlot_no] |= 4;
                }
                break;
            case -6:
                mBoot_err_bit[mSlot_no] |= 8;
                break;
            case -5:
            default:
                mBoot_err_bit[mSlot_no] |= 1;
                break;
            }
            if (mSlot_no == 0) {
                mRno2 = 1;
                mSlot_no++;
            } else {
                boot_error_check();
            }
        } else {
            mRno2++;
        }
        break;
    case 3:
        if (mcd_sys_getdir(&Memcard, mSlot_no, 0)) {
            break;
        }
        ret = Memcard.get_result(mSlot_no);
        if (ret < 0) {
            switch (ret) {
            case -2:
                mBoot_err_bit[mSlot_no] |= 2;
                break;
            case -4:
                if (Memcard.get_free(mSlot_no) < 166) {
                    mBoot_err_bit[mSlot_no] |= 0x10;
                } else {
                    mBoot_err_bit[mSlot_no] |= 4;
                }
            case -6:
                mBoot_err_bit[mSlot_no] |= 8;
                break;
            case -5:
            default:
                mBoot_err_bit[mSlot_no] |= 1;
                break;
            }
            if (mSlot_no == 0) {
                mRno2 = 1;
                mSlot_no++;
            } else {
                boot_error_check();
            }
        } else if (mcd_search_dir_entry(&Memcard, mSlot_no, DAT_004a1330) < 0 ||
                   mcd_search_dir_entry(&Memcard, mSlot_no, DAT_004a1410) < 0) {
            if (Memcard.get_free(mSlot_no) < 166) {
                mBoot_err_bit[mSlot_no] |= 0x10;
            } else {
                mBoot_err_bit[mSlot_no] |= 4;
            }
            if (mSlot_no == 0) {
                mRno2 = 1;
                mSlot_no++;
            } else {
                boot_error_check();
            }
        } else {
            mRno1++;
            mErr_proc_flag = 0;
            mErr_rno = 0;
            mRno3 = 0;
            mRno2 = 0;
        }
        break;
    case 4:
        if (Memcard.mSlot[0].mState > 0 || Memcard.mSlot[1].mState > 0) {
            mRno1 = 0;
            mErr_proc_flag = 0;
            mRno3 = 0;
            mRno2 = 0;
            break;
        }
        switch (Message.mAnswer) {
        case 1:
            mRno0++;
            mDisp_rno = 0;
            mRno3 = 0;
            mRno2 = 0;
            mRno1 = 0;
            break;
        case 2:
            mErr_proc_flag = 0;
            mRno3 = 0;
            mRno2 = 0;
            break;
        }
        break;
    }
}

#endif
