// Recovered from c_saveload.cpp: error_sub02 at 0x33fc10, 2336 bytes.
// fable2 clean C

// Recovered from c_saveload.cpp: classSAVELOAD::error_sub02 at 0x33fc10, 2336 bytes.
// Card step for a card without save data: asks whether to create the save,
// makes the directory, writes the save file and the three icon files, then
// keeps the written blocks.

#ifndef RECOVERED_ERROR_SUB02_CPP
#define RECOVERED_ERROR_SUB02_CPP

class classTEX_HANDLE;

struct SAVELOAD_SYSTEM {
    int mData[512];
    unsigned char m800;             // +0x800
    unsigned char mSlot_flag;       // +0x801
    signed char mSlot_no;           // +0x802
    char _pad_803[23];
    unsigned int mSum;              // +0x81c
    unsigned int mXor;              // +0x820
};

struct SAVELOAD_USER {
    long mData[620];
    char _pad_1360[24];
    unsigned int mSum;              // +0x1378
    unsigned int mXor;              // +0x137c
};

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
    unsigned char _pad_5e[0x84 - 0x5e];
    SAVELOAD_SYSTEM mSystem;        // +0x84
    SAVELOAD_INDEX mIndex[2];       // +0x8a8
    SAVELOAD_USER mUser;            // +0xca8

    int result_error_check();
    int create_save_file(void);
    int create_icon_file(char *name, void *mem, int size);
    void decision_system_data(void);
    void error_sub02(void);

    // Shows a message; number 31 is given a shorter display time.
    void mess_set(int no);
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
};

class classMESSAGE {
public:
    unsigned char _p0[0x4f0e];
    short mAnswer;                  // +0x4f0e
};

extern classMEMCARD Memcard;
extern classMESSAGE Message;
extern SAVELOAD_SYSTEM tmpSystem_data;
extern SAVELOAD_INDEX tmpIndex_data;
extern SAVELOAD_USER tmpUser_data;
extern unsigned char DAT_0046f1e0[];
extern unsigned char DAT_0055140f;
// Pooled strings first used by earlier functions of the file:
// "/BESLES-52950SOR/", "sor_nml.ico", "sor_del.ico", "icon.sys".
extern char DAT_004a1390[];
extern char DAT_004a13a8[];
extern char DAT_004a13b8[];
extern char DAT_004a13c8[];

extern "C" int mcd_sys_info(classMEMCARD *, int, int);
extern "C" int mcd_sys_chgdir(classMEMCARD *, int, int);
extern "C" int mcd_sys_mkdir(classMEMCARD *, int, int);
extern "C" char *FUN_00127870(char *, const char *);
extern "C" int set(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

inline void classSAVELOAD::mess_set(int no)
{
    if (no == 31 || no == 31) {
        mMsg_timer = 70;
    } else {
        mMsg_timer = 100;
    }
    set(&Message, no, DAT_0055140f ? 5 : 2, 0);
}

void classSAVELOAD::error_sub02(void)
{
    switch (mErr_rno) {
    case 0:
        mProcess_id = 0;
        if (mcd_sys_info(&Memcard, mSlot_no, 0) <= 0) {
            if (Memcard.mSlot[mSlot_no].mResult < -4) {
                mErr_rno = 0;
                mErr_proc_flag = 1;
                mErr_no = 1;
            } else if (mStatus != 1 && Memcard.mSlot[mSlot_no].mFree < 166) {
                mErr_rno = 0;
                mErr_proc_flag = 1;
                mErr_no = 6;
            } else {
                mErr_rno++;
            }
        }
        break;
    case 1:
        if (mMsg_timer) {
            break;
        }
        mErr_rno++;
        if (mStatus == 1) {
            mRno1 = 0;
            mRno2 = 3;
            mErr_proc_flag = 0;
            mErr_rno = 0;
            mRno3 = 0;
            mess_set(mSlot_no == 0 ? 35 : 79);
        } else if (mSlot_no == 0) {
            mess_set(2);
        } else {
            mess_set(3);
        }
        se_call(0x5000400, (unsigned int)this, 0, 0, 0, 0);
        break;
    case 2:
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
            mProcess_id = 2;
            if (mSlot_no == 0) {
                mess_set(4);
            } else {
                mess_set(5);
            }
            FUN_00127870(Memcard.mSlot[mSlot_no].mDir, DAT_004a1390);
            break;
        case 2:
            mRno1 = 0;
            mRno2 = mStatus ? 3 : 4;
            mErr_proc_flag = 0;
            mErr_rno = 0;
            mRno3 = 0;
            if (mStatus == 0) {
                mess_set(7);
            }
            break;
        }
        break;
    case 3:
        if (mcd_sys_info(&Memcard, mSlot_no, 0) <= 0) {
            if (result_error_check() >= 0) {
                mErr_rno++;
            }
            if (Memcard.mSlot[mSlot_no].mFormat && Memcard.mSlot[mSlot_no].mFree < 166) {
                mErr_rno = 0;
                mErr_proc_flag = 1;
                mErr_no = 6;
            }
        }
        break;
    case 4:
        if (mcd_sys_chgdir(&Memcard, mSlot_no, 0) <= 0) {
            if (Memcard.mSlot[mSlot_no].mResult == -4) {
                mErr_rno++;
            } else if (result_error_check() >= 0) {
                mErr_rno = 6;
            }
        }
        break;
    case 5:
        if (mcd_sys_mkdir(&Memcard, mSlot_no, 0) <= 0 && result_error_check() >= 0) {
            mErr_rno = 4;
        }
        break;
    case 6:
        if (create_save_file()) {
            mErr_rno++;
        }
        break;
    case 7:
        if (create_icon_file(DAT_004a13a8, mpIcon_data[0], mIcon_file_size[0])) {
            mErr_rno++;
        }
        break;
    case 8:
        mErr_rno++;
    case 9:
        if (create_icon_file(DAT_004a13b8, mpIcon_data[1], mIcon_file_size[1])) {
            mErr_rno++;
        }
        break;
    case 10:
        if (create_icon_file(DAT_004a13c8, DAT_0046f1e0, 964)) {
            mErr_rno++;
            mSystem = tmpSystem_data;
            mIndex[mSlot_no] = tmpIndex_data;
            mUser = tmpUser_data;
            decision_system_data();
            mess_set(6);
            se_call(0x12000400, (unsigned int)this, 0, 0, 0, 0);
            mSys_save_comp_flag = 1;
            mProcess_id = 0;
        }
        break;
    case 11:
        if (mMsg_timer) {
            break;
        }
        if (mStatus != 0) {
            if (mStatus != 3) {
                mRno1 = 1;
                mErr_proc_flag = 0;
                mErr_rno = 0;
                mRno3 = 0;
                mRno2 = 0;
                FUN_00127870(Memcard.mSlot[mSlot_no].mDir, DAT_004a1390);
                if (mSlot_no == 0) {
                    mess_set(31);
                } else {
                    mess_set(32);
                }
            } else {
                mRno1 = 0;
                mErr_proc_flag = 0;
                mErr_rno = 0;
                mRno3 = 0;
                mRno2 = 0;
            }
        } else {
            mRno0++;
            mDisp_rno = 0;
            mErr_rno = 0;
            mRno3 = 0;
            mRno2 = 0;
            mRno1 = 0;
        }
        break;
    }
}

#endif
