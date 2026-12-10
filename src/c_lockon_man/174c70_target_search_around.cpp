// Recovered from c_lockon_man.cpp: target_search_around at 0x174c70, 484 bytes.
// lockon nearest target with optional obstruct check; gp 0x4b8a70, DAT_004b0ad0 parts->joint offsets

// classLOCKON_MAN::target_search_around  0x174c70  (484 bytes)
// Among the entries of the current lockon queue that pObj may target, finds
// the character nearest to null_pos (within sight_rad when it is positive),
// optionally skipping ones whose parts joint is hidden behind an obstacle.
// Returns it, or 0.

#ifndef RECOVERED_TARGET_SEARCH_AROUND_CPP
#define RECOVERED_TARGET_SEARCH_AROUND_CPP

class classOBJ_MODEL;
class classWORK_CORE;
struct EM_RES_INFO;

class classCHARACTER {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;           // +0x8
    unsigned char mRes_id;              // +0x9
    unsigned char _pad_a[0xe0 - 0xa];
    float (*mpMtx)[4][4];               // +0xe0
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
    classOBJ_MODEL *target_search_around(classOBJ_MODEL *pObj, float *null_pos, float sight_rad, int group, int obstruct, int parts);
};

float Vu0_distance(float *, float *);
int target_search_enable_check(classOBJ_MODEL *pObj, int group, LOCKON_WORK_QUE *pQue);
int Obstruct_check(classWORK_CORE *pObj, float *pos0, float *pos1, unsigned int attr);

extern EM_RES_INFO **DAT_00432c40[];
extern signed char DAT_004b0ad0[4] __attribute__((section(".sdata")));   // joint byte offset per parts

classOBJ_MODEL *classLOCKON_MAN::target_search_around(classOBJ_MODEL *pObj, float *null_pos, float sight_rad, int group, int obstruct, int parts)
{
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pLock;
    int cnt;
    int flag;
    classCHARACTER *pTarget;
    classCHARACTER *pOther;
    float dis;
    float min_dis;
    int jnt;

    pTarget = 0;
    if (mQue_entry_num[mRead_que_no] == 0)
        return 0;
    pQue = mLockon_work_que[mRead_que_no];
    min_dis = 3.4028235e38f;
    for (cnt = 0; cnt < (signed char)(int)mQue_entry_num[mRead_que_no]; cnt++, pQue++) {
        if (target_search_enable_check(pObj, group, pQue)) {
            pLock = pQue->pLockon_work;
            pOther = pLock->mpModel;
            dis = Vu0_distance(pLock->mPos, null_pos);
            if (sight_rad <= 0.0f || dis < sight_rad) {
                flag = 0;
                if (obstruct) {
                    jnt = parts >= 0 ? ((unsigned char *)DAT_00432c40[pOther->mRes_group][pOther->mRes_id])[DAT_004b0ad0[parts]] : 0;
                    flag = Obstruct_check((classWORK_CORE *)pObj, pOther->mpMtx[jnt][3], null_pos, 0x105);
                }
                if (!flag && min_dis > dis) {
                    pTarget = pOther;
                    min_dis = dis;
                }
            }
        }
    }
    return (classOBJ_MODEL *)pTarget;
}

#endif
