// Recovered from c_saveload.cpp: create_save_file at 0x33ec20, 1396 bytes.
// fable2 clean C

// Recovered from c_saveload.cpp: classSAVELOAD::create_save_file at 0x33ec20, 1396 bytes.
// Creates the save file on a new card: clears the three blocks, then writes
// the system block, ten copies of the user block and the index block, one
// card step per call.

#ifndef RECOVERED_CREATE_SAVE_FILE_CPP
#define RECOVERED_CREATE_SAVE_FILE_CPP

struct SAVELOAD_SYSTEM { unsigned char d[2084]; };
struct SAVELOAD_INDEX { unsigned char d[512]; };

struct SAVELOAD_USER {
    unsigned char mSave[0xa58];
    unsigned int mPlay_time;        // +0xa58
    unsigned char _pad_a5c[0xcc0 - 0xa5c];
    unsigned char mArea;            // +0xcc0
    unsigned char _pad_cc1[0x1378 - 0xcc1];
    unsigned int mSum;              // +0x1378
    unsigned int mXor;              // +0x137c
};

class classSAVEDATA;

class classMEMCARD {
public:
    unsigned char _pad_0[2];
    short mMode;                    // +0x02
    int mSeek_pos;                  // +0x04
    int mSeek_mode;                 // +0x08
    unsigned char _pad_c[0x18 - 0xc];
    void *mpBuf;                    // +0x18
    int mSize;                      // +0x1c
    char mName[32];                 // +0x20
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

    void create_index_data(signed char);
    void create_system_data(void);
    int result_error_check();
    int create_save_file(void);
};

extern classMEMCARD Memcard;
extern classSAVEDATA DAT_00551c00;
extern SAVELOAD_SYSTEM tmpSystem_data;
extern SAVELOAD_INDEX tmpIndex_data;
extern SAVELOAD_USER tmpUser_data;
// "BESLES-52950SOR": pooled string first used by an earlier function of the file.
extern const char DAT_004a1330[];
extern unsigned char DAT_004be304;
extern unsigned int DAT_004be314;
extern unsigned int DAT_004ea168;

extern "C" char *FUN_00127870(char *, const char *);
extern "C" void *FUN_00125ba0(void *, const void *, unsigned int);
extern "C" int mcd_sys_open(classMEMCARD *, int, int);
extern "C" int mcd_sys_seek(classMEMCARD *, int, int);
extern "C" int mcd_sys_write(classMEMCARD *, int, int);
extern "C" int mcd_sys_close(classMEMCARD *, int, int);

static inline unsigned int calc_sum(unsigned char *p, unsigned int size)
{
    unsigned int sum = 0;
    int i;

    for (i = 0; i < size; i++) {
        sum += *p++;
    }
    return sum;
}

static inline unsigned int calc_xor(unsigned int *p, unsigned int size)
{
    unsigned int sum = 0;
    int i;

    for (i = 0; i < size; i++) {
        sum ^= *p++;
    }
    return sum;
}

int classSAVELOAD::create_save_file(void)
{
    int i;
    char *p;

    switch (mRno3) {
    case 0:
        mRno3++;
        Memcard.mMode = 0x200;
        FUN_00127870(Memcard.mName, DAT_004a1330);
        p = (char *)&tmpSystem_data;
        for (i = 0; i < sizeof(tmpSystem_data); i++) {
            *p++ = 0;
        }
        p = (char *)&tmpIndex_data;
        for (i = 0; i < sizeof(tmpIndex_data); i++) {
            *p++ = 0;
        }
        p = (char *)&tmpUser_data;
        for (i = 0; i < sizeof(tmpUser_data); i++) {
            *p++ = 0;
        }
        break;
    case 1:
        if (!mcd_sys_open(&Memcard, mSlot_no, 0) && result_error_check() >= 0) {
            mRno3++;
            mFile_no = -1;
            create_system_data();
            Memcard.mpBuf = &tmpSystem_data;
            Memcard.mSize = 2084;
        }
        break;
    case 2:
        if (!mcd_sys_write(&Memcard, mSlot_no, 0) && result_error_check() >= 0) {
            mRno3++;
            mFile_no = 0;
        }
        break;
    case 3:
        mRno3++;
        FUN_00125ba0(&tmpUser_data, &DAT_00551c00, 4960);
        tmpUser_data.mArea = DAT_004be304;
        tmpUser_data.mPlay_time = DAT_004be314;
        tmpUser_data.mSum = calc_sum((unsigned char *)&tmpUser_data, 0x1378);
        tmpUser_data.mXor = calc_xor((unsigned int *)&tmpUser_data, 0x1378 / 4);
        Memcard.mpBuf = &tmpUser_data;
        Memcard.mSize = 4992;
        break;
    case 4:
        if (!mcd_sys_write(&Memcard, mSlot_no, 0) && result_error_check() >= 0) {
            mFile_no++;
            if (mFile_no < 10) {
                mRno3--;
            } else {
                mRno3++;
                mFile_no = 0;
            }
        }
        break;
    case 5:
        mRno3++;
        for (i = 0; i < 10; i++) {
            create_index_data(i);
        }
        Memcard.mpBuf = &tmpIndex_data;
        Memcard.mSize = 512;
        break;
    case 6:
        if (!mcd_sys_write(&Memcard, mSlot_no, 0) && result_error_check() >= 0) {
            mRno3++;
            mFile_no = 0;
        }
        break;
    case 7:
        if (mcd_sys_close(&Memcard, mSlot_no, 0) <= 0 && result_error_check() >= 0) {
            mRno3 = 0;
            return 1;
        }
        break;
    }
    return 0;
}

#endif
