// Recovered from pl_common.cpp: Pl_equip_exchange_param_set at 0x159740, 772 bytes.
// big10 clean C

#ifndef RECOVERED_PL_EQUIP_EXCHANGE_PARAM_SET_CPP
#define RECOVERED_PL_EQUIP_EXCHANGE_PARAM_SET_CPP

// Pl_equip_exchange_param_set  0x159740  (772 bytes)
// from pl_common.cpp.  Picks the routine that swaps the held weapons for
// the weapon picked up (by weapon kind), then hands the new weapon to the
// player.

class classPLAYER;

class classWEAPON {
public:
    unsigned char _pad_0[4];
    unsigned char m4;                   // +0x4
    unsigned char _pad_5[0x384 - 5];
    classPLAYER *mpOwner;               // +0x384
    unsigned char _pad_388[0x395 - 0x388];
    unsigned char mHand;                // +0x395
    signed char m396;                   // +0x396
    unsigned char _pad_397[0x4e8 - 0x397];
    unsigned long mAttr;                // +0x4e8
    void status_set(int);
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;                // +0x14
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_18[0x4ca - 0x18];
    signed char m4ca;                   // +0x4ca
    unsigned char _pad_4cb[0x51c - 0x4cb];
    classWEAPON *mpWep_rh;              // +0x51c
    classWEAPON *mpWep_lh;              // +0x520
    classWEAPON *mpWep_rb;              // +0x524
    classWEAPON *mpWep_lb;              // +0x528
    unsigned char _pad_52c[0x544 - 0x52c];
    classWEAPON *mpWep_hd;              // +0x544
    unsigned char _pad_548[0x550 - 0x548];
    classWEAPON *mpWep_get;             // +0x550
    unsigned char _pad_554[0x690 - 0x554];
    unsigned int mNext_rno;             // +0x690
};

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (p)->mRno0 + (v))

unsigned int Pl_equip_exchange_param_set(classPLAYER *pPl, classWEAPON *pWep)
{
    classWEAPON *pWep_rh = pPl->mpWep_rh;
    classWEAPON *pWep_rb = pPl->mpWep_rb;
    classWEAPON *pWep_lh = pPl->mpWep_lh;
    classWEAPON *pWep_lb = pPl->mpWep_lb;
    classWEAPON *pWep_hd = pPl->mpWep_hd;
    int flag = 0;

    switch (pWep->mAttr & 0x3ff) {
    case 1:
        if (pWep_rh && !(pWep_rh->mAttr & 0x100000000))
            break;
        if (pWep->mAttr & 0x40000000) {
            if (pWep_rh) {
                RNO_SET(pPl, 0x2700);
                pPl->mNext_rno = pPl->mRno0 + 0x2900;
            } else {
                RNO_SET(pPl, 0x2900);
            }
            flag = 128;
        } else if (!pWep_rb) {
            flag = 128;
            RNO_SET(pPl, 0x2900);
        }
        break;
    case 2:
        if (pWep_lh && !(pWep_lh->mAttr & 0x100000000))
            break;
        if (pWep->mAttr & 0x40000000) {
            flag = 129;
            RNO_SET(pPl, 0x1002900);
        } else if (!pWep_rh || !(pWep_rh->mAttr & 2)) {
            flag = 129;
            RNO_SET(pPl, 0x1002900);
        } else if (!pWep_rb) {
            if (!pWep_lb || !(pWep->mAttr & 0x20000000)) {
                flag = 129;
                RNO_SET(pPl, 0x2900);
            }
        }
        break;
    case 3:
        if (pWep_rh && !(pWep_rh->mAttr & 0x100000000))
            break;
        if (!pWep_rb) {
            flag = 128;
            RNO_SET(pPl, 0x2900);
        }
        break;
    case 16:
        if (pPl->m4ca)
            break;
        if (!pWep->m4) {
            flag = 135;
            RNO_SET(pPl, 0x7002900);
        } else {
            flag = 134;
            RNO_SET(pPl, 0x6002900);
        }
        break;
    case 64:
        if (pPl->m4ca)
            break;
        if (pWep_hd && !(pWep_hd->mAttr & 0x100000000))
            break;
        flag = 138;
        RNO_SET(pPl, 0xa002900);
        break;
    default:
        return 0;
    }
    if (flag && (pWep->mAttr & 0x3ff)) {
        pPl->mpWep_get = pWep;
        pPl->mpWep_get->mpOwner = pPl;
        pPl->mpWep_get->mHand = flag & 0x7f;
        pPl->mpWep_get->m396 = -1;
        pPl->mpWep_get->status_set(3);
        return 1;
    }
    return 0;
}

#endif
