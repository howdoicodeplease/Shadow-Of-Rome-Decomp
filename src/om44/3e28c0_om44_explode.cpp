// Recovered from om44.cpp: om44_explode at 0x3e28c0, 356 bytes.
// om44_explode: switch case 0 falls into empty case 1

#ifndef RECOVERED_OM44_EXPLODE_CPP
#define RECOVERED_OM44_EXPLODE_CPP

class _JNT_WK {
public:
    char pad[0xe0];
};

class classMODEL {
public:
    char pad0[0x6a];
    unsigned short mJnt_num;
    char pad6c[0x80 - 0x6c];
    _JNT_WK *pJnt;
};

class OM44_FREE {
public:
    char pad0[0x10];
    float *pWork;
};

class classOM {
public:
    char pad0[0x14];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    char pad18[0x50 - 0x18];
    classMODEL mModel;
    char padmod[0x780 - 0x50 - sizeof(classMODEL)];
    unsigned int mFree[8];
};

class classHEAP {
public:
    unsigned int malloc(unsigned int, int);
};

extern classHEAP DAT_004bd6c0;

void Om_explode_init(classMODEL *, float *, unsigned int, unsigned int, short, short, float, float, unsigned int);
int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);
void Om_jnt_make_matrix(_JNT_WK *);

void om44_explode(classOM *pOm)
{
    classMODEL *pMod;
    _JNT_WK *pJnt;
    OM44_FREE *pOf;
    int i;
    int ret;

    pMod = &pOm->mModel;
    pOf = (OM44_FREE *)pOm->mFree;
    pJnt = pMod->pJnt;
    *((unsigned char *)pOm + 0x4cd) = 1;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3++;
        pOf->pWork = (float *)DAT_004bd6c0.malloc(pMod->mJnt_num << 7, 16);
        if (pOf->pWork == 0) {
            pOm->mRno0 = 2;
            pOm->mRno1 = 0;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
            return;
        }
        if (pMod->mJnt_num > 1)
            Om_explode_init(pMod, pOf->pWork, 1, pMod->mJnt_num - 1, 0, 0xfff, 9.0f, -1.5f, 0x14700fb);
    case 1:
        break;
    }
    ret = 0;
    if (pMod->mJnt_num > 1)
        ret = Om_explode_move(pMod, pOf->pWork, 1, pMod->mJnt_num - 1);
    if (ret == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
    }
    for (i = 1; i < pMod->mJnt_num; i++)
        Om_jnt_make_matrix(&pJnt[i]);
}

#endif
