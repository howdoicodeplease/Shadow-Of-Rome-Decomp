// Recovered from om30.cpp: om30_stage_explode at 0x39cd00, 268 bytes.
// om30_stage_explode

#ifndef RECOVERED_OM30_STAGE_EXPLODE_CPP
#define RECOVERED_OM30_STAGE_EXPLODE_CPP

// om30_stage_explode at 0x39cd00 (268 bytes, om30.cpp).

struct _JNT_WK {
    unsigned char _pad_0[224];
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;   // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK * mpJnt;           // +0x80
};

struct OM30_FREE {
    float * mpParam;           // +0x0
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;       // +0x14
    unsigned char mRno1;       // +0x15
    unsigned char mRno2;       // +0x16
    unsigned char mRno3;       // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL mModel;         // +0x50
};

#define OM_POS(p) ((float *)((char *)(p) + 0x90))
#define OM_ATTR(p) (*(unsigned int *)((char *)(p) + 0x28c))
#define OM_MUTEKI(p) (*(signed char *)((char *)(p) + 0x4cd))
#define OM_FREE(p) ((OM30_FREE *)((char *)(p) + 0x780))

extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);
extern "C" int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);
extern "C" void Om_jnt_make_matrix(_JNT_WK *);

void om30_stage_explode(classOM * pOm)
{
    classMODEL * pMod;
    _JNT_WK * pJnt;
    OM30_FREE * pOf;
    int i;
    int ret;

    pMod = &pOm->mModel;
    pJnt = pMod->mpJnt;
    pOf = OM_FREE(pOm);
    OM_MUTEKI(pOm) = 1;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3++;
        se_call(0x210b00, pOm, OM_POS(pOm), 0, 0, 0);
    case 1:
        break;
    }
    ret = Om_explode_move(pMod, pOf->mpParam, 1, pMod->mJnt_num - 1);
    if (!ret) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 2;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
    } else {
        OM_ATTR(pOm) |= 1;
    }
    for (i = 1; i < pMod->mJnt_num; i++)
        Om_jnt_make_matrix(&pJnt[i]);
}

#endif
