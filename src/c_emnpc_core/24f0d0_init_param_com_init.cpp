// Recovered from c_emnpc_core.cpp: init_param_com_init at 0x24f0d0, 800 bytes.
// classEMNPC_CORE::init_param_com_init: motion/adj/hit/lockon/avoid init, avoid table via *pAv++ struct copies

// classEMNPC_CORE::init_param_com_init at 0x24f0d0, 800 bytes.

#ifndef RECOVERED_INIT_PARAM_COM_INIT_CPP
#define RECOVERED_INIT_PARAM_COM_INIT_CPP

#include "include/vu0.h"

class classWORK_CORE;
class classOBJ_MODEL;
class classADJ_SCR_MAN;
struct ADJ_OBJ_WORK;
struct LOCKON_WORK;
struct EM_MOTION_INIT_TBL;
struct EM_HIT_INIT_TBL;

class classWEAPON {
public:
    void weapon_quit();
};

class classADJ_OBJ {
public:
    unsigned char _pad_0[0xc];
    unsigned int mAttr;             // +0xc
    unsigned char _pad_10[0x70 - 0x10];
    ADJ_OBJ_WORK *init(classWORK_CORE *, int, unsigned int);
    ADJ_OBJ_WORK *work_set(float (*)[4], float (*)[4][4], float (*)[4]);
};

class classADJ_SCR {
public:
    void floor_check_ratio_set(float);
};

class classADJ_SCR_CYLINDER : public classADJ_SCR {
public:
    void init(classADJ_SCR_MAN *, float (*)[4], float (*)[4], float, float, float, void *);
};

class classLOCKON {
public:
    void init(classOBJ_MODEL *, int);
    LOCKON_WORK *lockon_work_set(int, unsigned char, unsigned char, float (*)[4][4], float (*)[4], float);
};

class classAVOID_OBJ {
public:
    void init(classOBJ_MODEL *);
    void form_set(int, float, float, float);
};

struct ADJ_OBJ_TBL {
    sceVu0FVECTOR pos;
    sceVu0FVECTOR size;
};

struct ADJ_OBJ_INIT {
    int num;
    unsigned int attr;
    ADJ_OBJ_TBL *pTbl;
};

struct LOCKON_INIT {
    unsigned char type;
    unsigned char group;
    signed char jnt_no;
};


struct EM_AVOID_PARAM {
    signed char m0;
    signed char m1;
    signed char m2;
    signed char m3;
    int m4;
    sceVu0FVECTOR v;                // +0x10
};

struct EM_INIT_PARAM_TBL {
    EM_MOTION_INIT_TBL *pMotion;    // +0x00
    ADJ_OBJ_INIT *pAdj_obj;         // +0x04
    float *pAdj_scr;                // +0x08
    EM_HIT_INIT_TBL *pHit;          // +0x0c
    LOCKON_INIT *pLockon;           // +0x10
    EM_AVOID_PARAM *pAvoid_param;   // +0x14
    float *pAvoid;                  // +0x18
};

class classEMNPC_CORE {
public:
    signed char mBe_flag;           // +0x00
    unsigned char _pad_1[0x90 - 1];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mOld;             // +0xa0
    unsigned char _pad_b0[0xe0 - 0xb0];
    float (*mpWmat)[4][4];          // +0xe0
    unsigned char _pad_e4[0x280 - 0xe4];
    classADJ_OBJ mAdj_obj;          // +0x280
    unsigned char _pad_2f0[0x3b0 - 0x2f0];
    classADJ_SCR_CYLINDER mAdj_scr; // +0x3b0
    unsigned char _pad_3b1[0x43c - 0x3b1];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x51c - 0x43d];
    classWEAPON *mpWeapon[13];      // +0x51c
    unsigned char _pad_550[0x710 - 0x550];
    unsigned int mCtrl_attr;        // +0x710
    unsigned char _pad_714[0x7f0 - 0x714];
    classAVOID_OBJ mAvoid_obj;      // +0x7f0
    unsigned char _pad_7f1[0x920 - 0x7f1];
    EM_AVOID_PARAM mAvoid_param[4]; // +0x920
    int init_param_motion_init(EM_MOTION_INIT_TBL *);
    int init_param_hit_init(EM_HIT_INIT_TBL *);
    void init_param_com_init(EM_INIT_PARAM_TBL *pInit_param_tbl);
};

extern classADJ_SCR_MAN DAT_004c8a60;


void classEMNPC_CORE::init_param_com_init(EM_INIT_PARAM_TBL *pInit_param_tbl)
{
    int i;

    if (!pInit_param_tbl) {
        return;
    }
    if (init_param_motion_init(pInit_param_tbl->pMotion) < 0) {
        mBe_flag = 8;
        for (i = 0; i < 13; i++) {
            if (mpWeapon[i]) {
                mpWeapon[i]->weapon_quit();
            }
        }
        return;
    }
    if (pInit_param_tbl->pAdj_obj) {
        ADJ_OBJ_INIT *pAdj = pInit_param_tbl->pAdj_obj;
        ADJ_OBJ_TBL *pTbl;
        mAdj_obj.init((classWORK_CORE *)this, pAdj->num, pAdj->attr);
        pTbl = pAdj->pTbl;
        for (i = 0; i < pAdj->num; i++, pTbl++) {
            mAdj_obj.work_set((float (*)[4])pTbl->pos, 0, (float (*)[4])pTbl->size);
        }
        if (mCtrl_attr & 0x100) {
            mAdj_obj.mAttr |= 0x20;
        }
    }
    if (pInit_param_tbl->pAdj_scr) {
        float *pScr = pInit_param_tbl->pAdj_scr;
        mAdj_scr.init(&DAT_004c8a60, (float (*)[4])mPos, (float (*)[4])mOld, pScr[0], pScr[1], pScr[2], this);
        mAdj_scr.floor_check_ratio_set(pScr[3]);
    }
    init_param_hit_init(pInit_param_tbl->pHit);
    if (pInit_param_tbl->pLockon) {
        LOCKON_INIT *pLock = pInit_param_tbl->pLockon;
        mLockon.init((classOBJ_MODEL *)this, 1);
        mLockon.lockon_work_set(0, pLock->type, pLock->group, 0,
                                pLock->jnt_no < 0 ? 0 : &mpWmat[pLock->jnt_no][3], 3000.0f);
    }
    if (pInit_param_tbl->pAvoid_param) {
        EM_AVOID_PARAM *pAv = pInit_param_tbl->pAvoid_param;
        mAvoid_param[0] = *pAv++;
        mAvoid_param[1] = *pAv++;
        mAvoid_param[2] = *pAv++;
        mAvoid_param[3] = *pAv++;
    }
    {
        float *pAvoid = pInit_param_tbl->pAvoid;
        mAvoid_obj.init((classOBJ_MODEL *)this);
        if (pAvoid) {
            mAvoid_obj.form_set(0, pAvoid[0], pAvoid[1], 0.0f);
        }
    }
}

#endif
