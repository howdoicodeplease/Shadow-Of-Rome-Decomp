// Recovered from om85.cpp: om85_box_explode at 0x313b80, 436 bytes.

#ifndef RECOVERED_OM85_BOX_EXPLODE_CPP
#define RECOVERED_OM85_BOX_EXPLODE_CPP

// Sibling clone of om29_explode (0x3f1090) onto om85_box_explode (0x313b80) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from om29.cpp: om85_box_explode at 0x3f1090, 372 bytes.
// group1 clean C

#ifndef RECOVERED_OM29_EXPLODE_CPP
#define RECOVERED_OM29_EXPLODE_CPP

// Recovered from om29.cpp: om85_box_explode at 0x3f1090, 372 bytes.
// Breaks the object apart: on the first frame it allocates the piece
// parameters (128 bytes a joint; ends the object if that fails), scatters
// joints 1.. and hides part 21; then moves the pieces until they settle,
// rebuilding the matrices of joints 1 and up each frame.

struct _JNT_WK {
    unsigned char _pad_0[224];
};

class classHEAP {
public:
    void *malloc(unsigned int size, int align);
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;            // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK *mpJnt;                     // +0x80
    void parts_disp_change(int disp, int parts);
};

struct OM29_FREE {
    float *mpParam;                     // +0x0
    unsigned char _pad_4[4];
    int mAdj;                           // +0x8
};

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[12];
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;                // +0x14
    unsigned char mRno1;                // +0x15
    unsigned char mRno2;                // +0x16
    unsigned char mRno3;                // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL mModel;                  // +0x50
    unsigned char _pad_d4[0x28c - 0xd4];
    unsigned int mAttr;                 // +0x28c
    unsigned char _pad_290[0x4cd - 0x290];
    signed char mMuteki;                // +0x4cd
    unsigned char _pad_4ce[0x76c - 0x4ce];
    ADJ_SCR_PRIM_HANDLE *mpAdj;         // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    OM29_FREE mFree;                    // +0x780
};

extern classHEAP DAT_004bd6c0;
extern unsigned char DAT_004c8a60[];
extern unsigned char DAT_004c8ad0[];
extern "C" void remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void *, ADJ_SCR_PRIM_HANDLE *);
extern "C" void Om_explode_init(classMODEL *, float *, unsigned int, unsigned int, short, short, float, float, unsigned int);
extern "C" int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);
extern "C" void Om_jnt_make_matrix(_JNT_WK *);

void om85_box_explode(classOM *pOm)
{
    classMODEL *pMod;
    _JNT_WK *pJnt;
    OM29_FREE *pOf;
    int i;
    int ret;

    pMod = &pOm->mModel;
    pJnt = pMod->mpJnt;
    pOm->mMuteki = 1;
    pOf = &pOm->mFree;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3++;
        if (pOf->mAdj && pOm->mpAdj) {
            remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(DAT_004c8a60, pOm->mpAdj);
            remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(DAT_004c8ad0, pOm->mpAdj + 1);
            pOf->mAdj = 0;
        }
        pOf->mpParam = (float *)DAT_004bd6c0.malloc(pMod->mJnt_num << 7, 16);
        if (pOf->mpParam == 0) {
            pOm->mRno0 = 2;
            pOm->mRno1 = 0;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
            return;
        }
        if (pMod->mJnt_num > 1) {
            Om_explode_init(pMod, pOf->mpParam, 1, pMod->mJnt_num - 1, 0, 0xfff, 9.0f, -1.5f, 0x94400fb);
        }
    case 1:
        break;
    }
    ret = 0;
    if (pMod->mJnt_num > 1) {
        ret = Om_explode_move(pMod, pOf->mpParam, 1, pMod->mJnt_num - 1);
    }
    if (!ret) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
    } else {
        pOm->mAttr |= 1;
    }
    for (i = 1; i < pMod->mJnt_num; i++)
        Om_jnt_make_matrix(&pJnt[i]);
}

#endif

#endif
