// Recovered from om5f.cpp: om5f_init at 0x3e6ac0, 1056 bytes.
// fable2 clean C

// Recovered from om5f.cpp: om5f_init at 0x3e6ac0, 1056 bytes.
// om5f_init: sets up object 5f (a door that can be broken). It allocates
// the model buffer, sets one hit sphere and the collision, then looks at
// two event flags: when the door was already broken or already opened it
// puts the door leaves at the saved angles, takes the closed collision out
// and goes straight to that state.

#ifndef RECOVERED_OM5F_INIT_CPP
#define RECOVERED_OM5F_INIT_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classHIT;
class classHEAP;
class classOM;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

struct HIT_WORK {
    unsigned char mFlag;            // +0x00
    unsigned char _pad_1[0x70 - 1];
    unsigned long mAttr;            // +0x70
};

struct _JNT_WK {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mPos;             // +0x30
    unsigned char _pad_40[0xc0 - 0x40];
    short mRot_y;                   // +0xc0
    unsigned char _pad_c2[0xe0 - 0xc2];
};

struct classMODEL {
    unsigned char _pad_0[0x6a];
    unsigned short mBuf_size;       // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK * mpJnt;                // +0x80
    unsigned char _pad_84[0xc];
    float (*mpMat)[4][4];           // +0x90
};

struct OM5F_FREE {
    unsigned int * mpBuf;           // +0x00
    unsigned char _pad_4[4];
    int mAng;                       // +0x08
    int mTimer;                     // +0x0c
    int mAdd_flag;                  // +0x10
    unsigned char mNum0;            // +0x14
    unsigned char mNum1;            // +0x15
};

struct OM5F_TBL {
    unsigned short mAng0;           // +0x00
    unsigned short mAng1;           // +0x02
    unsigned char _pad_4[0x1c];
};

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char mDisp;            // +0x04
    unsigned char _pad_5[0xf];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x50 - 0x19];
    classMODEL mModel;              // +0x50
    unsigned char _pad_e4[0x270 - 0xe4];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x304 - 0x272];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x7a];
    short m380;                     // +0x380
    short m382;                     // +0x382
    unsigned char _pad_384[0xac];
    unsigned char mHit[0x4cd - 0x430]; // +0x430
    unsigned char m4cd;             // +0x4cd
    unsigned char _pad_4ce[0x76c - 0x4ce];
    ADJ_SCR_PRIM_HANDLE * mpFree;   // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    unsigned char mFree[0x80];      // +0x780
};

extern int DAT_004bd6c0;
extern int DAT_004c8ad0;
extern int DAT_004c8a60;
extern unsigned int DAT_00552230[];
extern OM5F_TBL DAT_00488820[];

extern "C" void set_parts_disp(classMODEL *, classOM *);
extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
extern "C" HIT_WORK * init(classHIT *, classOM *, int);
extern "C" HIT_WORK * hit_work_set(classHIT *, int, int, classOM *, float (*)[4][4], float *, float *, float, float, int, float);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void remove_add_model(classADJ_SCR_MAN *, ADJ_SCR_PRIM_HANDLE *);
extern "C" void om5f_set_scr(classOM *, unsigned char);
extern "C" void Om_jnt_make_matrix(_JNT_WK *);

inline int flag_check(int no)
{
    unsigned int t = DAT_00552230[(unsigned int)no >> 5];

    return t & (1 << (no & 0x1f));
}

inline void om5f_remove_scr(classOM * pOm)
{
    OM5F_FREE * pOf = (OM5F_FREE *)pOm->mFree;
    int i;

    if (pOf->mAdd_flag && pOm->mpFree) {
        for (i = 0; i < pOf->mNum0; i++) {
            remove_add_model((classADJ_SCR_MAN *)&DAT_004c8ad0, &pOm->mpFree[i]);
        }
        for (i = 0; i < pOf->mNum1; i++) {
            remove_add_model((classADJ_SCR_MAN *)&DAT_004c8a60, &pOm->mpFree[i] + pOf->mNum0);
        }
        pOf->mAdd_flag = 0;
    }
}

void om5f_init(classOM * pOm)
{
    OM5F_FREE * pOf;
    classMODEL * pMod;

    pOf = (OM5F_FREE *)pOm->mFree;
    pMod = &pOm->mModel;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    set_parts_disp(pMod, pOm);
    pOf->mpBuf = malloc((classHEAP *)&DAT_004bd6c0, pMod->mBuf_size << 7, 16);
    if (!pOf->mpBuf) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    init((classHIT *)pOm->mHit, pOm, 1);
    hit_work_set((classHIT *)pOm->mHit, 0, 5, pOm, pMod->mpMat, pMod->mpJnt[3].mPos, pMod->mpJnt[3].mPos, 50.0f, 50.0f, 1, 1.0f);
    get_hit_work_adr((classHIT *)pOm->mHit, 0)->mAttr = 0x0a10000000000000UL;
    om5f_set_scr(pOm, 0);
    pOm->mWeight = 1000;
    pOm->m380 = 600;
    pOm->m382 = 600;
    pOf->mAng = pMod->mpJnt[1].mRot_y;
    pOf->mTimer = 0;
    if (flag_check(pOm->mFree0 + 122)) {
        pOm->m4cd = 1;
        pMod->mpJnt[1].mRot_y = 1024;
        pOf->mAng = DAT_00488820[pOm->mFree0].mAng0 << 16;
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 3;
        pOm->mRno3 = 0;
        om5f_remove_scr(pOm);
        om5f_set_scr(pOm, 3);
        pOm->mDisp += 2;
        set_parts_disp(pMod, pOm);
        Om_jnt_make_matrix(&pMod->mpJnt[1]);
    } else if (flag_check(pOm->mFree0 + 126)) {
        pOm->m4cd = 1;
        pMod->mpJnt[1].mRot_y = DAT_00488820[pOm->mFree0].mAng0;
        pOf->mAng = DAT_00488820[pOm->mFree0].mAng0 << 16;
        pMod->mpJnt[2].mRot_y = DAT_00488820[pOm->mFree0].mAng1;
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 2;
        pOm->mRno3 = 0;
        om5f_remove_scr(pOm);
        om5f_set_scr(pOm, 2);
        Om_jnt_make_matrix(&pMod->mpJnt[1]);
        Om_jnt_make_matrix(&pMod->mpJnt[2]);
    }
}

#endif
