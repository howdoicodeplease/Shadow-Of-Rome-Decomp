// Recovered from om53.cpp: om53_wait at 0x3caf30, 1108 bytes.
// loop locals are scoped per case (i before attr)

// Recovered from om53.cpp: om53_wait at 0x3caf30, 1108 bytes.
// The gong stand of object 53 (the gongs are moved by om53_dora_move).
// State 0: when a gong was struck (free +0xa) the four gong hits get the
// attack attribute of the struck gong and the stand starts to sink with a
// sound 900 above it. State 1: it sinks faster and faster; at the bottom the
// gong hits turn off, the landing sound and eight dust effects play and a
// 180-frame wait starts. State 2: the wait. State 3: it rises again in
// 60-frame steps, with a sound at every other step, until it is back at
// 300, then returns to state 0.

#ifndef RECOVERED_OM53_WAIT_CPP
#define RECOVERED_OM53_WAIT_CPP

#include "include/vu0.h"

class classHIT;
class classLOCKON;
class classLOCKON_MAN;
class classOBJ_MODEL;

struct HIT_WORK {
    unsigned char be_flag;          // +0x0
    unsigned char _pad_1[0xb0 - 1];
    unsigned long mAttr;            // +0xb0
};

struct _JNT_WK {
    char pad0[0x30];
    sceVu0FVECTOR mTrans;           // +0x30
    char pad1[0xe0 - 0x40];
};

struct OM53_FREE {
    char pad0[0xa];
    unsigned char mHit;             // +0xa
    unsigned char mWait;            // +0xb
    unsigned char mSound;           // +0xc
    unsigned char mDora_no;         // +0xd
};

class classOM {
public:
    char pad0[0x17];
    unsigned char mRno3;            // +0x17
    char pad1[0x90 - 0x18];
    sceVu0FVECTOR mPos;             // +0x90
    char pad2[0xd0 - 0xa0];
    _JNT_WK *mpJnt;                 // +0xd0
    char pad3[0x244 - 0xd4];
    float mSpd;                     // +0x244
    char pad4[0x270 - 0x248];
    short mTimer0;                  // +0x270
    char pad5[0x430 - 0x272];
    char mHit[0xc];                 // +0x430 (classHIT)
    char mLockon[0x780 - 0x43c];    // +0x43c (classLOCKON)
    OM53_FREE mFree;                // +0x780
};

extern unsigned long DAT_00485038[];
extern classLOCKON_MAN DAT_004e7080;

extern "C" void om53_dora_move(classOM *);
extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
extern "C" void Set_tbl_efc_obj(unsigned short, unsigned short, classOBJ_MODEL *, float *, unsigned char, unsigned char, unsigned int);
extern "C" int lockon_entry(classLOCKON_MAN *, classLOCKON *, unsigned char);
extern "C" void Om_jnt_make_matrix(_JNT_WK *);

void om53_wait(classOM *pOm)
{
    sceVu0FVECTOR ofs;
    OM53_FREE *pOf;
    _JNT_WK *pJnt;
    sceVu0FVECTOR snd_pos;

    pOf = &pOm->mFree;
    pJnt = &pOm->mpJnt[1];
    om53_dora_move(pOm);
    switch (pOm->mRno3) {
    case 0:
        if (pOf->mHit) {
            unsigned int i;
            unsigned long attr;

            pOm->mSpd = 0.0f;
            attr = 0;
            if (pOm->mFree.mDora_no) {
                attr = DAT_00485038[pOm->mFree.mDora_no];
            }
            for (i = 0; i < 4; i++) {
                get_hit_work_adr((classHIT *)pOm->mHit, i)->be_flag = 1;
                get_hit_work_adr((classHIT *)pOm->mHit, i)->mAttr = attr;
            }
            pOm->mRno3++;
            sceVu0CopyVector(snd_pos, pOm->mPos);
            snd_pos[1] += 900.0f;
            se_call(0x1530b00, pOm, snd_pos, 0, 0, 0);
        }
        break;
    case 1:
        pOm->mSpd -= 0.8f;
        pJnt->mTrans[1] += pOm->mSpd;
        if (pJnt->mTrans[1] <= 0.0f) {
            unsigned int i;

            pJnt->mTrans[1] = 0.0f;
            for (i = 0; i < 4; i++) {
                get_hit_work_adr((classHIT *)pOm->mHit, i)->be_flag = 0;
            }
            pOm->mTimer0 = 180;
            pOm->mRno3++;
            se_call(0x3530b00, pOm, pOm->mPos, 0, 0, 0);
            ofs[0] = 0.0f;
            ofs[1] = 0.0f;
            ofs[2] = 120.0f;
            ofs[3] = 1.0f;
            Set_tbl_efc_obj(67, 4, (classOBJ_MODEL *)pOm, ofs, 0, 9, 0x8000);
            Set_tbl_efc_obj(67, 5, (classOBJ_MODEL *)pOm, ofs, 0, 9, 0x8000);
            ofs[0] = 0.0f;
            ofs[2] = -120.0f;
            Set_tbl_efc_obj(67, 0, (classOBJ_MODEL *)pOm, ofs, 0, 9, 0x8000);
            Set_tbl_efc_obj(67, 1, (classOBJ_MODEL *)pOm, ofs, 0, 9, 0x8000);
            ofs[0] = 120.0f;
            ofs[2] = 0.0f;
            Set_tbl_efc_obj(67, 6, (classOBJ_MODEL *)pOm, ofs, 0, 9, 0x8000);
            Set_tbl_efc_obj(67, 7, (classOBJ_MODEL *)pOm, ofs, 0, 9, 0x8000);
            ofs[0] = -120.0f;
            ofs[2] = 0.0f;
            Set_tbl_efc_obj(67, 2, (classOBJ_MODEL *)pOm, ofs, 0, 9, 0x8000);
            Set_tbl_efc_obj(67, 3, (classOBJ_MODEL *)pOm, ofs, 0, 9, 0x8000);
        }
        break;
    case 2:
        if (--pOm->mTimer0 == 0) {
            pOf->mWait = 1;
            pOf->mSound = 1;
            pOm->mRno3++;
        }
        break;
    case 3:
        if (--pOf->mWait == 0) {
            if (pOf->mSound) {
                pOm->mSpd = 1.6667f;
                pOf->mWait = 60;
                pOf->mSound = 0;
                sceVu0CopyVector(snd_pos, pOm->mPos);
                snd_pos[1] += 900.0f;
                se_call(0x2530b00, pOm, snd_pos, 0, 0, 0);
            } else {
                pOm->mSpd = 0.0f;
                pOf->mWait = 60;
                pOf->mSound = 1;
            }
        }
        pJnt->mTrans[1] += pOm->mSpd;
        if (pJnt->mTrans[1] >= 300.0f) {
            pJnt->mTrans[1] = 300.0f;
            pOf->mHit = 0;
            pOm->mRno3 = 0;
        }
        break;
    }
    lockon_entry(&DAT_004e7080, (classLOCKON *)pOm->mLockon, 0);
    Om_jnt_make_matrix(pJnt);
}

#endif
