// Recovered from c_effect_common.cpp: overlay_init at 0x1ebf90, 576 bytes.

#ifndef RECOVERED_OVERLAY_INIT_CPP
#define RECOVERED_OVERLAY_INIT_CPP

// Recovered from c_effect_common.cpp: classEFC_SYS_COMMON::overlay_init at 0x1ebf90, 576 bytes.
// Resets the effect system for a new overlay. The work count is raised to at
// least 1024 and, unless flag is set, the work pool (192 bytes each) is
// allocated from free work memory. Overlay info slots after the resident ones
// are cleared and marked unused, the entry table is cleared, and the work
// pool is linked into a double list. Then the attribute masks, set flags,
// data buffers, camera vectors, clip distance (5000), pre-loop frames (60)
// and slow-loop count (4) go back to their defaults.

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
    unsigned char _pad_24[8];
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
    void overlay_init(unsigned short Efc_work_num, unsigned int flag);
};

extern int DAT_004ea140;
extern EFC_OVERLAY_INFO DAT_004fe100[32];
extern unsigned char DAT_004fe380[];
extern "C" void * free_work_malloc(classSYSTEM *, unsigned int);
extern "C" void * memset(void *, int, unsigned int);

void classEFC_SYS_COMMON::overlay_init(unsigned short Efc_work_num, unsigned int flag)
{
    classEFC_WORK * pEw;
    unsigned int ctr;
    unsigned int max;

    mEfc_work_num = Efc_work_num;
    if (Efc_work_num < 1024) {
        mEfc_work_num = 1024;
    }
    if (flag == 0) {
        mpWork = (classEFC_WORK *)free_work_malloc((classSYSTEM *)&DAT_004ea140, mEfc_work_num * sizeof(classEFC_WORK));
    }
    memset(&DAT_004fe100[mResident_info_num], 0, (32 - mResident_info_num) * sizeof(EFC_OVERLAY_INFO));
    for (ctr = mResident_info_num; ctr < 32; ctr++) {
        DAT_004fe100[ctr].mId = 0xffff;
    }
    memset(DAT_004fe380, 0, 896);
    max = mEfc_work_num - 1;
    mFree_num = 0;
    mUse_num = 0;
    pEw = mpWork;
    mpTop = pEw;
    pEw->mpPrev = 0;
    pEw->mpNext = pEw + 1;
    pEw->mStatus = 0;
    pEw = &mpWork[max];
    mpEnd = pEw;
    pEw->mpPrev = pEw - 1;
    pEw->mpNext = 0;
    pEw->mStatus = 0;
    for (ctr = 1; ctr < max; ctr++) {
        pEw = &mpWork[ctr];
        pEw->mpPrev = pEw - 1;
        pEw->mpNext = pEw + 1;
        pEw->mStatus = 0;
    }
    mEntry_off_attr = 0;
    mQuit_attr = 0;
    mPass_attr = 4;
    mEfc_ctrl_flag = 0;
    mpBuff1 = mpBuff0;
    mOverlay_info_num = 0;
    mOverlay_set_flag = 0;
    mExtra_set_flag = 0;
    mpOverlay_col_data_buff = 0;
    mpOverlay_col_data_buff2 = 0;
    mpOverlay_set_data_buff = 0;
    mpExtra_set_data_buff = 0;
    Vu0SetVectorXYZ1(mCam_pos, 0.0f, 0.0f, 0.0f);
    mCam_pos[3] = 0.0f;
    Vu0SetVectorXYZ1(mCam_ref, 0.0f, 0.0f, 0.0f);
    mCam_ref[3] = 0.0f;
    mClip_dist = 5000.0f;
    mPre_loop_frame = 60;
    mSlow_loop_num = 4;
    mEntry_off_cond_flag = 0;
    mSystem_timer = 0;
}

#endif
