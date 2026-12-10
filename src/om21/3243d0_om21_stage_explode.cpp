// Recovered from om21.cpp: om21_stage_explode at 0x3243d0, 356 bytes.

#ifndef RECOVERED_OM21_STAGE_EXPLODE_CPP
#define RECOVERED_OM21_STAGE_EXPLODE_CPP

// Sibling clone of om30_stage_explode (0x39cd00) onto om21_stage_explode (0x3243d0) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from om30.cpp: om21_stage_explode at 0x39cd00, 268 bytes.
// om21_stage_explode

#ifndef RECOVERED_OM30_STAGE_EXPLODE_CPP
#define RECOVERED_OM30_STAGE_EXPLODE_CPP

// om21_stage_explode at 0x39cd00 (268 bytes, om30.cpp).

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
    unsigned char _pad_4[4];
    int mAdj;                  // +0x8
};

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[12];
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;       // +0x14
    unsigned char mRno1;       // +0x15
    unsigned char mRno2;       // +0x16
    unsigned char mRno3;       // +0x17
    unsigned char mAdj_on;     // +0x18
    unsigned char _pad_19[0x50 - 0x19];
    classMODEL mModel;         // +0x50
    unsigned char _pad_d4[0x76c - 0x50 - sizeof(classMODEL)];
    ADJ_SCR_PRIM_HANDLE * mpAdj; // +0x76c
};

#define OM_POS(p) ((float *)((char *)(p) + 0x90))
#define OM_ATTR(p) (*(unsigned int *)((char *)(p) + 0x28c))
#define OM_MUTEKI(p) (*(signed char *)((char *)(p) + 0x4cd))
#define OM_FLAG18(p) (*(unsigned char *)((char *)(p) + 0x18))
#define OM_ADJ(p) (*(ADJ_SCR_PRIM_HANDLE **)((char *)(p) + 0x76c))
#define OM_FREE(p) ((OM30_FREE *)((char *)(p) + 0x780))

extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);
extern "C" int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);
extern "C" void Om_jnt_make_matrix(_JNT_WK *);
extern "C" void remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void *, ADJ_SCR_PRIM_HANDLE *);
extern unsigned char DAT_004c8a60[];
extern unsigned char DAT_004c8ad0[];

void om21_stage_explode(classOM * pOm)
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
        if (pOf->mAdj) {
            if (pOm->mAdj_on) {
                remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(DAT_004c8a60, pOm->mpAdj);
            }
            remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(DAT_004c8a60, pOm->mpAdj + 1);
            remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(DAT_004c8ad0, pOm->mpAdj + 2);
            pOf->mAdj = 0;
        }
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

#endif
