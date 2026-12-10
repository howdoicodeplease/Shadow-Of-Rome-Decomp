// Recovered from om3e.cpp: om3e_box_explode at 0x3b8dc0, 428 bytes.
// big10 clean C

// Recovered from om3e.cpp: om3e_box_explode at 0x3b8dc0.
// Box om3e breaking apart: shows its pieces, allocates the explode work
// (128 bytes per joint; none switches it off), starts every joint flying
// with the speed and spin of its box type, and switches off once the
// pieces have finished. All joint matrices are rebuilt each frame.

#ifndef RECOVERED_OM3E_BOX_EXPLODE_CPP
#define RECOVERED_OM3E_BOX_EXPLODE_CPP

class classWORK_CORE;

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
    void set_parts_disp(classWORK_CORE *pWork);
    void parts_disp_change(int no, int ctrl);
};

class OM3E_FREE {
public:
    float *pWork;
};

struct OM3E_EXPLODE {
    unsigned int mAttr;             // +0x0
    unsigned int _pad_4;
    float mSpd;                     // +0x8
    float mGrav;                    // +0xc
};

class classOM {
public:
    char pad0[0x14];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mFree0;
    char pad19[0x50 - 0x19];
    classMODEL mModel;
    char padmod[0x780 - 0x50 - sizeof(classMODEL)];
    unsigned int mFree[8];
};

class classHEAP {
public:
    unsigned int malloc(unsigned int, int);
};

extern classHEAP DAT_004bd6c0;
extern OM3E_EXPLODE DAT_00484940[];

void Om_explode_init(classMODEL *, float *, unsigned int, unsigned int, short, short, float, float, unsigned int);
int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);
void Om_jnt_make_matrix(_JNT_WK *);

void om3e_box_explode(classOM *pOm)
{
    classMODEL *pMod;
    _JNT_WK *pJnt;
    OM3E_FREE *pOf;
    int i;
    int ret;

    pMod = &pOm->mModel;
    pJnt = pMod->pJnt;
    pOf = (OM3E_FREE *)pOm->mFree;
    *((unsigned char *)pOm + 0x4cd) = 1;
    pMod->set_parts_disp((classWORK_CORE *)pOm);
    switch (pOm->mRno3) {
    case 0:
        pMod->parts_disp_change(1, 21);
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
            Om_explode_init(pMod, pOf->pWork, 0, pMod->mJnt_num, 0, 0xfff,
                            DAT_00484940[pOm->mFree0].mSpd, DAT_00484940[pOm->mFree0].mGrav,
                            DAT_00484940[pOm->mFree0].mAttr);
    case 1:
        break;
    }
    ret = 0;
    if (pMod->mJnt_num > 1)
        ret = Om_explode_move(pMod, pOf->pWork, 0, pMod->mJnt_num);
    if (ret == 0) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
    }
    for (i = 0; i < pMod->mJnt_num; i++)
        Om_jnt_make_matrix(&pJnt[i]);
}

#endif
