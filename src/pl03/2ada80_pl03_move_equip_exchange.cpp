// Recovered from pl03.cpp: pl03_move_equip_exchange at 0x2ada80, 564 bytes.

#ifndef RECOVERED_PL03_MOVE_EQUIP_EXCHANGE_CPP
#define RECOVERED_PL03_MOVE_EQUIP_EXCHANGE_CPP

class classPLAYER;
class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void v2(unsigned int a, unsigned int b);
    void frame_add_set(int, unsigned int);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x272];
    short m272;                     // +0x272
};

class classWEAPON {
public:
    unsigned char _pad_0[0x384];
    classCHARACTER *mpOwner;        // +0x384
    unsigned char _pad_388[4];
    classPLAYER *m38c;              // +0x38c
    int m390;                       // +0x390
    unsigned char _pad_394;
    unsigned char m395;             // +0x395
    signed char m396;               // +0x396
    unsigned char m397;             // +0x397
    void status_set(int);
};

struct PL_CHK_WORK {
    unsigned char _pad_0[0x1c];
    classWEAPON *m1c;               // +0x1c
};

class classPL_SUB {
public:
    unsigned char _pad_0[0x3a4];
    PL_CHK_WORK *m3a4;              // +0x3a4
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x38c - 0x220];
    classPL_SUB *m38c;              // +0x38c
    unsigned char _pad_390[0x4cd - 0x390];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon[13];      // +0x51c
    classWEAPON *mpWeapon_exchange; // +0x550
};

extern unsigned int DAT_005233a4;

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (v) + (p)->mRno0)

static inline int pl03_ck_target(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000UL) return 0;
    if (pPl->mpTarget) return 1;
    return 0;
}

unsigned int pl03_move_equip_exchange(classPLAYER *pPl)
{
    unsigned int ret;
    classWEAPON *pWep;

    DAT_005233a4 = 0;
    ret = 0;
    switch (pPl->mRno2) {
    case 0:
        pPl->mpMotion_spline->v2(0xa0303, 0x40040);
        pPl->mpMotion_spline->frame_add_set(384, 0);
        if (pPl->mpWeapon[0]) pPl->mpWeapon[0]->status_set(13);
        pWep = pPl->m38c->m3a4->m1c;
        if (pPl->mRno3 == 0) {
            pPl->mpWeapon_exchange = pWep;
            pPl->mpWeapon_exchange->mpOwner = (classCHARACTER *)pPl;
            pPl->mpWeapon_exchange->m397 = 3;
            pPl->mpWeapon_exchange->m395 = 0;
            pPl->mpWeapon_exchange->m396 = -1;
            pPl->mRno2++;
        } else {
            pWep->status_set(7);
            pWep->m38c = pPl;
            pWep->m390 = 0;
            pWep->mpOwner->m272 = 1;
            pPl->mRno2 += 2;
        }
        pPl->mMuteki_flag = 2;
        break;
    case 1:
        pPl->mpWeapon_exchange->status_set(2);
        pPl->mRno2++;
    case 2:
        if (pPl->mpMotion_spline->v1(0)) {
            if (pl03_ck_target(pPl)) {
                RNO_SET(pPl, 0x1900);
            } else {
                RNO_SET(pPl, 0);
            }
            ret = 1;
        }
        break;
    }
    if (pPl->mpTarget) {
        pPl->mCondition |= 0x2000000000040UL;
    } else {
        pPl->mCondition |= 0x2000000000001UL;
    }
    return ret;
}

#endif
