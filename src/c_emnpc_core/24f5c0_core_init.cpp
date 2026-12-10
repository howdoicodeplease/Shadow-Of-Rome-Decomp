// Recovered from c_emnpc_core.cpp: core_init at 0x24f5c0, 1000 bytes.
// signed types, RAND() inline index, if/else around model_com_init comma test

#ifndef RECOVERED_CORE_INIT_CPP
#define RECOVERED_CORE_INIT_CPP

// Recovered from c_emnpc_core.cpp: classEMNPC_CORE::core_init at 0x24f5c0, 1000 bytes.

class classWEAPON { public: void weapon_quit(); };
class classOBJ_MODEL;
struct BODY_BURN_TBL;
struct EM_INIT_PARAM_TBL;
class classEMNPC_CORE;
typedef void (*EMNPC_FUNC)(classEMNPC_CORE *);

struct EM_PARAM_TBL {
    short mLife;           // +0x00
    short mWeight;                  // +0x02
    unsigned char _pad_4[4];
    unsigned long mAttr;            // +0x08
    short *mpLife_tbl[4];  // +0x10
    short m20;             // +0x20
    short m22;             // +0x22
    short m24;             // +0x24
    short m26;             // +0x26
};

struct EM_BURN_INFO {
    unsigned char _pad_0[4];
    BODY_BURN_TBL *pBurn;           // +0x04
};

class classEMNPC_CORE {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x14 - 3];
    unsigned int mRno;              // +0x14
    unsigned char _pad_18[0x300 - 0x18];
    float mWeight;                  // +0x300
    short mLife_base;      // +0x304
    unsigned char _pad_306[0x320 - 0x306];
    unsigned int m320;              // +0x320
    unsigned char _pad_324[0x380 - 0x324];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x448 - 0x384];
    unsigned long mCom_attr;        // +0x448
    unsigned char _pad_450[0x4d2 - 0x450];
    unsigned char m4d2;             // +0x4d2
    unsigned char _pad_4d3[0x51c - 0x4d3];
    classWEAPON *mpWeapon[13];      // +0x51c
    unsigned char _pad_550[0x5e4 - 0x550];
    short m5e4;            // +0x5e4
    unsigned char _pad_5e6[2];
    short m5e8;            // +0x5e8
    unsigned char _pad_5ea[0x5f0 - 0x5ea];
    EM_BURN_INFO *mpBurn_info;      // +0x5f0
    unsigned char _pad_5f4[0x694 - 0x5f4];
    EMNPC_FUNC mpFunc;              // +0x694
    unsigned char _pad_698[0x6e8 - 0x698];
    unsigned int mParts_disp;       // +0x6e8
    unsigned int mParts_disp_old;   // +0x6ec
    unsigned int mParts_off;        // +0x6f0
    unsigned char _pad_6f4[4];
    signed char mSkip_init;       // +0x6f8
    signed char mLife_fix;        // +0x6f9
    unsigned char _pad_6fa[0x738 - 0x6fa];
    unsigned int m738;              // +0x738
    unsigned char _pad_73c[0x764 - 0x73c];
    unsigned int mFracture;         // +0x764
    unsigned char _pad_768[0x778 - 0x768];
    short m778;            // +0x778
    unsigned char _pad_77a[0x784 - 0x77a];
    short m784;            // +0x784
    short m786;            // +0x786
    short m788;            // +0x788
    unsigned char _pad_78a[0x910 - 0x78a];
    float m910;                     // +0x910
    float m914;                     // +0x914

    void core_init(void);
    void model_com_init(void);
    void init_param_com_init(EM_INIT_PARAM_TBL *pTbl);
    void chop_parts_disp_off2(void);
    void last_com_init(void);
    void core_move(void);
    void fracture_set(int no, int flag);
    void com_attr_param_set(void);
};

extern EMNPC_FUNC DAT_004382e0[];
extern EMNPC_FUNC DAT_004386e0[];
extern EM_INIT_PARAM_TBL *DAT_0043a820[];
extern EM_PARAM_TBL *DAT_0043b970[];
extern EM_INIT_PARAM_TBL *DAT_004418f0[];
extern EM_PARAM_TBL *DAT_00441a10[];
extern EM_BURN_INFO *DAT_0046c480[];
extern unsigned int DAT_004ec270;
extern unsigned char DAT_004be304;
extern short DAT_004e7cee;

extern "C" void Set_water_splash(classOBJ_MODEL *, BODY_BURN_TBL *, unsigned char, unsigned int);

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void classEMNPC_CORE::core_init(void)
{
    EM_PARAM_TBL *pParam_tbl;
    int i;

    mBe_flag = 7;
    if (mId == 0xf8) {
        mSkip_init = 1;
    }
    if (mSkip_init == 0 && (model_com_init(), mBe_flag & 8)) {
        mBe_flag = 8;
        for (i = 0; i < 13; i++) {
            if (mpWeapon[i]) {
                mpWeapon[i]->weapon_quit();
            }
        }
    } else {
    if (mGroup == 2) {
        mpFunc = DAT_004382e0[mId];
    } else {
        mpFunc = DAT_004386e0[mId];
    }
    if (mSkip_init == 0) {
        if (mGroup == 2) {
            init_param_com_init(DAT_0043a820[mId]);
            pParam_tbl = DAT_0043b970[mId];
        } else {
            init_param_com_init(DAT_004418f0[mId]);
            pParam_tbl = DAT_00441a10[mId];
        }
        if (mBe_flag & 8) {
            return;
        }
        if (pParam_tbl) {
            if (mLife_fix == 0) {
                mLife_max = mLife = pParam_tbl->mpLife_tbl[DAT_004be304][RAND() & 0xf];
            }
            mLife_base = pParam_tbl->mLife;
            mWeight = pParam_tbl->mWeight;
            mCom_attr = pParam_tbl->mAttr;
            com_attr_param_set();
            m784 = pParam_tbl->m20;
            m786 = pParam_tbl->m22;
            m788 = pParam_tbl->m24;
            i = mLife * 100 / mLife_max;
            if (i >= 80) {
                m5e4 = m784;
            } else if (i >= 40) {
                m5e4 = m786;
            } else {
                m5e4 = m788;
            }
            m5e8 = pParam_tbl->m26;
        }
        mParts_disp = 0x1f;
        if (mParts_off) {
            mParts_disp &= ~mParts_off;
            chop_parts_disp_off2();
        }
        mParts_disp_old = mParts_disp;
        m778 = DAT_004e7cee;
        last_com_init();
        m4d2 = 1;
        m910 = 200.0f;
        m914 = 300.0f;
        mRno = 1;
    } else {
        mpFunc(this);
        mRno = 0x101;
    }
    m738 = 0;
    mpBurn_info = &DAT_0046c480[mGroup][mId];
    if (mGroup == 2 && mpBurn_info->pBurn) {
        Set_water_splash((classOBJ_MODEL *)this, mpBurn_info->pBurn, 2, 0xff);
        m320 |= 4;
    }
    if (!(mBe_flag & 8)) {
        unsigned int bits;
        core_move();
        bits = mFracture;
        if (bits) {
            for (i = 0; i < 8; i++) {
                if (bits & 1) {
                    fracture_set(i, 1);
                }
                bits = (int)bits >> 1;
            }
        }
    }
    }
}

#endif
