// Recovered from c_effect_common.cpp: init_common at 0x1ec440, 256 bytes.
// big10 clean C

// classEFC_SYS_COMMON::init_common at 0x1ec440, 256 bytes.
// One-time effect system setup: clears the overlay info slots (marking them
// unused) and the entry table, points both data buffers at the shared
// buffer, resets the info counts, sets the two default tables and fills the
// move function table with the default mover.

#ifndef RECOVERED_INIT_COMMON_CPP
#define RECOVERED_INIT_COMMON_CPP

#include "include/vu0.h"

class classSYSTEM;

struct classEFC_WORK {
    unsigned char _pad_0[8];
    classEFC_WORK * mpPrev;         // +0x8
    classEFC_WORK * mpNext;         // +0xc
    unsigned char _pad_10[0x20];
    unsigned int mStatus;           // +0x30
    unsigned char _pad_34[0x8c];
};

struct EFC_OVERLAY_INFO {
    unsigned short mId;             // +0x0
    unsigned char _pad_2[0xe];
};

class classEFC_SYS_COMMON {
public:
    unsigned char mResident_info_num; // +0x0
    unsigned char mOverlay_info_num; // +0x1
    unsigned char mOverlay_set_flag; // +0x2
    unsigned char mExtra_set_flag;  // +0x3
    unsigned int mQuit_attr;        // +0x4
    unsigned int mEntry_off_attr;   // +0x8
    unsigned int mPass_attr;        // +0xc
    unsigned short mEfc_work_num;   // +0x10
    unsigned short mPre_loop_frame; // +0x12
    unsigned char mSlow_loop_num;   // +0x14
    unsigned char mEntry_off_cond_flag; // +0x15
    unsigned char _pad_16[2];
    unsigned int mEfc_ctrl_flag;    // +0x18
    float mClip_dist;               // +0x1c
    unsigned int mSystem_timer;     // +0x20
    void * mp24;                    // +0x24
    void * mp28;                    // +0x28
    void * mpOverlay_col_data_buff; // +0x2c
    void * mpOverlay_col_data_buff2; // +0x30
    void * mpOverlay_set_data_buff; // +0x34
    void * mpExtra_set_data_buff;   // +0x38
    unsigned char _pad_3c[4];
    sceVu0FVECTOR mCam_pos;         // +0x40
    sceVu0FVECTOR mCam_ref;         // +0x50
    unsigned int mUse_num;          // +0x60
    unsigned int mFree_num;         // +0x64
    classEFC_WORK * mpTop;          // +0x68
    classEFC_WORK * mpEnd;          // +0x6c
    unsigned int mpBuff0;           // +0x70
    unsigned int mpBuff1;           // +0x74
    classEFC_WORK * mpWork;         // +0x78
    void init_common(void);
};

extern int DAT_004ea140;
extern EFC_OVERLAY_INFO DAT_004fe100[32];
extern unsigned char DAT_004fe300[];
extern unsigned char DAT_004f6100[];
extern unsigned char DAT_0043c140[];
extern unsigned char DAT_0043f140[];
class classEFFECT;
void efc_default_move(classEFFECT *);
extern void (*DAT_004fe700[64])(classEFFECT *);
extern "C" void * free_work_malloc(classSYSTEM *, unsigned int);
extern "C" void * memset(void *, int, unsigned int);

void classEFC_SYS_COMMON::init_common(void)
{
    unsigned int ctr;

    memset(DAT_004fe100, 0, sizeof(DAT_004fe100));
    for (ctr = 0; ctr < 32; ctr++) {
        DAT_004fe100[ctr].mId = 0xffff;
    }
    memset(DAT_004fe300, 0, 1024);
    mpBuff0 = (unsigned int)DAT_004f6100;
    mpBuff1 = (unsigned int)DAT_004f6100;
    mOverlay_info_num = 0;
    mResident_info_num = 0;
    mp24 = DAT_0043c140;
    mp28 = DAT_0043f140;
    for (ctr = 0; ctr < 64; ctr++) {
        DAT_004fe700[ctr] = efc_default_move;
    }
}

#endif
