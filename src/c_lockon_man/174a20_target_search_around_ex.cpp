// Recovered from c_lockon_man.cpp: target_search_around_ex at 0x174a20, 588 bytes.
// small clean C

// classLOCKON_MAN::target_search_around_ex  0x174a20  (588 bytes)
// target_search_around with two extra filters: mode 1 skips the player and
// mode 2 also skips anything locked on the player, and each candidate must
// pass the check function check_no of DAT_00458d30 with attr. Returns the
// character nearest to null_pos, or 0.

#ifndef RECOVERED_TARGET_SEARCH_AROUND_EX_CPP
#define RECOVERED_TARGET_SEARCH_AROUND_EX_CPP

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
    unsigned char _pad_e4[0x514 - 0xe4];
    classCHARACTER *mpTarget;           // +0x514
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
    classOBJ_MODEL *target_search_around_ex(classOBJ_MODEL *pObj, float *null_pos, float sight_rad, int group, int obstruct, int parts, int check_no, unsigned long attr, int mode);
};

float Vu0_distance(float *, float *);
int target_search_enable_check(classOBJ_MODEL *pObj, int group, LOCKON_WORK_QUE *pQue);
int Obstruct_check(classWORK_CORE *pObj, float *pos0, float *pos1, unsigned int attr);

extern EM_RES_INFO **DAT_00432c40[];
extern classCHARACTER *DAT_004e6e60;
extern int (*DAT_00458d30[])(classCHARACTER *, unsigned long);
extern signed char DAT_004b0ad0[4] __attribute__((section(".sdata")));   // joint byte offset per parts

classOBJ_MODEL *classLOCKON_MAN::target_search_around_ex(classOBJ_MODEL *pObj, float *null_pos, float sight_rad, int group, int obstruct, int parts, int check_no, unsigned long attr, int mode)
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
            if (mode) {
                if (pOther == DAT_004e6e60)
                    continue;
                if (pOther->mpTarget == DAT_004e6e60 && mode == 2)
                    continue;
            }
            if (!DAT_00458d30[check_no](pOther, attr))
                continue;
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
