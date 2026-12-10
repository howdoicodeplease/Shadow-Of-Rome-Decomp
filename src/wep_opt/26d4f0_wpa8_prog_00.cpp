// Recovered from wep_opt.cpp: wpa8_prog_00 at 0x26d4f0, 1356 bytes.
// group3 clean C

#ifndef RECOVERED_WPA8_PROG_00_CPP
#define RECOVERED_WPA8_PROG_00_CPP

// wpa8_prog_00 at 0x26d4f0, 1352 bytes: weapon a8, program 0 (a thrown
// pot or barrel). Step 0 allocates a per-joint speed table and sets up
// its hit works; step 1 flies it until it hits a wall or is hit, then
// scatters the joints with random speeds and shakes the screen; step 2
// lets the pieces fall for 120 frames and then removes it.

#include "include/vu0.h"

class classHIT;
class classHIT_MAN;
class classHEAP;
class classADJ_SCR_LINE;
class classSCREEN_EFFECT;
class classEFFECT;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x68 - 1];
    unsigned short m68;             // +0x68
    unsigned char _pad_6a[2];
    unsigned short m6c;             // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;            // +0x70
    unsigned long mStatus;          // +0x78
    unsigned char m80;              // +0x80
    unsigned char _pad_81[0xb0 - 0x81];
    unsigned long mAttr2;           // +0xb0
};

struct HIT_TBL {
    signed char mGroup;             // +0x0
    signed char mNum;               // +0x1
    signed char mDiv;               // +0x2
    unsigned char _pad_3[5];
    float mRad0;                    // +0x8
    float mRad1;                    // +0xc
    sceVu0FVECTOR mOfs0;            // +0x10
    sceVu0FVECTOR mOfs1;            // +0x20
};

struct HIT_TBL_HDR {
    int mNum;                       // +0x0
    HIT_TBL *mpTbl;                 // +0x4
};

struct _JNT_WK {
    sceVu0FMATRIX mMat;             // +0x0
    unsigned char _pad_40[0xe0 - 0x40];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x6a - 0x50];
    unsigned short mJoint_num;      // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK *mpJoint;               // +0x80
    unsigned char _pad_84[0x90 - 0x84];
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x14 - 3];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL_BASE mModel;         // +0x50
    sceVu0FMATRIX *mpWmat;          // +0xe0
    unsigned char _pad_e4[0x240 - 0xe4];
    float mSpd[3];                  // +0x240
    unsigned char _pad_24c[0x254 - 0x24c];
    float mGrav;                    // +0x254
    unsigned char _pad_258[0x270 - 0x258];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x384 - 0x272];
    classWEAPON *mpOwner;           // +0x384
    unsigned char _pad_388[0x3f0 - 0x388];
    int mLine;                      // +0x3f0 (classADJ_SCR_LINE)
    unsigned char _pad_3f4[0x4b0 - 0x3f4];
    int mHit;                       // +0x4b0 (classHIT)
    unsigned char _pad_4b4[0x4e1 - 0x4b4];
    unsigned char m4e1;             // +0x4e1
    unsigned char _pad_4e2[0x540 - 0x4e2];
    float (*mpSpd)[3];              // +0x540
};

extern HIT_TBL_HDR DAT_0042cdb0[];
extern float DAT_004272f0[];
extern unsigned int DAT_004ec270;
extern classHEAP DAT_004bd6c0;
extern classSCREEN_EFFECT DAT_004e6980;
extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));

extern "C" void *malloc_heap(classHEAP *, unsigned int, int);
extern "C" void parts_disp_change(classMODEL_BASE *, int, int);
extern "C" int cross_check(classADJ_SCR_LINE *, unsigned int, float *, float *);
extern "C" void quake_on(classSCREEN_EFFECT *, unsigned char, unsigned short, unsigned short, unsigned short);
extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void all_param_clear(classHIT *);
extern "C" int hit_entry(classHIT_MAN *, classHIT *);
extern "C" HIT_WORK *hit_work_set(classHIT *, int, int, int, sceVu0FMATRIX *, float *, float *, float, float, int, float);
extern "C" classEFFECT *Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void se_call_setid_com(unsigned int, classWEAPON *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

#define HIT(p) ((classHIT *)&(p)->mHit)
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void wpa8_prog_00(classWEAPON *pWep)
{
    float (**ppSpd)[3] = &pWep->mpSpd;
    classMODEL_BASE *pModel = &pWep->mModel;
    HIT_TBL_HDR *pHdr;
    HIT_TBL *pTbl;
    HIT_WORK *pHit;
    _JNT_WK *pJnt;
    sceVu0FVECTOR cross_pos;
    sceVu0FVECTOR cross_norm;
    int hit;
    unsigned long attr;
    int i;
    int j;

    switch (pWep->mRno2) {
    case 0:
        pWep->mRno2 = 1;
        pWep->mRno3 = 0;
        pWep->mTimer0 = 0;
        *ppSpd = 0;
        *ppSpd = (float (*)[3])malloc_heap(&DAT_004bd6c0, pModel->mJoint_num * 12, 16);
        if (*ppSpd) {
            pWep->m4e1 = 1;
            parts_disp_change(pModel, 0, 21);
            get_hit_work_adr(HIT(pWep), 0)->m68 = 1200;
            get_hit_work_adr(HIT(pWep), 0)->m6c = 100;
        } else {
            pWep->mRno0 = 2;
            pWep->mRno1 = 0;
            pWep->mRno2 = 0;
            pWep->mRno3 = 0;
        }
        pHdr = &DAT_0042cdb0[pWep->mId];
        pTbl = pHdr->mpTbl;
        if (pTbl != 0) {
            for (i = 0; i < pHdr->mNum; i++, pTbl++) {
                hit_work_set(HIT(pWep), i, pTbl->mGroup, (int)pWep->mpOwner, pWep->mpWmat, pTbl->mOfs0, pTbl->mOfs1,
                             pTbl->mRad0, pTbl->mRad1, pTbl->mNum, pTbl->mDiv);
            }
        }
        get_hit_work_adr(HIT(pWep), 0)->mAttr = 0x30001000000UL;
        get_hit_work_adr(HIT(pWep), 0)->mAttr2 = 0xc00002000000000UL;
        get_hit_work_adr(HIT(pWep), 0)->m80 = 8;
        break;
    case 1:
        pWep->mSpd[1] += pWep->mGrav;
        pModel->mPos[0] += pWep->mSpd[0];
        pModel->mPos[1] += pWep->mSpd[1];
        pModel->mPos[2] += pWep->mSpd[2];
        hit = cross_check((classADJ_SCR_LINE *)&pWep->mLine, 3, cross_pos, cross_norm) != 0;
        attr = get_hit_work_adr(HIT(pWep), 0)->mStatus;
        if (hit || (attr & 0x8000000000000000ULL)) {
            pWep->mRno2 = 2;
            pWep->mRno3 = 0;
            for (j = 1; j < pModel->mJoint_num; j++) {
                pJnt = &pModel->mpJoint[j];
                pJnt->mMat[3][0] = 0.0f;
                pJnt->mMat[3][1] = 0.0f;
                pJnt->mMat[3][2] = 0.0f;
                (*ppSpd)[j][0] = 5.0f * DAT_004272f0[RAND_STEP() & 0x3f] - 2.5f;
                (*ppSpd)[j][2] = 5.0f * DAT_004272f0[RAND_STEP() & 0x3f] - 2.5f;
                (*ppSpd)[j][1] = 5.0f + 10.0f * DAT_004272f0[RAND_STEP() & 0x3f];
            }
            pWep->mTimer0 = 0;
            quake_on(&DAT_004e6980, 0, 0, 768, 60);
            Set_all_tbl_efc_pos(43, 1024, pWep->mModel.mPos);
            parts_disp_change(&pWep->mModel, 1, 21);
            se_call_setid_com(0x17090600, pWep, pWep->mGroup, pWep->mId, pWep->mModel.mPos, 0, 0, 0);
        }
        all_param_clear(HIT(pWep));
        get_hit_work_adr(HIT(pWep), 0)->mAttr = 0x10030000008UL;
        hit_entry(&DAT_004b1c08, HIT(pWep));
        break;
    case 2:
        pWep->mTimer0++;
        if (pWep->mTimer0++ > 120) {
            pWep->mTimer0 = 0;
            pWep->mRno0 = 2;
            pWep->mRno1 = 0;
            pWep->mRno2 = 0;
            pWep->mRno3 = 0;
        } else {
            for (i = 1; i < pModel->mJoint_num; i++) {
                pJnt = &pModel->mpJoint[i];
                (*ppSpd)[i][1] -= 0.6f;
                pJnt->mMat[3][0] += (*ppSpd)[i][0];
                pJnt->mMat[3][1] += (*ppSpd)[i][1];
                pJnt->mMat[3][2] += (*ppSpd)[i][2];
            }
        }
        break;
    }
}

#endif
