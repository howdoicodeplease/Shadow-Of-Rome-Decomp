// Recovered from c_saveload.cpp: save_sub02 at 0x3420a0, 1016 bytes.
// big10 clean C

#ifndef RECOVERED_SAVE_SUB02_CPP
#define RECOVERED_SAVE_SUB02_CPP

// classSAVELOAD::sys_save_sub02  0x340df0  (664 bytes)
// from c_saveload.cpp.  System-data save steps: shows the "saving" message,
// writes the system file and keeps the written data, shows the "saved"
// message with a sound, then waits for the message to close.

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
    SAVELOAD_USER mUser_bak;        // +0x2028

    int save_system_file(void);
    void decision_system_data(void);
    void save_sub02(void);
    int save_user_file(void);

    // Shows a message; number 31 is given a shorter display time.
    void mess_set(int no);
};


class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
    void reset(void);
};

extern classMESSAGE DAT_004f0830;
extern SAVELOAD_SYSTEM DAT_0055b930;
extern SAVELOAD_INDEX DAT_0055c160;
extern SAVELOAD_USER DAT_0055c360;
extern unsigned char DAT_004be2d8;
extern char DAT_00552f60;
extern char DAT_00551c00;

extern "C" void *FUN_00125ba0(void *, const void *, unsigned int);
extern short DAT_004f5742;
extern unsigned char DAT_0055140f;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

inline void classSAVELOAD::mess_set(int no)
{
    if (no == 31 || no == 31) {
        mMsg_timer = 70;
    } else {
        mMsg_timer = 100;
    }
    DAT_004f0830.set(no, DAT_0055140f ? 5 : 2, 0);
}

void classSAVELOAD::save_sub02(void)
{
    switch (mRno2) {
    case 0:
        mRno2++;
        if (mSlot_no == 0)
            mess_set(49);
        else
            mess_set(50);
        mProcess_id = 4;
        mDisp_status = 3;
        break;
    case 1:
        if (save_user_file()) {
            mRno2++;
            if (mSave_count < 999)
                mSave_count++;
            mSystem = DAT_0055b930;
            mIndex[mSlot_no] = DAT_0055c160;
            mUser = DAT_0055c360;
            mUser_bak = mUser;
            decision_system_data();
            DAT_004be2d8 |= 3;
            FUN_00125ba0(&DAT_00552f60, &DAT_00551c00, 4960);
        }
        break;
    case 2:
        if (mMsg_timer)
            break;
        mRno2++;
        mess_set(51);
        se_call(0x12000400, (unsigned int)this, 0, 0, 0, 0);
        mProcess_id = 0;
        break;
    case 3:
        if (DAT_004f5742 == 0) {
            mRno0 = 3;
            mRno3 = 0;
            mRno2 = 0;
            mRno1 = 0;
        }
        break;
    }
}

#endif
