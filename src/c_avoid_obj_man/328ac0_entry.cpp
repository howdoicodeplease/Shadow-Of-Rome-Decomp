// Recovered from c_avoid_obj_man.cpp: entry at 0x328ac0, 224 bytes.
// queue an avoid object; unused {1,1,1,1} local initializer

#ifndef RECOVERED_ENTRY_CPP
#define RECOVERED_ENTRY_CPP

#ifndef RECOVERED_AVOID_OBJ_MAN_ENTRY_CPP
#define RECOVERED_AVOID_OBJ_MAN_ENTRY_CPP

// Recovered from c_avoid_obj_man.cpp: classAVOID_OBJ_MAN::entry at
// 0x328ac0, 224 bytes. Queues an avoid object in the current queue
// (64 entries each) with its position and size.

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos; // +0x90
};

class classAVOID_OBJ {
public:
    classOBJ_MODEL* mpObj;    // +0x0
    signed char mEnable_flag; // +0x4
    signed char mForm_type;   // +0x5
    signed char mAvoid_group; // +0x6
    unsigned char _pad_7[0x40 - 7];
    sceVu0FVECTOR mPos;       // +0x40
    sceVu0FVECTOR mSize;      // +0x50
};

struct AVOID_OBJ_QUE {
    classOBJ_MODEL* pObj;     // +0x00
    signed char form_type;    // +0x04
    signed char avoid_group;  // +0x05
    unsigned char _pad_6[0x10 - 6];
    sceVu0FVECTOR pos;        // +0x10
    sceVu0FVECTOR size;       // +0x20
};

class classAVOID_OBJ_MAN {
public:
    AVOID_OBJ_QUE mQue[2][64];  // +0x0000
    short mQue_num[2];          // +0x1800
    signed char mQue_index;     // +0x1804
    AVOID_OBJ_QUE * entry(classAVOID_OBJ * pAvoid);
};

AVOID_OBJ_QUE * classAVOID_OBJ_MAN::entry(classAVOID_OBJ * pAvoid)
{
    AVOID_OBJ_QUE * pQue;
    sceVu0FVECTOR vec = {1.0f, 1.0f, 1.0f, 1.0f};

    if (mQue_num[mQue_index] >= 64) {
        return 0;
    }
    if (!pAvoid->mEnable_flag) {
        return 0;
    }
    pQue = &mQue[mQue_index][mQue_num[mQue_index]];
    mQue_num[mQue_index]++;
    pQue->pObj = pAvoid->mpObj;
    pQue->form_type = pAvoid->mForm_type;
    pQue->avoid_group = pAvoid->mAvoid_group;
    if (pAvoid->mpObj) {
        sceVu0CopyVector(pQue->pos, pAvoid->mpObj->pos);
    } else {
        sceVu0CopyVector(pQue->pos, pAvoid->mPos);
    }
    sceVu0CopyVector(pQue->size, pAvoid->mSize);
    return pQue;
}

#endif

#endif
