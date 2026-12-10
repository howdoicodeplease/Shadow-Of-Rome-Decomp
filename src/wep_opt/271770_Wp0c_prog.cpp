// Recovered from wep_opt.cpp: Wp0c_prog at 0x271770, 1508 bytes.
// group3 clean C

#ifndef RECOVERED_WP0C_PROG_CPP
#define RECOVERED_WP0C_PROG_CPP

// Wp0c_prog at 0x271770, 1520 bytes: weapon 0c (a held shield) per-frame
// program. While held in mode 2 it hangs joints 1 and 2 on the holder's
// parts by the holder's stance, swings joint 5 on motion bit 26, keeps
// the break level in step with the holder and, for weapon 218, hides or
// shows four parts when the holder is character 2/46.

#include "include/vu0.h"

class classMODEL_BASE;
class classMOTION_SPLINE;

struct PARTS_TBL {
    signed char mJnt0;              // +0x0
    signed char _pad_1;
    signed char mJnt2;              // +0x2
    signed char _pad_3;
    signed char mJnt4;              // +0x4
};

struct OFS_TBL {
    float m0;
    float m4;
    float m8;
    float mC;
    short m10;
    short m12;
    short m14;
    short _pad_16;
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[5];
    unsigned char mRes_group;       // +0x8
    unsigned char mRes_id;          // +0x9
    unsigned char _pad_a[0x50 - 0xa];
    unsigned char mModel[0x21c - 0x50]; // +0x50
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x448 - 0x220];
    unsigned long mAttribute;       // +0x448
    unsigned char _pad_450[0x4cc - 0x450];
    signed char m4cc;               // +0x4cc
    unsigned char _pad_4cd[0x5d6 - 0x4cd];
    signed char m5d6;               // +0x5d6
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char _pad_3;
    signed char m4;                 // +0x4
    unsigned char _pad_5[0x16 - 5];
    unsigned char mRno2;            // +0x16
    unsigned char mTimer;           // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    unsigned char mModel[0x382 - 0x50]; // +0x50
    short m382;                     // +0x382
    classCHARACTER *mpOwner;        // +0x384
    unsigned char _pad_388[0x397 - 0x388];
    signed char mParent_jnt_status; // +0x397
    signed char mParent_jnt_status_old; // +0x398
    unsigned char _pad_399[0x4e8 - 0x399];
    unsigned long m4e8;             // +0x4e8
    unsigned char _pad_4f0[0x510 - 0x4f0];
    OFS_TBL *mpOfs;                 // +0x510
    unsigned char _pad_514[0x540 - 0x514];
    float mSwing;                   // +0x540
};

extern PARTS_TBL **DAT_00432c40[];

extern "C" int get_parts_no__15classMODEL_BASEFUi(void *, unsigned int);
extern "C" void parts_disp_off__15classMODEL_BASEFi(void *, int);
extern "C" void parts_disp_on__15classMODEL_BASEFi(void *, int);
extern "C" void jnt_parent_set_dir__15classMODEL_BASEFUcP15classMODEL_BASEScfffsss(void *, unsigned char, void *, signed char, float, float, float, short, short, short);
extern "C" void jnt_parent_reset__15classMODEL_BASEFUc(void *, unsigned char);
extern "C" void set_parts_disp__10classMODELFP14classWORK_CORE(void *, void *);
extern "C" int Wep_break_able_check__FUl(unsigned long);
extern "C" unsigned int seq_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);

#define PARTS_OFF(p, h) parts_disp_off__15classMODEL_BASEFi((p)->mModel, get_parts_no__15classMODEL_BASEFUi((p)->mModel, h))
#define PARTS_ON(p, h) parts_disp_on__15classMODEL_BASEFi((p)->mModel, get_parts_no__15classMODEL_BASEFUi((p)->mModel, h))

void Wp0c_prog(classWEAPON *pWep)
{
    classCHARACTER *pChr;
    OFS_TBL *pOfs;
    float swing;
    unsigned char *pNo;
    unsigned char *pGrp;

    pChr = pWep->mpOwner;
    if (pChr != 0 && pWep->mParent_jnt_status == 2) {
        switch (pChr->mAttribute & 7) {
        case 0:
            pOfs = &pWep->mpOfs[1];
            break;
        case 1:
            pOfs = &pWep->mpOfs[3];
            break;
        case 2:
            pOfs = &pWep->mpOfs[5];
            break;
        case 3:
            pOfs = &pWep->mpOfs[7];
            break;
        case 6:
            pOfs = &pWep->mpOfs[9];
            break;
        }
        pNo = &pChr->mRes_id;
        pGrp = &pChr->mRes_group;
        jnt_parent_set_dir__15classMODEL_BASEFUcP15classMODEL_BASEScfffsss(pWep->mModel, 1, pChr->mModel,
            DAT_00432c40[*pGrp][*pNo]->mJnt4, 0.0f, 0.0f, 0.0f, 0, 3072, 0);
        jnt_parent_set_dir__15classMODEL_BASEFUcP15classMODEL_BASEScfffsss(pWep->mModel, 2, pChr->mModel,
            DAT_00432c40[*pGrp][*pNo]->mJnt2, pOfs->m4, pOfs->m8, pOfs->mC,
            pOfs->m10, pOfs->m12, pOfs->m14);
        if (pChr->m4cc > 1) {
            if (pChr->m5d6 > 3) {
                pWep->m4 = 1;
            } else {
                pWep->m4 = 4 - pChr->m5d6;
            }
        } else {
            if (pChr->m5d6 > 3) {
                pWep->m4 = 5;
            } else {
                pWep->m4 = 8 - pChr->m5d6;
            }
        }
        switch (pWep->mRno2) {
        case 0:
            if (seq_get__18classMOTION_SPLINEFUi(pChr->mpMotion, 0) & 0x4000000) {
                pWep->mRno2 = 1;
                pWep->mTimer = 0;
            } else {
                jnt_parent_reset__15classMODEL_BASEFUc(pWep->mModel, 5);
            }
            pWep->mSwing = 0.0f;
            break;
        case 1:
            if (++pWep->mTimer > 10) {
                pWep->mTimer = 10;
            }
            pWep->mSwing = 0.5890486f * (unsigned int)pWep->mTimer / 10.0f;
            if (seq_get__18classMOTION_SPLINEFUi(pChr->mpMotion, 0) & 0x4000000) {
                jnt_parent_set_dir__15classMODEL_BASEFUcP15classMODEL_BASEScfffsss(pWep->mModel, 5, pChr->mModel,
                    DAT_00432c40[*pGrp][*pNo]->mJnt0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
                break;
            }
            pWep->mRno2 = 2;
        case 2:
            swing = -pWep->mSwing / 2.0f;
            pWep->mSwing = swing;
            swing = swing < 0.0f ? -swing : swing;
            if (swing < 0.01f) {
                pWep->mRno2 = 0;
            }
            jnt_parent_reset__15classMODEL_BASEFUc(pWep->mModel, 5);
            break;
        }
        if (Wep_break_able_check__FUl(pWep->m4e8 & 0xffffffefffffffffULL)) {
            pWep->m382 = pChr->m5d6 + (unsigned char)(pChr->m4cc > 1);
        } else {
            pChr->m5d6 = pWep->m382;
        }
        if (pWep->mId == 218 && pWep->mParent_jnt_status != pWep->mParent_jnt_status_old) {
            if (pChr->mGroup == 2 && pChr->mId == 46) {
                PARTS_OFF(pWep, 0xfc4b9444);
                PARTS_OFF(pWep, 0xf43bb7b2);
                PARTS_OFF(pWep, 0xcc2bdb20);
                PARTS_OFF(pWep, 0xc41bfe8e);
            } else {
                PARTS_ON(pWep, 0xfc4b9444);
                PARTS_ON(pWep, 0xf43bb7b2);
                PARTS_ON(pWep, 0xcc2bdb20);
                PARTS_ON(pWep, 0xc41bfe8e);
            }
        }
    } else {
        pWep->m4 = 0;
        if (pWep->mId == 218 && pWep->mParent_jnt_status != pWep->mParent_jnt_status_old) {
            PARTS_OFF(pWep, 0xfc4b9444);
            PARTS_OFF(pWep, 0xf43bb7b2);
            PARTS_OFF(pWep, 0xcc2bdb20);
            PARTS_OFF(pWep, 0xc41bfe8e);
        }
        pWep->mSwing = 0.0f;
    }
    set_parts_disp__10classMODELFP14classWORK_CORE(pWep->mModel, pWep);
}

#endif
