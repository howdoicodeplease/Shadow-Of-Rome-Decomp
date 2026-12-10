// Recovered from c_em_controller.cpp: prepare at 0x237470, 604 bytes.

#ifndef RECOVERED_PREPARE_CPP
#define RECOVERED_PREPARE_CPP

// Draft for classEM_CONTROLLER::prepare at 0x237470, 604 bytes.

class classWORK_CORE {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;      // +0x30
};

struct OTHER_TASK {
    unsigned char _pad_0[0x38];
    unsigned char m38;              // +0x38
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x62c];
    unsigned int m62c;              // +0x62c
    unsigned char _pad_630[0x10];
    classWORK_CORE *mpEm;           // +0x640
    unsigned char _pad_644[0x15];
    unsigned char m659;             // +0x659
    unsigned char _pad_65a[0x2a];
    unsigned char m684;             // +0x684
    unsigned char m685;             // +0x685
    unsigned char _pad_686[0x13];
    signed char m699;               // +0x699
    unsigned char _pad_69a[0x6a];
    unsigned short m704;            // +0x704
    unsigned short m706;            // +0x706
    unsigned char _pad_708[2];
    unsigned short m70a;            // +0x70a
    unsigned char _pad_70c[0x104];
    unsigned char m810;             // +0x810
    unsigned char m811;             // +0x811
    unsigned char _pad_812[0x342];
    OTHER_TASK *mpB54;              // +0xb54
    unsigned char _pad_b58[0x50];
    unsigned char mBa8;             // +0xba8
    unsigned char mBa9;             // +0xba9
    signed char mBaa;               // +0xbaa

    void prepare(void);
    void target_lost_check(void);
};

extern signed char DAT_0055f855;
extern unsigned char DAT_0055f830[];
extern signed char DAT_004e7e97;
extern signed char DAT_004e7e9f;
extern signed char DAT_004e7ea0;
extern signed char DAT_004e7ea1;
extern classWORK_CORE *DAT_004e6e60;

extern "C" int Emc_env_call_target_search(classEM_CONTROLLER *);
extern "C" int Emc_env_damage_target_search(classEM_CONTROLLER *);
extern "C" int Emc_env_pl_target_near_rank_get(classEM_CONTROLLER *);
extern "C" unsigned int Emc_env_target_char_group_get(classWORK_CORE *);
extern "C" int Emc_env_touch_target_search(classEM_CONTROLLER *);
extern "C" int rescue_battle_cage_flag_get(void *);


static inline unsigned char mode_5(int mode)
{
    return mode == 5;
}

static inline unsigned char mode_6(int mode)
{
    return mode == 6;
}

static inline unsigned char mode_1(int mode)
{
    return mode == 1;
}

static inline unsigned char mode_4(int mode)
{
    return mode == 4;
}

static inline unsigned char rank_ok(void)
{
    return !(DAT_004e7e97 < DAT_004e7ea0);
}

static inline int mode_5b(int mode)
{
    return mode == 5;
}

void classEM_CONTROLLER::prepare(void)
{
    int level;

    m704 = 0;
    m706 = 0;
    m70a = 0;
    m659 = 0;
    m810 = 0;
    m811 = 0;
    level = 2;
    switch (DAT_0055f855) {
    case 1:
    case 4:
        if ((mode_1(DAT_0055f855) || mode_4(DAT_0055f855)) && (Emc_env_target_char_group_get(mpEm) & 1)) {
            if (rank_ok()) {
                mBa8 = 2;
                if (DAT_004e7ea1) {
                    mBa8 = 1;
                }
            } else {
                mBa8 = 0;
            }
        }
        level = 2;
        break;
    case 5:
    case 6:
        if (mode_5(DAT_0055f855) || mode_6(DAT_0055f855)) {
            if (mode_5b(DAT_0055f855) && !rescue_battle_cage_flag_get(DAT_0055f830)) {
                mBa8 = 0;
            } else if (Emc_env_target_char_group_get(mpEm) & 1) {
                if ((rank_ok() && !(DAT_004e7e9f > Emc_env_pl_target_near_rank_get(this)))
                    || (DAT_004e6e60->mCondition2 & 8)) {
                    mBa8 = 1;
                } else {
                    mBa8 = 0;
                }
            }
        }
        level = 1;
        break;
    }
    if (mBaa > 0) {
        mBa9 = level;
    } else {
        mBa9 = 0;
    }
    if (!m699) {
        target_lost_check();
        if (!Emc_env_damage_target_search(this)) {
            Emc_env_touch_target_search(this);
        }
        Emc_env_call_target_search(this);
    }
    m684 = m62c;
    if (mpB54) {
        m685 = mpB54->m38;
    }
}

#endif
