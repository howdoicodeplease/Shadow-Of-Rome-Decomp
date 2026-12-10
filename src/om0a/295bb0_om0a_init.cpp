// Recovered from om0a.cpp: om0a_init at 0x295bb0, 988 bytes.

#ifndef RECOVERED_OM0A_INIT_CPP
#define RECOVERED_OM0A_INIT_CPP

// Recovered from om0a.cpp: om0a_init at 0x295bb0, 988 bytes.
// Object 0a (a cart) init. Sets up its three push boxes and its collision
// cylinders from the per-type tables, the hit work for both wheels, clears
// the free work's matrix and puts every joint at the object's position, then
// sets the parts display and starts the two smoke packets.

#include "include/vu0.h"

class classWORK_CORE;
class classOBJ_MODEL;
class classEFFECT;
class classADJ_SCR_MAN;
struct ADJ_OBJ_WORK;
struct ADJ_SCR_FORM_WORK;
struct HIT_WORK;

class classADJ_OBJ {
public:
    ADJ_OBJ_WORK * init(classWORK_CORE *pWork, int num, unsigned int attr);
    ADJ_OBJ_WORK * work_set(float (*pSize)[4], float (*pMat)[4][4], float (*pOffset)[4]);
    void prepare(void);
    unsigned char _pad_0[0x10];
};

class classADJ_SCR {
public:
    void prepare(void);
};

class classADJ_SCR_CYLINDER : public classADJ_SCR {
public:
    void init(classADJ_SCR_MAN *pMan, float (*pPos)[4], float (*pPos_old)[4], int num, void *pParent);
    ADJ_SCR_FORM_WORK * work_entry(float x, float y, float z, float rx, float ry, float rz, int type);
};

class classHIT {
public:
    HIT_WORK * init(classOBJ_MODEL *pObj, int num);
};

class classMODEL {
public:
    void set_parts_disp_control(unsigned char group, unsigned char id, unsigned char kind);
};

struct _JNT_WK {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mTrans;           // +0x30
};

struct OM0A_FREE {
    sceVu0FVECTOR mMat[4];          // +0x00
    unsigned char _pad_40[0x60];
    sceVu0FVECTOR mPos;             // +0xa0
    unsigned char mPckt0[0x10];     // +0xb0
    unsigned char mPckt1[0x14];     // +0xc0
    classEFFECT *mpSmoke0;          // +0xd4
    classEFFECT *mpSmoke1;          // +0xd8
};

struct OM0A_TBL {
    sceVu0FVECTOR m0;
    sceVu0FVECTOR m1;
    sceVu0FVECTOR m2;
};

class classOM {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[1];
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[15];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[1];
    unsigned char mFree2;           // +0x1a
    unsigned char _pad_1b[0x35];
    unsigned int mModel_flag;       // +0x50 (classMODEL)
    unsigned char _pad_54[0x3c];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mPos_old;         // +0xa0
    unsigned char _pad_b0[2];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2c];
    _JNT_WK *mpJnt;                 // +0xe0
    unsigned char _pad_e4[0x15c];
    sceVu0FVECTOR m240;             // +0x240
    unsigned char _pad_250[0x20];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj_obj;          // +0x280
    unsigned char _pad_290[0x120];
    classADJ_SCR_CYLINDER mCyl;     // +0x3b0
    unsigned char _pad_3b1[0x7f];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0xdd];
    short mDir_y_old;               // +0x50e
    unsigned char _pad_510[0x25c];
    OM0A_FREE *mpFree;              // +0x76c
};

extern OM0A_TBL DAT_00459ca0[];
extern OM0A_TBL DAT_00459d00[];
extern classADJ_SCR_MAN DAT_004c8a60;

void Om0a_hit_work_set(classOM *pOm, int no, float r);
extern "C" classEFFECT * Set_pckt_smoke(classOBJ_MODEL *, float *, unsigned int, void *, unsigned char);

void om0a_init(classOM * pOm)
{
    int count0;
    int count1;
    float wheel_r;
    _JNT_WK *pWmat;
    OM0A_FREE * pOf;

    pOf = pOm->mpFree;
    pOm->mModel_flag |= 0x1800;
    sceVu0FVECTOR size = { 100.0f, 200.0f, 0.0f, 0.0f };
    sceVu0FVECTOR offset = { 0.0f, -90.0f, 0.0f, 0.0f };
    sceVu0FVECTOR offset2 = { 0.0f, -90.0f, -80.0f, 0.0f };
    pOm->mAdj_obj.init((classWORK_CORE *)pOm, 3, 4224);
    size[0] = DAT_00459ca0[pOm->mFree0].m0[0];
    pOm->mAdj_obj.work_set((float (*)[4])size, 0, (float (*)[4])offset);
    size[0] = DAT_00459ca0[pOm->mFree0].m1[0];
    pOm->mAdj_obj.work_set((float (*)[4])size, 0, (float (*)[4])offset);
    size[0] = DAT_00459ca0[pOm->mFree0].m2[0];
    pOm->mAdj_obj.work_set((float (*)[4])size, 0, (float (*)[4])offset2);
    pOm->mAdj_obj.prepare();
    pOm->mCyl.init(&DAT_004c8a60, (float (*)[4])pOm->mPos, (float (*)[4])pOm->mPos_old, 3, pOm);
    pOm->mCyl.work_entry(DAT_00459d00[pOm->mFree0].m0[0], DAT_00459d00[pOm->mFree0].m0[1],
                         DAT_00459d00[pOm->mFree0].m0[2], 0.0f, 0.0f, 0.0f, 0);
    pOm->mCyl.work_entry(DAT_00459d00[pOm->mFree0].m1[0], DAT_00459d00[pOm->mFree0].m1[1],
                         DAT_00459d00[pOm->mFree0].m1[2], 0.0f, 0.0f, 0.0f, 0);
    pOm->mCyl.work_entry(DAT_00459d00[pOm->mFree0].m2[0], DAT_00459d00[pOm->mFree0].m2[1],
                         DAT_00459d00[pOm->mFree0].m2[2], 0.0f, 0.0f, 0.0f, 0);
    pOm->mCyl.prepare();
    pOm->mHit.init((classOBJ_MODEL *)pOm, 2);
    if (pOm->mFree2 == 3) {
        wheel_r = 0.0f;
    } else {
        wheel_r = 0.0f;
    }
    Om0a_hit_work_set(pOm, 0, wheel_r);
    Om0a_hit_work_set(pOm, 1, wheel_r);
    for (count0 = 0; count0 < 4; count0++) {
        for (count1 = 0; count1 < 4; count1++) {
            ((int *)pOf->mMat[count0])[count1] = 0;
        }
        pWmat = (_JNT_WK *)((char *)pOm->mpJnt + count0 * 64);
        Vu0CopyVector(pWmat->mTrans, pOm->mPos);
    }
    if (pOm->mFree2 == 3) {
        Om0a_hit_work_set(pOm, 0, 25.0f);
        Om0a_hit_work_set(pOm, 1, 25.0f);
    }
    sceVu0CopyVector(pOf->mPos, pOm->m240);
    ((classMODEL *)&pOm->mModel_flag)->set_parts_disp_control(pOm->mGroup, pOm->mId, pOm->mKind);
    pOm->mDir_y_old = pOm->mDir_y;
    pOm->mTimer0 = 0;
    pOf->mpSmoke0 = Set_pckt_smoke((classOBJ_MODEL *)pOm, 0, 0, pOf->mPckt0, 0);
    pOf->mpSmoke1 = Set_pckt_smoke((classOBJ_MODEL *)pOm, 0, 64, pOf->mPckt1, 0);
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
}

#endif
