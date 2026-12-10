// Recovered from om29.cpp: om29_wait at 0x3f1210, 460 bytes.
// om29 wait

// Recovered from om29.cpp: om29_wait at 0x3f1210, 460 bytes.
// Drops object 29 by 60 units a frame. Once it reaches its set height it
// rests 20 units above it, sets its event flag (130 past its event base),
// shakes the player's pad and the screen, spawns object 123 at its position
// when its event is 4, plays the landing sound and effect 71. While still
// falling it plays the falling sound.

#ifndef RECOVERED_OM29_WAIT_CPP
#define RECOVERED_OM29_WAIT_CPP

#include "include/vu0.h"

class classEFFECT;

class classPAD {
public:
    void vib_set_large(int port, unsigned char power, unsigned char decay, unsigned short time);
};

class classSCREEN_EFFECT {
public:
    void quake_on(unsigned char type, unsigned short x, unsigned short y, unsigned short time);
};

class classPLAYER {
public:
    unsigned char _pad_0[0x6c2];
    unsigned char mPad_no;          // +0x6c2
};

class classOBJ_MODEL;

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int no, float (*pos)[4]);
    classOBJ_MODEL *malloc(unsigned int kind, unsigned int type, unsigned int arg0, unsigned int arg1);
};

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mPos;             // +0x40
};

struct OM29_FREE {
    unsigned char _pad_0[1];
};

class classOM {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[19];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mEvent;           // +0x18
    unsigned char _pad_19[0x37];
    classMODEL mModel;              // +0x50
    unsigned char _pad_a0[0x2f0];
    sceVu0FVECTOR mSet_pos;         // +0x390
};

#define OM_POS(p) ((float *)((char *)(p) + 0x90))
#define FLAG_SET(tbl, no) ((tbl)[(unsigned int)(no) >> 5] |= (1 << ((no) & 0x1f)))

extern classWORK_MAN DAT_004e69e0;
extern classPAD DAT_004bc400;
extern classSCREEN_EFFECT DAT_004e6980;
extern unsigned int DAT_00552230[];

void se_call(unsigned int id, unsigned int work, float *pos, unsigned int flag, signed char vol, unsigned char pan);
classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);

void om29_wait(classOM *pOm)
{
    classMODEL *pMod;
    classOM *pOm2;
    classPLAYER *pPl;

    pMod = &pOm->mModel;
    pMod->mPos[1] += -60.0f;
    if (pMod->mPos[1] <= pOm->mSet_pos[1]) {
        pMod->mPos[1] = 20.0f + pOm->mSet_pos[1];
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 2;
        pOm->mRno3 = 0;
        FLAG_SET(DAT_00552230, pOm->mEvent + 130);
        if ((pPl = DAT_004e69e0.get_pl_work_adr(0, 0)) != 0) {
            DAT_004bc400.vib_set_large(pPl->mPad_no, 255, 84, 60);
        }
        DAT_004e6980.quake_on(0, 0, 4096, 60);
        if (pOm->mEvent == 4) {
            pOm2 = (classOM *)DAT_004e69e0.malloc(8, 123, 0, 0);
            if (pOm2 != 0) {
                sceVu0CopyVector(pOm2->mSet_pos, pMod->mPos);
                pOm2->mEvent = 3;
            }
            se_call(0x2290b00, (unsigned int)pOm, OM_POS(pOm), 0, 0, 0);
        } else {
            se_call(0x1290b00, (unsigned int)pOm, OM_POS(pOm), 0, 0, 0);
        }
        pOm->mFlag |= 0x10;
        Set_all_tbl_efc_pos(71, 0x400, pMod->mPos);
    } else {
        se_call(0x290b00, (unsigned int)pOm, OM_POS(pOm), 4, 0, 0);
    }
}

#endif
