// Recovered from om36.cpp: om36_init at 0x3c7990, 1460 bytes.

// Recovered from om36.cpp: om36_init at 0x3c7990, 1460 bytes.
// Four-armed target dummy (om36), set-up. Allocates its work buffer, then
// builds four hit areas and lock-on points, one per arm: each arm runs
// between two points of a table, and its lock-on point sits 100 units up
// along it. It adds its collision box and floor shadow, gives each arm five
// lives and records the body joint angle. If the dummy was already broken
// (stage flag 0x10) it starts with every arm knocked off, its hit areas and
// shadow removed and the body turned; otherwise every arm is shown. Finally
// the arm chains are set running.

#ifndef RECOVERED_OM36_INIT_CPP
#define RECOVERED_OM36_INIT_CPP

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
    unsigned char _pad_0[0x80];
    _JNT_WK * mpJnt;                // +0x80
    unsigned char _pad_84[0xc];
    float (*mpMat)[4][4];           // +0x90
    void parts_disp_change(int, int);
};

struct HIT_WORK {
    unsigned char be_flag;          // +0x0
    unsigned char _pad_1[0x6f];
    unsigned long mAttr;            // +0x70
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

struct OM36_DATA {
    unsigned char mShadow0[0xc];    // +0x0
    unsigned char mShadow1[0xc];    // +0xc
    unsigned char _pad_18[0x30 - 0x18];
    sceVu0FVECTOR mLock_pos[4];     // +0x30
};

struct OM36_FREE {
    unsigned int * mpBuf;           // +0x0
    unsigned char _pad_4[4];
    int mRot;                       // +0x8
    int mC;                         // +0xc
    int mShadow;                    // +0x10
    unsigned char mLife[4];         // +0x14
    unsigned char mWait[4];         // +0x18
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
    OM36_DATA *mpData;              // +0x76c
    unsigned char _pad_770[0x10];
    OM36_FREE mFree;                // +0x780
};

extern classHEAP DAT_004bd6c0;
extern sceVu0FVECTOR DAT_00484d40[8];
extern unsigned int DAT_00484dc0[4];
extern unsigned int DAT_00484dd0[4];
extern sceVu0FVECTOR DAT_00484df0;
extern sceVu0FVECTOR DAT_005675a0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern unsigned int DAT_00552238;
extern unsigned int DAT_00552240;

extern "C" void sceVu0ScaleVector(float *v0, float *v1, float s);
extern "C" void Om_jnt_make_matrix(_JNT_WK *);

static inline void om36_shadow_off(classOM *pOm)
{
    OM36_FREE *pOf = &pOm->mFree;
    if (pOf->mShadow && pOm->mpData) {
        DAT_004c8a60.remove_add_model((ADJ_SCR_PRIM_HANDLE *)pOm->mpData->mShadow0);
        DAT_004c8ad0.remove_add_model((ADJ_SCR_PRIM_HANDLE *)pOm->mpData->mShadow1);
        pOf->mShadow = 0;
    }
}

static inline void om36_shadow_on(classOM *pOm)
{
    OM36_FREE *pOf = &pOm->mFree;
    sceVu0FVECTOR obj_ofs = { -125.0f, 0.0f, -11.25f, 1.0f };
    sceVu0FVECTOR obj_size = { 125.0f, 798.0f, 11.25f, 1.0f };

    if (!pOf->mShadow) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpData->mShadow0, pOm->mPos, pOm->mAng_y, obj_ofs, obj_size, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, (ADJ_SCR_PRIM_HANDLE *)pOm->mpData->mShadow1, pOm->mPos, pOm->mAng_y, obj_ofs, obj_size, 16, 0);
        pOf->mShadow = 1;
    }
}

void om36_init(classOM * pOm)
{
    sceVu0FVECTOR vec;
    sceVu0FVECTOR pos;
    float (*pLock)[4];
    OM36_FREE * pOf;
    classMODEL * pMod;
    int i;
    int size;

    pOf = &pOm->mFree;
    pMod = (classMODEL *)&pOm->mModel;
    pLock = pOm->mpData->mLock_pos;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    size = pOm->mBuf_size << 7;
    pOf->mpBuf = DAT_004bd6c0.malloc(size, 16);
    if (!pOf->mpBuf) {
        pOm->mRno0 = 2;
        pOm->mRno1 = 0;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
        return;
    }
    pOm->mHit.init((classOBJ_MODEL *)pOm, 4);
    pOm->mLockon.init((classOBJ_MODEL *)pOm, 4);
    for (i = 0; i < 4; i++) {
        Vu0SubVector(vec, DAT_00484d40[i << 1], DAT_00484d40[i * 2 + 1]);
        sceVu0ScaleVector(pos, vec, 100.0f / vec[1]);
        Vu0AddVector(pLock[i], DAT_00484d40[i * 2 + 1], pos);
        pOm->mHit.hit_work_set(i, 5, (int)pOm, pMod->mpMat, &DAT_00484d40[i << 1], &DAT_00484d40[(i << 1) + 1], 20.0f, 20.0f, 16, 1.0f);
        pOm->mHit.get_hit_work_adr(i)->mAttr = 0x0a20000000000000UL;
        pOm->mLockon.lockon_work_set(i, 1, 0, pMod->mpMat, &pLock[i], 300.0f);
    }
    pMod->parts_disp_change(0, 21);
    pOm->mAdj.init((classWORK_CORE *)pOm, 1, 0x3022);
    pOm->mAdj.work_set(&DAT_00484df0, 0, &DAT_005675a0);
    om36_shadow_on(pOm);
    pOm->mWeight = 500;
    pOm->m380 = 600;
    pOm->m382 = 600;
    for (i = 0; i < 4; i++) {
        pOf->mLife[i] = 5;
    }
    pOf->mRot = pMod->mpJnt[1].mRot_y;
    pOf->mC = 0;
    if (DAT_00552238 & 0x10) {
        pMod->mpJnt[1].mRot_y = 0x400;
        pOf->mRot = 0x4000000;
        pOm->mAdj_flag |= 1;
        pOm->m4cd = 1;
        for (i = 0; i < 4; i++) {
            pOm->mpChain->set_active(i * 3, 0);
            pOm->mpChain->set_active(i * 3 + 1, 1);
            pOm->mpChain->set_active(i * 3 + 2, 1);
            ((classMODEL *)&pOm->mModel)->parts_disp_off(((classMODEL *)&pOm->mModel)->get_parts_no(DAT_00484dc0[i]));
            ((classMODEL *)&pOm->mModel)->parts_disp_on(((classMODEL *)&pOm->mModel)->get_parts_no(DAT_00484dd0[i]));
        }
        om36_shadow_off(pOm);
        for (i = 0; i < 4; i++) {
            pOm->mHit.get_hit_work_adr(i)->be_flag = 0;
        }
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 2;
        pOm->mRno3 = 0;
        pOm->mLockon.get_hit_work_adr(0)->be_flag = 0;
        Om_jnt_make_matrix(&pMod->mpJnt[1]);
        DAT_00552240 |= 0x80;
    } else {
        for (i = 0; i < 4; i++) {
            pOm->mpChain->set_active(i * 3, 1);
            pOm->mpChain->set_active(i * 3 + 1, 0);
            pOm->mpChain->set_active(i * 3 + 2, 0);
            ((classMODEL *)&pOm->mModel)->parts_disp_on(((classMODEL *)&pOm->mModel)->get_parts_no(DAT_00484dc0[i]));
            ((classMODEL *)&pOm->mModel)->parts_disp_off(((classMODEL *)&pOm->mModel)->get_parts_no(DAT_00484dd0[i]));
        }
    }
    pOm->mpChain->set_state(CHAIN_STATE_1, 360);
    pOm->mpChain->set_state(CHAIN_STATE_0, 1);
}

#endif
