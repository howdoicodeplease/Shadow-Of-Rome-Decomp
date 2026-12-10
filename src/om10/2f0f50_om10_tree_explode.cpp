// Recovered from om10.cpp: om10_tree_explode at 0x2f0f50, 268 bytes.
// big10 clean C

// om10_tree_explode at 0x2f0f50, 268 bytes (om18_box_explode family).
// Tree object 10 falling apart: on the first frame it drops its collision
// box, then runs the joint explosion set up earlier and rebuilds the
// matrices of joints 6..n, ending when the explosion settles.

#ifndef RECOVERED_OM10_TREE_EXPLODE_CPP
#define RECOVERED_OM10_TREE_EXPLODE_CPP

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
    void parts_disp_change(int, int);
};

struct ADJ_SCR_PRIM_HANDLE {
    char pad[0xc];
};

class classADJ_SCR_MAN {
public:
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *);
};

struct OM10_FREE {
    float *pWork;
    unsigned char _pad_4[4];
    unsigned int mEntry;           // +0x8
};

class classOM {
public:
    char pad0[0x14];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mFree0;          // +0x18
    unsigned char mFree1;          // +0x19
    unsigned char mFree2;          // +0x1a
    unsigned char mFree3;          // +0x1b
    char pad1c[0x50 - 0x1c];
    classMODEL mModel;
    char padmod[0x90 - 0x50 - sizeof(classMODEL)];
    float mPos[4];                 // +0x90
    char pada0[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    char padb4[0x28c - 0xb4];
    unsigned int mAttr;            // +0x28c
    char pad290[0x4cd - 0x290];
    signed char mMuteki_flag;
    char pad4ce[0x76c - 0x4ce];
    ADJ_SCR_PRIM_HANDLE *mpFree;
    char pad770[0x780 - 0x770];
    unsigned int mFree[8];
};

class classHEAP {
public:
    unsigned int malloc(unsigned int, int);
};

extern classHEAP DAT_004bd6c0;
extern classADJ_SCR_MAN DAT_004c8a60;

void Om_explode_init(classMODEL *, float *, unsigned int, unsigned int, short, short, float, float, unsigned int);
int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);
void Om_jnt_make_matrix(_JNT_WK *);

class classOM_PART {
public:
    char pad0[0x18];
    unsigned char mRno0;           // +0x18
    char pad19[0x390 - 0x19];
    float mPos8[3];                // +0x390
    char pad39c[0x3a2 - 0x39c];
    short mDir8;                   // +0x3a2
    char pad3a4[0x3c0 - 0x3a4];
    float mPos4[3];                // +0x3c0
    char pad3cc[0x3d2 - 0x3cc];
    short mDir4;                   // +0x3d2
    char pad3d4[0x696 - 0x3d4];
    unsigned char mKind;           // +0x696
    unsigned char mFlag;           // +0x697
};

class classWORK_MAN {
public:
    classOM_PART *malloc(unsigned int type, unsigned int id, unsigned int a3, unsigned int a4);
};

extern classWORK_MAN DAT_004e69e0;
extern unsigned char DAT_00436370[];

void om10_tree_explode(classOM *pOm)
{
    classMODEL *pMod;
    _JNT_WK *pJnt;
    OM10_FREE *pOf;
    int i;
    int ret;

    pMod = &pOm->mModel;
    pOf = (OM10_FREE *)pOm->mFree;
    pJnt = pMod->pJnt;
    pOm->mMuteki_flag = 1;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3++;
        if (pOm->mFree3) {
            DAT_004c8a60.remove_add_model(pOm->mpFree);
            pOm->mFree3 = 0;
        }
    case 1:
        break;
    }
    ret = Om_explode_move(pMod, pOf->pWork, 1, pMod->mJnt_num - 1);
    if (ret == 0) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 2;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
    } else {
        pOm->mAttr |= 1;
    }
    for (i = 6; i < pMod->mJnt_num; i++)
        Om_jnt_make_matrix(&pJnt[i]);
}

#endif
