// Recovered from c_saveload.cpp: boot_sub01 at 0x344f90, 1456 bytes.
// fable2 clean C

// Recovered from c_saveload.cpp: classSAVELOAD::boot_sub01 at 0x344f90, 1456 bytes.
// Boot check, load step: reads the system and index blocks, then the user
// file named by the system block, and copies them into the work area.

#ifndef RECOVERED_BOOT_SUB01_CPP
#define RECOVERED_BOOT_SUB01_CPP

class classTEX_HANDLE;

struct SAVELOAD_INDEX {
    int mFile[120];                 // ten 48-byte file records
    char mName[24];                 // +0x1e0
    int mSum;                       // +0x1f8
    int mXor;                       // +0x1fc
};

// First byte of a file record: set once the file holds a save.
#define FILE_USED(pIdx, no) (((unsigned char *)(pIdx))[(no) * 48])

struct SAVELOAD_SYSTEM {
    int mData[512];
    unsigned char mVersion;         // +0x800
    unsigned char mSlot_flag;
    signed char mFile_no;           // file to load at boot, -1 for none
    char mPad[23];
    unsigned int mSum;
    unsigned int mXor;
};

struct SAVELOAD_USER {
    long mData[620];
    char mPad[24];
    unsigned int mSum;
    unsigned int mXor;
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
    unsigned char _pad_5e[0x84 - 0x5e];
    SAVELOAD_SYSTEM mSystem;        // +0x84
    SAVELOAD_INDEX mIndex[2];       // +0x8a8
    SAVELOAD_USER mUser[2];         // +0xca8

    int result_error_check();
    int load_system_file();
    int load_index_file();
    int load_user_file();
    void decision_system_data();
    void mess_set(int no);
    void boot_sub01(void);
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
extern SAVELOAD_SYSTEM tmpSystem_data;
extern SAVELOAD_USER tmpUser_data;
extern long DAT_00551c00[];
extern unsigned char DAT_004be2d8;
extern unsigned char DAT_0055140f;
// Pooled strings first used by earlier functions of the file.
extern char DAT_004a1330[];
extern char DAT_004a1410[];

extern "C" int mcd_sys_info(classMEMCARD *, int, int);
extern "C" int mcd_sys_chgdir(classMEMCARD *, int, int);
extern "C" int mcd_sys_getdir(classMEMCARD *, int, int);
extern "C" int mcd_search_dir_entry(classMEMCARD *, int, char *);
extern "C" void *FUN_00125ba0(void *, const void *, unsigned int);
extern "C" int set(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

inline void classSAVELOAD::mess_set(int no)
{
    mMsg_timer = 100;
    set(&Message, no, DAT_0055140f ? 5 : 2, 0);
}

void classSAVELOAD::boot_sub01(void)
{
    switch (mRno2) {
    case 0:
        if (mMsg_timer == 0) {
            mRno2++;
            if (mSlot_no == 0) {
                mess_set(56);
            } else {
                mess_set(57);
            }
        }
        break;
    case 1:
        if (load_system_file()) {
            mRno2++;
        }
        break;
    case 2:
        if (load_index_file()) {
            mRno2++;
        }
        break;
    case 3:
        if (tmpSystem_data.mFile_no < 0) {
            mRno2++;
        } else {
            mRno2 = 6;
            mFile_no = tmpSystem_data.mFile_no;
        }
        break;
    case 4:
        if (mMsg_timer == 0) {
            mRno2++;
            mSystem = tmpSystem_data;
            decision_system_data();
            if (mSlot_no == 0) {
                mess_set(17);
            } else {
                mess_set(18);
            }
            se_call(0x12000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    case 5:
        if (mMsg_timer == 0) {
            mRno0++;
            mDisp_rno = 0;
            mRno3 = 0;
            mRno2 = 0;
            mRno1 = 0;
        }
        break;
    case 6:
        if (load_user_file()) {
            mRno2++;
        }
        break;
    case 7:
        if (mMsg_timer == 0) {
            mRno2++;
            mSystem = tmpSystem_data;
            mUser[0] = tmpUser_data;
            mUser[1] = mUser[0];
            decision_system_data();
            FUN_00125ba0(DAT_00551c00, &mUser[0], 4960);
            if (mSlot_no == 0) {
                mess_set(17);
            } else {
                mess_set(18);
            }
            se_call(0x12000400, (unsigned int)this, 0, 0, 0, 0);
            mProcess_id = 0;
            mAccess_complite = 1;
            DAT_004be2d8 |= 3;
        }
        break;
    case 8:
        if (mMsg_timer == 0) {
            mRno0++;
            mDisp_rno = 0;
            mRno3 = 0;
            mRno2 = 0;
            mRno1 = 0;
            mExit_flag = 1;
        }
        break;
    }
}

#endif
