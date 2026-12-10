// Recovered from om4d.cpp: om4d_wait at 0x3c88c0, 376 bytes.

// Recovered from om4d.cpp: om4d_wait at 0x3c88c0, 376 bytes.
// Object 4d waits for global event bit 0x20. Then it removes its collision
// models, switches to its broken model parts, spawns the debris object and
// the break effects, and moves to state (1, 1, 1).

#ifndef RECOVERED_OM4D_WAIT_CPP
#define RECOVERED_OM4D_WAIT_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;
class classEFFECT;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
};

class classMODEL {
public:
    void set_parts_disp(classWORK_CORE *pWork);
};

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int type, unsigned int id, unsigned int a3, unsigned int a4);
};

struct OM4D_FREE {
    unsigned char _pad_0[0xc];
    int mTimer;                     // +0xc
    int mAdd_flag;                  // +0x10
};

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[15];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mMode;            // +0x18
    unsigned char _pad_19[0x37];
    classMODEL mModel;              // +0x50
    unsigned char _pad_51[0x3f];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2dc];
    sceVu0FVECTOR mSet_pos;         // +0x390
    short mSet_rot[3];              // +0x3a0
    unsigned char _pad_3a6[0x3c6];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classWORK_MAN DAT_004e69e0;
extern unsigned int DAT_00552238;

classEFFECT *Set_tbl_efc(unsigned short no, unsigned short sub, unsigned int flag);

void om4d_wait(classOM *pOm)
{
    OM4D_FREE *pOf = (OM4D_FREE *)pOm->mOm_free;
    classMODEL *pMod = &pOm->mModel;
    classOM *pOm2;

    if (DAT_00552238 & 0x20) {
        if (pOf->mAdd_flag != 0 && pOm->mpFree != 0) {
            DAT_004c8a60.remove_add_model(pOm->mpFree);
            DAT_004c8a60.remove_add_model(pOm->mpFree + 1);
            DAT_004c8ad0.remove_add_model(pOm->mpFree + 2);
            pOf->mAdd_flag = 0;
        }
        pOm->mKind = 1;
        pMod->set_parts_disp((classWORK_CORE *)pOm);
        pOf->mTimer = 0xffecaa00;
        pOm2 = (classOM *)DAT_004e69e0.malloc(8, 78, 0, 0);
        if (pOm2 != 0) {
            sceVu0CopyVector(pOm2->mSet_pos, pOm->mPos);
            pOm2->mSet_rot[0] = 0;
            pOm2->mSet_rot[1] = pOm->mDir_y;
            pOm2->mSet_rot[2] = 0;
            pOm2->mMode = 1;
        }
        Set_tbl_efc(69, 1, 0x100000);
        Set_tbl_efc(69, 2, 0x100000);
        Set_tbl_efc(69, 3, 0x100000);
        Set_tbl_efc(69, 4, 0x100000);
        Set_tbl_efc(69, 7, 0x100000);
        Set_tbl_efc(69, 8, 0x100000);
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 1;
        pOm->mRno3 = 0;
    }
}

#endif
