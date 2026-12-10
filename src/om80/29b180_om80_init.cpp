// Recovered from om80.cpp: om80_init at 0x29b180, 244 bytes.
// om80_init matched (group2)

#ifndef RECOVERED_OM80_INIT_CPP
#define RECOVERED_OM80_INIT_CPP

// om80_init at 0x29b180 (om80.cpp).

class classMODEL {
public:
    unsigned int mAttribute;        // +0x0
};

struct OM80_TBL {
    unsigned int mAttr;             // +0x0
    unsigned char _pad_4[8];
    int mLife;                      // +0xc
};

struct OM80_FREE {
    unsigned char _pad_0[0x14];
    unsigned int mAttr;             // +0x14
};

class classOM {
public:
    unsigned char _pad_0[5];
    unsigned char m5;               // +0x5
    unsigned char _pad_6[14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[2];
    unsigned char mType;            // +0x1a
    unsigned char _pad_1b[0x50 - 0x1b];
    classMODEL mModel;              // +0x50
    unsigned char _pad_54[0x270 - 0x54];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x304 - 0x272];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x380 - 0x306];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x780 - 0x384];
    unsigned char mOm_free[32];     // +0x780
};

extern OM80_TBL DAT_0045a140[];
extern unsigned int DAT_004e483c;

extern "C" void om80_init_child(classOM *);
extern "C" void om80_init_normal(classOM *);

void om80_init(classOM * pOm)
{
    OM80_FREE * pOf;
    classMODEL * pMod;

    pOf = (OM80_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pOm->mWeight = 10;
    pOm->mLife_max = pOm->mLife = DAT_0045a140[pOm->mType & 0x7f].mLife;
    if (!(DAT_004e483c & 0x80) || (DAT_004e483c & 0x400)) {
        pMod->mAttribute |= 4;
    }
    if (pOm->m5 >= 128) {
        pOm->mType = (pOm->mType & 0x80) | 0xb;
    }
    pOf->mAttr = DAT_0045a140[pOm->mType & 0x7f].mAttr;
    if (pOf->mAttr & 0x800) {
        om80_init_child(pOm);
    } else {
        om80_init_normal(pOm);
    }
}

#endif
