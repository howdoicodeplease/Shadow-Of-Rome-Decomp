// Recovered from c_lockon_man.cpp: target_search_indicator at 0x174540, 492 bytes.
// classLOCKON_MAN::target_search_indicator; null_pos declared sceVu0FVECTOR for its 16-byte stack home; clean C, no pragmas

// classLOCKON_MAN::target_search_indicator  0x174540  (492 bytes)
// Among the entries of the current lockon queue that pObj may target and
// that pass the check_type test, finds the character nearest to null_pos
// that stands inside the given indicator area (optionally one numbered
// sub-area). pl_mode skips the player (1) or also its partners (2).

#ifndef RECOVERED_TARGET_SEARCH_INDICATOR_CPP
#define RECOVERED_TARGET_SEARCH_INDICATOR_CPP

class classOBJ_MODEL;
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
class classWORK_CORE;
struct EM_RES_INFO;

class classCHARACTER {
public:
    unsigned char _pad_0[0x514];
    classCHARACTER *mpTarget;           // +0x514
};

class classENEMY_PLOT {
public:
    int indicate_area_check(float *pos, int area);
    int indicate_area_check(float *pos, int area, int no);
};

class LOCKON_WORK {
public:
    unsigned char _pad_0[2];
    unsigned char mFlag;                // +0x2
    unsigned char _pad_3;
    classCHARACTER *mpModel;            // +0x4
    unsigned char _pad_8[0x20 - 0x8];
    float mPos[4];                      // +0x20
};

class LOCKON_WORK_QUE {
public:
    void *pRel_lockon_class;
    LOCKON_WORK *pLockon_work;
};

class classLOCKON_MAN {
public:
    signed char mQue_entry_num[2];
    signed char mRead_que_no;
    signed char mSystem_cnt;
    signed char mSearch_parts_no;
    signed char reserved[3];
    LOCKON_WORK_QUE mLockon_work_que[2][64];
    classOBJ_MODEL *target_search_indicator(classOBJ_MODEL *pObj, sceVu0FVECTOR null_pos, int area, int no, int group, int,
                                           int check_type, unsigned long check_param, int pl_mode);
};

float Vu0_distance(float *, float *);
int target_search_enable_check(classOBJ_MODEL *pObj, int group, LOCKON_WORK_QUE *pQue);
extern classENEMY_PLOT DAT_00556a10;
extern classCHARACTER *DAT_004e6e60;
extern int (*DAT_00458d30[])(classCHARACTER *, unsigned long);   // target check functions

classOBJ_MODEL *classLOCKON_MAN::target_search_indicator(classOBJ_MODEL *pObj, sceVu0FVECTOR null_pos, int area, int no, int group, int,
                                                        int check_type, unsigned long check_param, int pl_mode)
{
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pLock;
    int cnt;
    int flag;
    classCHARACTER *pTarget;
    classCHARACTER *pOther;
    float dis;
    float min_dis;

    pTarget = 0;
    if (mQue_entry_num[mRead_que_no] == 0)
        return 0;
    pQue = mLockon_work_que[mRead_que_no];
    min_dis = 3.4028235e38f;
    for (cnt = 0; cnt < (signed char)(int)mQue_entry_num[mRead_que_no]; cnt++, pQue++) {
        if (target_search_enable_check(pObj, group, pQue)) {
            pLock = pQue->pLockon_work;
            pOther = pLock->mpModel;
            if (pl_mode) {
                if (pOther == DAT_004e6e60)
                    continue;
                if (pOther->mpTarget == DAT_004e6e60 && pl_mode == 2)
                    continue;
            }
            if (DAT_00458d30[check_type](pOther, check_param)) {
                flag = 0;
                if (no == -1) {
                    if (DAT_00556a10.indicate_area_check(pLock->mPos, area))
                        flag = 1;
                } else {
                    if (DAT_00556a10.indicate_area_check(pLock->mPos, area, no))
                        flag = 1;
                }
                if (flag) {
                    dis = Vu0_distance(pLock->mPos, null_pos);
                    if (min_dis > dis) {
                        pTarget = pOther;
                        min_dis = dis;
                    }
                }
            }
        }
    }
    return (classOBJ_MODEL *)pTarget;
}

#endif
