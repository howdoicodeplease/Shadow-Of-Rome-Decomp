// Recovered from ctrl29.cpp: ctrl29_hit_check at 0x3d1bb0, 792 bytes.
// DeepSeek rewrite: if (pList) { pV1 = &vec0[1]; do { ... } while ((pList = pList->pNext) != 0); } instead of the for loop

// ctrl29_hit_check  0x3d1bb0  (792 bytes)
#ifndef RECOVERED_CTRL29_HIT_CHECK_CPP
#define RECOVERED_CTRL29_HIT_CHECK_CPP
#include "include/vu0.h"
class classCHARACTER; class classPLAYER; class classWEAPON;
class classOBJ_MODEL { public: unsigned char mAttr; unsigned char mType; unsigned char mNo; unsigned char _pad_3[141]; sceVu0FVECTOR mPos; unsigned char _pad_a0[774]; short mVoice_flag; unsigned char _pad_3a8[168]; unsigned char m450; unsigned char _pad_451[766]; signed char m74f; unsigned char _pad_750[120]; signed char m7c8; };
class classEMNPC_CORE { public: int kill_req(); };
struct WORK_MAN_LIST { WORK_MAN_LIST *pNext; classOBJ_MODEL *pObj; };
class classWORK_MAN { public: WORK_MAN_LIST *mpList[1]; classOBJ_MODEL *malloc(unsigned int, unsigned int, unsigned int, unsigned int); };
struct CTRL29_FREE { sceVu0FMATRIX mtx; float mSize[3]; };
class classCTRL { public: unsigned char _pad_0[24]; unsigned char mFree0; unsigned char _pad_19[871]; classOBJ_MODEL *mpObj; unsigned char _pad_384[32]; CTRL29_FREE *mpFree; unsigned char _pad_3a8[8]; int mFree[32]; };
extern classWORK_MAN DAT_004e69e0;
int Pl_life_set(classPLAYER *, int, int);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
unsigned int Set_SOR_blood(classCHARACTER *, classWEAPON *, unsigned int, float *, unsigned short);

static inline void voice_once(classOBJ_MODEL *pObj, unsigned int id)
{
    short *pFlag = &pObj->mVoice_flag;

    if (!(*pFlag & 0x8000)) {
        se_call_setid_com(id, (unsigned int)pObj, pObj->mType, pObj->mNo, pObj->mPos, 0, 0, 0);
        *pFlag |= 0x8000;
    }
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

void ctrl29_hit_check(classCTRL *pCtrl, int group)
{
    CTRL29_FREE *pFree;
    WORK_MAN_LIST *pList;
    sceVu0FVECTOR vec0;
    sceVu0FMATRIX invmat;
    classEMNPC_CORE *pEm;
    classOBJ_MODEL *pObj;
    float *pV1;

    pFree = pCtrl->mpFree;
    sceVu0InversMatrix(invmat, pFree->mtx);
    pList = DAT_004e69e0.mpList[group];
    if (pList) {
    pV1 = &vec0[1];
    do {
        pObj = pList->pObj;
        if (pObj->mAttr & 8)
            continue;
        sceVu0ApplyMatrix(vec0, invmat, pObj->mPos);
        if (!(ABS(vec0[0]) <= pFree->mSize[0]))
            continue;
        if (!(ABS(*pV1) <= pFree->mSize[1]))
            continue;
        if (!(ABS(vec0[2]) <= pFree->mSize[2]))
            continue;
        switch (pObj->mType) {
        case 0:
            Pl_life_set((classPLAYER *)pObj, -1, -2);
            if (pCtrl->mFree[0] == (int)pObj)
                break;
            pCtrl->mFree[0] = (int)pObj;
            if (pCtrl->mFree0)
                se_call(0xf0c00, (unsigned int)pObj, pObj->mPos, 0, 0, 0);
            voice_once(pObj, 0x100050f);
            Set_SOR_blood((classCHARACTER *)pObj, 0, 4186, 0, 0xffff);
            break;
        case 1:
        case 2:
            if (pCtrl->mFree0 && !pObj->m7c8)
                pObj->m7c8 = 1;
            if (pObj->m74f)
                break;
            if ((unsigned int)(pObj->m450 - 4) <= 1)
                break;
            pEm = (classEMNPC_CORE *)pObj;
            pEm->kill_req();
            if (pCtrl->mFree0)
                se_call(0xf0c00, (unsigned int)pObj, pObj->mPos, 0, 0, 0);
            voice_once(pObj, 0x100090f);
            Set_SOR_blood((classCHARACTER *)pObj, 0, 4186, 0, 0xffff);
            break;
        default:
            pCtrl = (classCTRL *)DAT_004e69e0.malloc(12, 41, 0, 1);
            if (pCtrl)
                pCtrl->mpObj = pObj;
            break;
        }
    } while ((pList = pList->pNext) != 0);
    }
}

#endif
