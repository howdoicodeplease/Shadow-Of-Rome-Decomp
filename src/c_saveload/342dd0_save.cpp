// Recovered from c_saveload.cpp: save at 0x342dd0, 2484 bytes.
// classSAVELOAD::save, modelled on load(); clean C, no pragmas

// classSAVELOAD::save at 0x342dd0 (c_saveload.cpp)
// Save screen top level: sets up the screen, runs the save steps or the
// error steps through member tables, and returns 1 when it closes.

#ifndef RECOVERED_SAVE_CPP
#define RECOVERED_SAVE_CPP

class classTEX_HANDLE;
class classVRAM;
class classRESOURCE;
class classFADE_TASK;
class classTASK;
class classSAVEDATA;
extern char DAT_00551c00[];

struct SAVELOAD_SYSTEM { unsigned char d[2084]; };
struct SAVELOAD_INDEX { unsigned char d[512]; };
struct SAVELOAD_USER { unsigned char d[4992]; };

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

    int save(unsigned char save_type);
    void save_sub00(void);
    void save_sub01(void);
    void save_sub02(void);
    void error_sub00(void);
    void error_sub01(void);
    void error_sub02(void);
    void error_sub04(void);
    void error_sub05(void);
    void error_sub06(void);
    void disp(void);
};

class classPAD {
public:
    unsigned char _p[0xf10];
    unsigned int mOn;
    unsigned char _p1[4];
    unsigned int mTrg;
    unsigned int mRep;
};
class classSYSTEM {
public:
    unsigned char _p[0x28];
    unsigned int mSystem_flg;
    unsigned int mStatus_flg;
    unsigned int mStop_flg[5];
    unsigned int mStop_set[5];
};
struct MCD_SLOT {
    int mState;
    unsigned char _p[112];
};
class classMEMCARD {
public:
    unsigned char _p0;
    unsigned char mBusy;
    unsigned char _p1[0x288 - 2];
    MCD_SLOT mSlot[2];
};
class classMESSAGE {
public:
    unsigned char _p0[0x4f12];
    short mFlag;
    unsigned char _p1[0x4f6c - 0x4f14];
    int mReq;
};

typedef void (classSAVELOAD::*SL_PROC)(void);

extern classPAD Pad;
extern classSYSTEM System;
extern classMESSAGE Message;
extern classMEMCARD Memcard;
extern classRESOURCE Resource;
extern classVRAM Vram;
extern classFADE_TASK Fade_task;
extern classTASK Task;
extern SAVELOAD_SYSTEM tmpSystem_data;
extern SAVELOAD_INDEX tmpIndex_data;
extern SAVELOAD_USER tmpUser_data;
extern SL_PROC DAT_0055d730[3];
extern SL_PROC DAT_0055d790[8];
// The error step constants are pooled with the ones sys_save emits (same
// file, 16-byte stride), so they are read from there.
struct SL_PROC_CONST {
    SL_PROC mProc;
    int mPad;
};
extern const SL_PROC_CONST DAT_0046f860[7];
extern signed char DAT_004b1e64 __attribute__((section(".sdata")));
extern signed char DAT_004b1e6c __attribute__((section(".sdata")));

extern "C" {
void fade_out(classFADE_TASK *, int, int, int, int, unsigned int);
void fade_in(classFADE_TASK *, int, int, int, int, unsigned int);
void frame_free(classVRAM *, int);
void frame_init(classVRAM *, int);
void demo_data_load(classRESOURCE *, int, int);
void subscreen_data_load(classRESOURCE *, unsigned char *, int, int);
classTEX_HANDLE *get_tex_handle(classVRAM *, int, unsigned int);
void se_call(unsigned int, void *, int, int, int, int);
int mcd_sys_check(classMEMCARD *, unsigned char, int);
void sleep(classTASK *, int);
void set_save_point(classSAVEDATA *);
}

int classSAVELOAD::save(unsigned char save_type)
{
    int result;
    int i;
    char *p;

    mPad_trg = Pad.mTrg;
    mPad_rep = Pad.mRep;
    mPad_on = Pad.mOn;
    switch (mRno0) {
    case 0:
        mRno0++;
        mRno1 = mRno2 = mRno3 = mDisp_rno = 0;
        mStatus = 2;
        mSave_type = save_type;
        mErr_proc_flag = mExit_flag = (short)(mCheck_slot = 0);
        mIcon_data_cnt = 0;
        mAccess_complite = 0;
        mDisp_status = 0;
        mResource_count = 0;
        p = (char *)&tmpSystem_data;
        for (i = 0; i < sizeof(SAVELOAD_SYSTEM); i++) *p++ = 0;
        p = (char *)&tmpIndex_data;
        for (i = 0; i < sizeof(SAVELOAD_INDEX); i++) *p++ = 0;
        p = (char *)&tmpUser_data;
        for (i = 0; i < sizeof(SAVELOAD_USER); i++) *p++ = 0;
        System.mSystem_flg |= 0x20000000;
        System.mStop_flg[1] |= 0xffe00000;
        System.mStop_flg[0] |= 0xffe00000;
        System.mStop_set[1] &= ~0x20000000;
        System.mSystem_flg |= 0x1000;
        System.mStop_set[0] = System.mStop_set[1] | System.mStop_set[2] | System.mStop_set[3] | System.mStop_set[4];
        fade_out(&Fade_task, 1, 0, 0, 0, 0xfffffd);
        if (save_type == 0) set_save_point((classSAVEDATA *)DAT_00551c00);
        System.mSystem_flg &= ~0x8000;
        frame_free(&Vram, 9);
        frame_init(&Vram, 9);
        mpSaveload_adr = (unsigned char *)0xb30000;
        demo_data_load(&Resource, 6, 0);
        demo_data_load(&Resource, 6, 2);
        break;
    case 1:
        mRno0++;
        subscreen_data_load(&Resource, mpResource_adr[0], 11, 0);
        subscreen_data_load(&Resource, mpResource_adr[1], 11, 1);
        mpTex_handle[0] = get_tex_handle(&Vram, 9, 0xb23);
        mpTex_handle[1] = get_tex_handle(&Vram, 9, 0x10b23);
        se_call(0x7000400, this, 0, 0, 0, 0);
        fade_in(&Fade_task, 20, 0, 0, 0, 0xfffffd);
        break;
    case 2:
        if (mMsg_timer) mMsg_timer--;
        if (!Memcard.mBusy && !mAccess_complite) {
            switch (mcd_sys_check(&Memcard, mCheck_slot, 0)) {
            case 1:
            case 0:
                Memcard.mSlot[mCheck_slot].mState = 0;
                break;
            case -1:
            case -2:
                Memcard.mSlot[mCheck_slot].mState = 1;
                break;
            default:
                Memcard.mSlot[mCheck_slot].mState = -1;
                break;
            }
            mCheck_slot ^= 1;
        }
        if (!mErr_proc_flag) {
            if (!DAT_004b1e64) {
                DAT_0055d730[0] = &classSAVELOAD::save_sub00;
                DAT_0055d730[1] = &classSAVELOAD::save_sub01;
                DAT_0055d730[2] = &classSAVELOAD::save_sub02;
                DAT_004b1e64 = 1;
            }
            if (Memcard.mSlot[0].mState == 1 && mProcess_id == 0) {
                mRno2 = 0;
                mRno1 = 0;
            }
            if (Memcard.mSlot[1].mState == 1 && mProcess_id == 0) {
                mRno2 = 0;
                mRno1 = 0;
            }
            (this->*DAT_0055d730[mRno1])();
        } else {
            if (!DAT_004b1e6c) {
                DAT_0055d790[0] = 0;
                DAT_0055d790[1] = DAT_0046f860[0].mProc;    // error_sub00
                DAT_0055d790[2] = DAT_0046f860[1].mProc;    // error_sub01
                DAT_0055d790[3] = DAT_0046f860[2].mProc;    // error_sub02
                DAT_0055d790[4] = DAT_0046f860[3].mProc;    // error_sub02
                DAT_0055d790[5] = DAT_0046f860[4].mProc;    // error_sub04
                DAT_0055d790[6] = DAT_0046f860[5].mProc;    // error_sub05
                DAT_0055d790[7] = DAT_0046f860[6].mProc;    // error_sub06
                DAT_004b1e6c = 1;
            }
            (this->*DAT_0055d790[mErr_no])();
        }
        disp();
        break;
    case 3:
        mRno0++;
        se_call(0x8000400, this, 0, 0, 0, 0);
        fade_out(&Fade_task, 20, 0, 0, 0, 0xfffffd);
        disp();
        break;
    case 4:
        disp();
        if (Message.mFlag) Message.mReq = 1;
        sleep(&Task, 2);
        mRno0++;
        System.mSystem_flg &= ~0x20000000;
        System.mSystem_flg &= ~0x10000;
        System.mSystem_flg &= ~0x8000;
        break;
    case 5:
        mRno3 = 0;
        mRno2 = 0;
        mRno1 = 0;
        mRno0 = 0;
        System.mStop_flg[1] &= 0x1fffff;
        System.mStop_flg[0] = System.mStop_flg[1] | System.mStop_flg[2] | System.mStop_flg[3] | System.mStop_flg[4];
        System.mStatus_flg &= ~0x4000000;
        System.mSystem_flg &= ~0x1000;
        frame_free(&Vram, 9);
        fade_in(&Fade_task, 20, 0, 0, 0, 0xfffffd);
        return 1;
    }
    return 0;
}

#endif
