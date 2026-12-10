// Recovered from c_salvo_check.cpp: area_init at 0x3b0c90, 472 bytes.
// classSALVO_CHECK::area_init: work_del inline, memset at 0x125d58

#ifndef RECOVERED_AREA_INIT_CPP
#define RECOVERED_AREA_INIT_CPP

// classSALVO_CHECK::area_init (0x3b0c90): resets the crowd salvo checker
// for a new area. Clears the work and list heads, unlinks and frees every
// salvo entry of type 7, resets the chain, stack and research masks, arms
// the checker when the area allows salvos (pad flag and audience check),
// reads the area gimmick and makes sure no reduce counter is 0.

class classAUDIENCE {
public:
    int salvo_area_check(unsigned short, unsigned char);
};

struct SALVO_WORK {
    signed char be_flag;            // +0x00
    unsigned char type;             // +0x01
    unsigned char _pad_2[0xc - 2];
    unsigned char group;            // +0x0c
    unsigned char _pad_d[0x20 - 0xd];
    SALVO_WORK * pPrev;             // +0x20
    SALVO_WORK * pNext;             // +0x24
    unsigned char _pad_28[0x30 - 0x28];
};

class classSALVO_CHECK {
public:
    unsigned char _pad_0[8];
    unsigned int mRoom_gimmick;     // +0x8
    unsigned char _pad_c[4];
    SALVO_WORK mWork[16];           // +0x10
    SALVO_WORK * mpHead[256];       // +0x310
    signed char mBe_flag;           // +0x710
    unsigned char _pad_711[3];
    short mChain_timer;             // +0x714
    short mChain_cnt;               // +0x716
    int mLast_point;                // +0x718
    signed char mPrev_ok_id;        // +0x71c
    unsigned char _pad_71d[0x830 - 0x71d];
    unsigned short mSalvo_reduce_cnt[256]; // +0x830
    unsigned int mResearch_mask_flag[8];   // +0xa30
    unsigned char _pad_a50[4];
    unsigned int mA54;              // +0xa54
    unsigned int mA58;              // +0xa58
    unsigned char _pad_a5c[0xc5c - 0xa5c];
    short mSalvo_point_stack_num;   // +0xc5c
    short mSalvo_point_next_timer;  // +0xc5e

    void work_del(SALVO_WORK * pWork);
    void area_init(void);
};

extern classAUDIENCE DAT_004fe920;
extern unsigned int DAT_00552230;
extern unsigned short DAT_004be2e8;

extern "C" void * memset(void *, int, unsigned int);
unsigned int Get_area_gimmick(void);

inline void classSALVO_CHECK::work_del(SALVO_WORK * pWork)
{
    if (pWork->be_flag) {
        if (pWork == mpHead[pWork->group]) {
            mpHead[pWork->group] = pWork->pNext;
        } else {
            if (pWork->pPrev) {
                pWork->pPrev->pNext = pWork->pNext;
            }
            if (pWork->pNext) {
                pWork->pNext->pPrev = pWork->pPrev;
            }
        }
    }
    pWork->be_flag = 0;
    pWork->pPrev = 0;
    pWork->pNext = 0;
}

void classSALVO_CHECK::area_init(void)
{
    int i;
    SALVO_WORK * pWork;

    memset(mWork, 0, sizeof(mWork));
    for (i = 0; i < 256; i++) {
        mpHead[i] = 0;
    }
    mChain_timer = 0;
    mChain_cnt = 1;
    pWork = mWork;
    for (i = 0; i < 16; i++, pWork++) {
        if (pWork->be_flag && pWork->type == 7 && pWork->be_flag) {
            work_del(pWork);
        }
    }
    mPrev_ok_id = -1;
    mSalvo_point_stack_num = 0;
    mSalvo_point_next_timer = 0;
    mLast_point = 0;
    for (i = 0; i < 8; i++) {
        mResearch_mask_flag[i] = 0;
    }
    mA54 = 0;
    mA58 = 0;
    mBe_flag = 0;
    if ((DAT_00552230 & 0x2000000) && DAT_004fe920.salvo_area_check(DAT_004be2e8, 7) > 0) {
        mBe_flag = 1;
    }
    mRoom_gimmick = Get_area_gimmick();
    for (i = 0; i < 256; i++) {
        if (!mSalvo_reduce_cnt[i]) {
            mSalvo_reduce_cnt[i] = 1;
        }
    }
}

#endif
