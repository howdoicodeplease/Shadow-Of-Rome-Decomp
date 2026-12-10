// Recovered from c_lockon_man.cpp: around_char_call at 0x173a80, 360 bytes.
// big10 clean C

// Recovered from c_lockon.cpp: classLOCKON_MAN::around_char_call at 0x173a80.
// Calls every locked-on character of the given groups that is within rad
// of null_pos (any distance when rad <= 0): stores call_type and the caller.

#ifndef RECOVERED_AROUND_CHAR_CALL_CPP
#define RECOVERED_AROUND_CHAR_CALL_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classCHARACTER {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x30 - 1];
    unsigned long mCondition;       // +0x30
    unsigned char _pad_38[0x450 - 0x38];
    unsigned char mGroup;           // +0x450
    unsigned char _pad_451[0x4d1 - 0x451];
    unsigned char mCall_type;       // +0x4d1
    unsigned char _pad_4d2[2];
    classOBJ_MODEL *mpCaller;       // +0x4d4
};

struct LOCKON_WORK {
    unsigned char _pad_0[2];
    unsigned char mAttr;            // +0x2
    unsigned char _pad_3;
    classCHARACTER *pChar;          // +0x4
    unsigned char _pad_8[0x18];
    sceVu0FVECTOR mPos;             // +0x20
};

struct LOCKON_WORK_QUE {
    int mEnable;                    // +0x0
    LOCKON_WORK *pLock;             // +0x4
};

class classLOCKON_MAN {
public:
    signed char mQue_num[2];        // +0x0
    signed char mRead_que_no;       // +0x2
    unsigned char _pad_3[5];
    LOCKON_WORK_QUE mQue[2][64];    // +0x8
    void around_char_call(classOBJ_MODEL *pObj, float *null_pos, float rad, int group, int call_type);
};

float Vu0_distance(float *, float *);

void classLOCKON_MAN::around_char_call(classOBJ_MODEL *pObj, float *null_pos, float rad, int group, int call_type)
{
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pLock;
    int cnt;
    classCHARACTER *pOther;
    float dis;

    if (mQue_num[mRead_que_no]) {
        pQue = mQue[mRead_que_no];
        for (cnt = 0; cnt < mQue_num[mRead_que_no]; cnt++, pQue++) {
            if (pQue->mEnable == 0) {
                continue;
            }
            pLock = pQue->pLock;
            if (pLock == 0 || !(pLock->mAttr & 2)) {
                continue;
            }
            pOther = pLock->pChar;
            if (pOther == (classCHARACTER *)pObj || (pOther->mFlag & 8)) {
                continue;
            }
            if (!(group & (1 << pOther->mGroup)) || (pOther->mCondition & ((unsigned long)1 << 32))) {
                continue;
            }
            dis = Vu0_distance(pLock->mPos, null_pos);
            if (rad <= 0.0f || dis < rad) {
                pOther->mCall_type = call_type;
                pOther->mpCaller = pObj;
            }
        }
    }
}

#endif
