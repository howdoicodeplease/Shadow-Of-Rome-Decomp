// Recovered from om02.cpp: om02_pl_control at 0x1b0920, 488 bytes.
// small clean C

#ifndef RECOVERED_OM02_PL_CONTROL_CPP
#define RECOVERED_OM02_PL_CONTROL_CPP

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

struct ACT_ATR_PARAM;

class classACT_ATR {
public:
    ACT_ATR_PARAM *act_atr_check(unsigned char, unsigned char, unsigned char, unsigned char);
};

struct WEP_PARAM {
    unsigned int mAttr;             // +0x0
    unsigned char _pad_4[0x38];
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x20 - 0x17];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x518 - 0x220];
    int m518;                       // +0x518
    unsigned char _pad_51c[0x6c2 - 0x51c];
    unsigned char mWep_id;          // +0x6c2
    unsigned char _pad_6c3[0x72c - 0x6c3];
    int m72c;                       // +0x72c
    short m730;                     // +0x730
};

extern classACT_ATR DAT_004e8080;
extern WEP_PARAM DAT_004bd310[];
extern unsigned int DAT_005233a4;
extern short DAT_004c8b62;

extern unsigned int Pl_throw_ck(classPLAYER *);
extern void aux_control_end(classPLAYER *, int);

int om02_pl_control(classPLAYER *pPl)
{
    unsigned int cam_flag;

    pPl->m72c = pPl->m518;
    switch (pPl->mRno2) {
    case 0:
        pPl->mpMotion->set(2560, 64);
        pPl->m730 = 0;
        pPl->mRno2++;
    case 1:
        if (Pl_throw_ck(pPl)) {
            pPl->mCondition |= 0x08000000;
        } else {
            pPl->mCondition &= ~0x08000000;
        }
        if ((pPl->mCondition & 0x08000000) && !DAT_004e8080.act_atr_check(0, 2, 13, 255)) {
            cam_flag = DAT_005233a4 | 4;
            pPl->mAng_y = (DAT_004c8b62 + 2048) & 0xfff;
            pPl->mCondition |= 0x0800000004000000;
            cam_flag &= ~0xc00;
            if (DAT_004bd310[pPl->mWep_id].mAttr & 0x10000000) {
                cam_flag |= 0x400;
            } else if (DAT_004bd310[pPl->mWep_id].mAttr & 0x20000000) {
                cam_flag |= 0x800;
            }
        } else {
            pPl->mCondition &= ~0x0800000004000000;
            cam_flag = DAT_005233a4 & ~4;
            cam_flag |= 0xc00;
            aux_control_end(pPl, 0);
        }
        DAT_005233a4 = cam_flag;
        break;
    }
    pPl->mCondition |= 0x08000000;
    return 0;
}

#endif
