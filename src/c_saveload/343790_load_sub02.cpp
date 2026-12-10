// Recovered from c_saveload.cpp: load_sub02 at 0x343790, 728 bytes.
// group2 clean C: struct assignments of SYSTEM_DATA/SAVE_DATA (mwcc copies them member by member)

// classSAVELOAD::load_sub02 at 0x343790, 728 bytes.
// Load screen, final step: waits for the card, copies the loaded system and
// save blocks into place, installs the save and plays the confirm sound.

#ifndef RECOVERED_LOAD_SUB02_CPP
#define RECOVERED_LOAD_SUB02_CPP

class classTEX_HANDLE;
class classMESSAGE;

struct SYS_BLOCK {
    int mData[512];
};

struct SYS_NAME {
    signed char mName[23];
};

struct SYSTEM_DATA {
    SYS_BLOCK mBlock;               // +0x000
    unsigned char m800;
    unsigned char m801;
    signed char m802;
    SYS_NAME mName;                 // +0x803
    int m81c;
    int m820;
};

struct SAVE_BLOCK {
    unsigned long mData[620];
};

struct SAVE_TAG {
    signed char mTag[24];
};

struct SAVE_DATA {
    SAVE_BLOCK mBlock;              // +0x0000
    SAVE_TAG mTag;                  // +0x1360
    int m1378;
    int m137c;
};

struct SAVELOAD_INDEX {
    int mFile[120];
    char mName[24];
    int mSum;
    int mXor;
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
    SYSTEM_DATA mSystem;            // +0x84
    SAVELOAD_INDEX mIndex[2];       // +0x8a8
    SAVE_DATA mSave;                // +0xca8

    int load_user_file();
    void decision_system_data(void);
    void load_sub02(void);
};

extern classMESSAGE DAT_004f0830;
extern SYSTEM_DATA DAT_0055b930;
extern SAVE_DATA DAT_0055c360;
extern unsigned char DAT_00551c00[];
extern unsigned char DAT_0055140f;

extern "C" int set(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" void FUN_00125ba0(void *, void *, int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classSAVELOAD::load_sub02(void)
{
    switch (mRno2) {
    case 0:
        mRno2++;
        if (mSlot_no == 0) {
            mMsg_timer = 100;
            set(&DAT_004f0830, 41, DAT_0055140f ? 5 : 2, 0);
        } else {
            mMsg_timer = 100;
            set(&DAT_004f0830, 42, DAT_0055140f ? 5 : 2, 0);
        }
        mProcess_id = 3;
        break;
    case 1:
        if (load_user_file()) {
            mRno2++;
        }
        break;
    case 2:
        if (mMsg_timer == 0) {
            mRno2++;
            mSystem = DAT_0055b930;
            mSave = DAT_0055c360;
            decision_system_data();
            FUN_00125ba0(DAT_00551c00, &mSave, 4960);
            mMsg_timer = 100;
            set(&DAT_004f0830, 43, DAT_0055140f ? 5 : 2, 0);
            se_call(0x12000400, (unsigned int)this, 0, 0, 0, 0);
            mProcess_id = 0;
            mAccess_complite = 1;
        }
        break;
    case 3:
        if (mMsg_timer == 0) {
            mRno0++;
            mRno3 = 0;
            mRno2 = 0;
            mRno1 = 0;
            mExit_flag = 1;
        }
        break;
    }
}

#endif
