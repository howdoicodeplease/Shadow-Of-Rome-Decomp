// Recovered from om49.cpp: om49_init at 0x3b95f0, 792 bytes.
// group3 clean C

#ifndef RECOVERED_OM49_INIT_CPP
#define RECOVERED_OM49_INIT_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;
struct ADJ_OBJ_WORK;
struct ADJ_SCR_PRIM_HANDLE;

class classHEAP {
public:
    unsigned int * malloc(unsigned int size, int align);
};

class classADJ_SCR_MAN {
public:
    unsigned int * add_cube_model(classWORK_CORE *, ADJ_SCR_PRIM_HANDLE *, float *, int, float *, float *, int, int);
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *);
};

enum CHAIN_STATE { CHAIN_STATE_0, CHAIN_STATE_1 };

class classCHAIN {
public:
    void set_active(unsigned char, bool);
    void set_state(CHAIN_STATE, int);
};

struct _JNT_WK {
    unsigned char _pad_0[0xc0];
    short mRot_y;                   // +0xc0
    unsigned char _pad_c2[0xe0 - 0xc2];
};

class classMODEL_BASE {
public:
    int get_parts_no(unsigned int);
    void parts_disp_off(int);
    void parts_disp_on(int);
};

class classMODEL : public classMODEL_BASE {
public:
    void set_parts_disp(classWORK_CORE *);
    unsigned char _pad_0[0x80];
    _JNT_WK * mpJnt;                // +0x80
    unsigned char _pad_84[0xc];
    float (*mpMat)[4][4];           // +0x90
    void parts_disp_change(int, int);
};

struct HIT_WORK {
    unsigned char be_flag;          // +0x0
    unsigned char _pad_1[0x67];
    unsigned short m68;             // +0x68
    unsigned char _pad_6a[2];
    unsigned short m6c;             // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[8];
    unsigned char m80;              // +0x80
    unsigned char _pad_81[0x2f];
    unsigned long mb0;              // +0xb0
};

class classHIT {
public:
    HIT_WORK *init(classOBJ_MODEL *pParent, int work_num);
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pMat)[4][4], float (*pPos0)[4], float (*pPos1)[4], float rad0, float rad1, int hit_num, float time_div);
    HIT_WORK *get_hit_work_adr(int);
};

struct LOCKON_WORK {
    unsigned char be_flag;          // +0x0
};

class classLOCKON {
public:
    LOCKON_WORK *init(classOBJ_MODEL *pParent, int work_num);
    LOCKON_WORK *lockon_work_set(int id, unsigned char a2, unsigned char a3, float (*pMat)[4][4], float (*pPos)[4], float ofs);
    LOCKON_WORK *get_hit_work_adr(int);
};

class classADJ_OBJ {
public:
    ADJ_OBJ_WORK *init(classWORK_CORE *pParent, int work_num, unsigned int attr);
    ADJ_OBJ_WORK *work_set(float (*size)[4], float (*pMat)[4][4], float (*pPos)[4]);
};

struct OM49_FREE {
    unsigned int * mpBuf;
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x38];
    unsigned char mModel;           // +0x50
    unsigned char _pad_51[0x3f];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[6];
    unsigned short mBuf_size;       // +0xba
    unsigned char _pad_bc[0x22c - 0xbc];
    classCHAIN *mpChain;            // +0x22c
    unsigned char _pad_230[0x40];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0xe];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_281[0xb];
    unsigned int mAdj_flag;         // +0x28c
    unsigned char _pad_290[0x74];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x7a];
    short m380;                     // +0x380
    short m382;                     // +0x382
    unsigned char _pad_384[0xac];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0xb];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x90];
    unsigned char m4cd;             // +0x4cd
    unsigned char _pad_4ce[0x29e];
    void *mpData;                   // +0x76c
    unsigned char _pad_770[0x10];
    OM49_FREE mFree;                // +0x780
};

extern classHEAP DAT_004bd6c0;
extern sceVu0FVECTOR DAT_00484990;
extern sceVu0FVECTOR DAT_004849a0;
extern sceVu0FVECTOR DAT_004849b0;
extern sceVu0FVECTOR DAT_004849c0;
extern sceVu0FVECTOR DAT_004849d0;
extern sceVu0FVECTOR DAT_004849e0;
extern sceVu0FVECTOR DAT_004849f0;
extern sceVu0FVECTOR DAT_00484a10;
extern sceVu0FVECTOR DAT_00560960;

void om49_init(classOM * pOm)
{
    OM49_FREE * pOf;
    classMODEL * pMod;

    pOf = &pOm->mFree;
    pMod = (classMODEL *)&pOm->mModel;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pOf->mpBuf = DAT_004bd6c0.malloc(pOm->mBuf_size << 7, 16);
    if (!pOf->mpBuf) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    pOm->mHit.init((classOBJ_MODEL *)pOm, 3);
    pOm->mHit.hit_work_set(0, 5, (int)pOm, &pMod->mpMat[1], &DAT_00484990, &DAT_004849a0, 30.0f, 30.0f, 3, 1.0f);
    pOm->mHit.get_hit_work_adr(0)->mAttr = 0x0a20000000000000UL;
    pOm->mHit.hit_work_set(1, 4, (int)pOm, pMod->mpMat, &DAT_004849b0, &DAT_004849c0, 20.0f, 10.0f, 15, 1.0f);
    pOm->mHit.get_hit_work_adr(1)->mAttr = 0x12012000008UL;
    pOm->mHit.get_hit_work_adr(1)->m68 = 200;
    pOm->mHit.get_hit_work_adr(1)->m6c = 100;
    pOm->mHit.get_hit_work_adr(1)->m80 = 5;
    pOm->mHit.get_hit_work_adr(1)->mb0 = 0x100000002UL;
    pOm->mHit.hit_work_set(2, 4, (int)pOm, pMod->mpMat, &DAT_004849d0, &DAT_004849e0, 20.0f, 10.0f, 15, 1.0f);
    pOm->mHit.get_hit_work_adr(2)->mAttr = 0x12012000008UL;
    pOm->mHit.get_hit_work_adr(2)->m68 = 200;
    pOm->mHit.get_hit_work_adr(2)->m6c = 100;
    pOm->mHit.get_hit_work_adr(2)->m80 = 5;
    pOm->mHit.get_hit_work_adr(2)->mb0 = 0x100000002UL;
    pOm->mLockon.init((classOBJ_MODEL *)pOm, 1);
    pOm->mLockon.lockon_work_set(0, 1, 0, pMod->mpMat, &DAT_004849f0, 500.0f);
    pMod->set_parts_disp((classWORK_CORE *)pOm);
    pMod->parts_disp_change(0, 21);
    pOm->mAdj.init((classWORK_CORE *)pOm, 1, 0x3020);
    pOm->mAdj.work_set(&DAT_00484a10, 0, &DAT_00560960);
    pOm->mWeight = 500;
    pOm->m380 = 400;
    pOm->m382 = 400;
}

#endif
