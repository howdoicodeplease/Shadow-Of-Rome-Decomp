// Recovered from om80.cpp: om80_door_explode at 0x299c40, 420 bytes.
// exact; om29_explode sibling

#ifndef RECOVERED_OM80_DOOR_EXPLODE_CPP
#define RECOVERED_OM80_DOOR_EXPLODE_CPP

// Recovered from om29.cpp: om80_door_explode at 0x3f1090, 372 bytes.
// group1 clean C

#ifndef RECOVERED_OM80_EXPLODE_CPP
#define RECOVERED_OM80_EXPLODE_CPP

// Recovered from om29.cpp: om80_door_explode at 0x3f1090, 372 bytes.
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

struct OM80_FREE {
    float *mpParam;                     // +0x0
    unsigned char _pad_4[0x14 - 4];
    unsigned int mFlag;                 // +0x14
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
    unsigned int m28c;                  // +0x28c
    unsigned char _pad_290[0x4cd - 0x290];
    signed char mMuteki;                // +0x4cd
    unsigned char _pad_4ce[0x780 - 0x4ce];
    OM80_FREE mFree;                    // +0x780
};

extern classHEAP DAT_004bd6c0;
void Om_explode_init(classMODEL *, float *, unsigned int, unsigned int, short, short, float, float, unsigned int);
int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);
void Om_jnt_make_matrix(_JNT_WK *);

void om80_door_explode(classOM *pOm)
{
    classMODEL *pMod;
    _JNT_WK *pJnt;
    OM80_FREE *pOf;
    int i;
    int ret;

    pMod = &pOm->mModel;
    pJnt = pMod->mpJnt;
    pOm->mMuteki = 1;
    pOf = &pOm->mFree;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3++;
        if (pOf->mFlag & 1) {
            pOf->mpParam = (float *)DAT_004bd6c0.malloc(pMod->mJnt_num << 7, 16);
            if (pOf->mpParam == 0) {
                pOm->mRno0 = 2;
                pOm->mRno1 = 0;
                pOm->mRno2 = 0;
                pOm->mRno3 = 0;
                return;
            }
            Om_explode_init(pMod, pOf->mpParam, 1, pMod->mJnt_num - 1, 0, 0xfff, 9.0f, -1.5f, 0x4800f7);
        } else {
            pOm->mRno0 = 2;
            pOm->mRno1 = 0;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
            return;
        }
        pMod->parts_disp_change(1, 21);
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
        pOm->m28c |= 1;
    }
    for (i = 1; i < pMod->mJnt_num; i++)
        Om_jnt_make_matrix(&pJnt[i]);
}

#endif

#endif
