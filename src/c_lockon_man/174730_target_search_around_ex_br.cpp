// Recovered from c_lockon_man.cpp: target_search_around_ex_br at 0x174730, 748 bytes.
// small clean C

// classLOCKON_MAN::target_search_around_ex_br  0x174730  (748 bytes)
// target_search_around_ex with a preference order: among the characters
// near null_pos that pass the group check, the check function search_opt
// of DAT_00458d30 with search_arg and the player filter (pl_ex_flag 1 skips
// the player, 2 also anything locked on the player), closer than sight_rad
// (any distance when sight_rad <= 0) and, with obs_flag, in clear view of
// their parts_id joint, it returns the nearest one targeting pObj, else
// the nearest one targeting nobody (not the player), else with mode 1 the
// nearest of all, or 0.

#ifndef RECOVERED_TARGET_SEARCH_AROUND_EX_BR_CPP
#define RECOVERED_TARGET_SEARCH_AROUND_EX_BR_CPP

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
    classOBJ_MODEL *target_search_around_ex_br(classOBJ_MODEL *pObj, float *null_pos, float sight_rad, int group, int obs_flag, int parts_id, int search_opt, unsigned long search_arg, int pl_ex_flag);
};

float Vu0_distance(float *, float *);
int target_search_enable_check(classOBJ_MODEL *pObj, int group, LOCKON_WORK_QUE *pQue);
int Obstruct_check(classWORK_CORE *pObj, float *pos0, float *pos1, unsigned int attr);

extern EM_RES_INFO **DAT_00432c40[];
extern classCHARACTER *DAT_004e6e60;
extern int (*DAT_00458d30[])(classCHARACTER *, unsigned long);
extern signed char DAT_004b0ad0[4] __attribute__((section(".sdata")));   // joint byte offset per parts

classOBJ_MODEL *classLOCKON_MAN::target_search_around_ex_br(classOBJ_MODEL *pObj, float *null_pos, float sight_rad, int group, int obs_flag, int parts_id, int search_opt, unsigned long search_arg, int pl_ex_flag)
{
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pLock;
    int cnt;
    int flag;
    classCHARACTER *pTarget_1st;
    classCHARACTER *pTarget_2nd;
    classCHARACTER *pTarget_3rd;
    classCHARACTER *pOther;
    float dis;
    float min_dis_1st;
    float min_dis_2nd;
    float min_dis_3rd;
    int jnt;

    pTarget_1st = 0;
    pTarget_2nd = 0;
    pTarget_3rd = 0;
    if (mQue_entry_num[mRead_que_no] == 0)
        return 0;
    pQue = mLockon_work_que[mRead_que_no];
    min_dis_1st = min_dis_2nd = min_dis_3rd = 3.4028235e38f;
    for (cnt = 0; cnt < (signed char)(int)mQue_entry_num[mRead_que_no]; cnt++, pQue++) {
        if (target_search_enable_check(pObj, group, pQue)) {
            pLock = pQue->pLockon_work;
            pOther = pLock->mpModel;
            if (pl_ex_flag) {
                if (pOther == DAT_004e6e60)
                    continue;
                if (pOther->mpTarget == DAT_004e6e60 && pl_ex_flag == 2)
                    continue;
            }
            if (!DAT_00458d30[search_opt](pOther, search_arg))
                continue;
            dis = Vu0_distance(pLock->mPos, null_pos);
            if (sight_rad <= 0.0f || dis < sight_rad) {
                flag = 0;
                if (obs_flag) {
                    jnt = parts_id >= 0 ? ((unsigned char *)DAT_00432c40[pOther->mRes_group][pOther->mRes_id])[DAT_004b0ad0[parts_id]] : 0;
                    flag = Obstruct_check((classWORK_CORE *)pObj, pOther->mpMtx[jnt][3], null_pos, 0x105);
                }
                if (!flag) {
                    if (pOther->mpTarget == (classCHARACTER *)pObj && min_dis_1st > dis) {
                        pTarget_1st = pOther;
                        min_dis_1st = dis;
                    }
                    if (!pOther->mpTarget && pOther != DAT_004e6e60 && min_dis_2nd > dis) {
                        pTarget_2nd = pOther;
                        min_dis_2nd = dis;
                    }
                    if (pl_ex_flag == 1 && min_dis_3rd > dis) {
                        pTarget_3rd = pOther;
                        min_dis_3rd = dis;
                    }
                }
            }
        }
    }
    if (pTarget_1st)
        return (classOBJ_MODEL *)pTarget_1st;
    pTarget_2nd = pTarget_2nd ? pTarget_2nd : pTarget_3rd;
    return (classOBJ_MODEL *)pTarget_2nd;
}

#endif
