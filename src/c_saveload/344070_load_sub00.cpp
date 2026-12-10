// Recovered from c_saveload.cpp: load_sub00 at 0x344070, 968 bytes.
// big10 clean C

#ifndef RECOVERED_LOAD_SUB00_CPP
#define RECOVERED_LOAD_SUB00_CPP

// classSAVELOAD::load_sub00 at 0x342a00: load start: check both memory card
// slots, clear the file indexes, then let the player pick a slot.

class classTEX_HANDLE;

struct SAVELOAD_INDEX {
    unsigned char mData[512];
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

    void load_sub00(void);
    void mess_set(int no);
};

struct MCD_SLOT {
    char mDir[0x50];
    int mState;
    unsigned char _p[116 - 0x54];
};

class classMEMCARD {
public:
    unsigned char _p0[0x238];
    MCD_SLOT mSlot[2];              // +0x238
};

class classMESSAGE;

extern classMEMCARD DAT_004be5b0;
extern char DAT_004f0830;
extern unsigned char DAT_0055140f;
extern char DAT_004a1390[];

#define Memcard DAT_004be5b0
#define Message ((classMESSAGE *)&DAT_004f0830)

extern "C" int mcd_sys_info(classMEMCARD *, int, int);
extern "C" int set(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" char *FUN_00127870(char *, const char *);

inline void classSAVELOAD::mess_set(int no)
{
    if (no == 31) {
        mMsg_timer = 70;
    } else {
        mMsg_timer = 100;
    }
    set(Message, no, DAT_0055140f ? 5 : 2, 0);
}

static inline void mem_clear(char *p, unsigned int size)
{
    int i;

    for (i = 0; i < size; i++) *p++ = 0;
}

void classSAVELOAD::load_sub00(void)
{
    switch (mRno2) {
    case 0:
        mRno2++;
        mDisp_top_file_no = 0;
        mFile_no = 0;
        mSlot_no = 0;
        mDisp_status = 0;
        mess_set(29);
        break;
    case 1:
        if (mcd_sys_info(&Memcard, 0, 0) <= 0) mRno2++;
        break;
    case 2:
        if (mcd_sys_info(&Memcard, 1, 0) <= 0) mRno2++;
        break;
    case 3:
        if (mMsg_timer) break;
        mRno2++;
        mDisp_status = 1;
        mess_set(30);
        mem_clear((char *)&mIndex[0], 512);
        {
            int j;
            char *q;

            q = (char *)&mIndex[1];
            for (j = 0; j < 512u; j++) *q++ = 0;
        }
        break;
    case 4:
        if (mPad_trg & 0x30) {
            mSlot_no++;
            mSlot_no &= 1;
            se_call(0x03000400, (unsigned int)this, 0, 0, 0, 0);
        }
        if (mPad_trg & 1) {
            mRno1 = 1;
            mRno2 = 0;
            FUN_00127870(Memcard.mSlot[mSlot_no].mDir, DAT_004a1390);
            if (mSlot_no == 0) {
                mess_set(31);
            } else {
                mess_set(32);
            }
            se_call(0x04000400, (unsigned int)this, 0, 0, 0, 0);
        } else if (mPad_trg & 2) {
            mRno0++;
            mRno3 = 0;
            mRno2 = 0;
            mRno1 = 0;
            mExit_flag = -1;
            se_call(0x06000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    }
}

#endif
