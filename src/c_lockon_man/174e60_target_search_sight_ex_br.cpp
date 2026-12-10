// Recovered from c_lockon_man.cpp: target_search_sight_ex_br at 0x174e60, 876 bytes.
// small clean C

// classLOCKON_MAN::target_search_sight_ex_br at 0x174e60, 876 bytes.

#ifndef RECOVERED_TARGET_SEARCH_SIGHT_EX_BR_CPP
#define RECOVERED_TARGET_SEARCH_SIGHT_EX_BR_CPP

class classWORK_CORE;
struct EM_RES_INFO;

class classOBJ_MODEL {
public:
    unsigned char mAttr;                // +0x0
    unsigned char _pad_1[7];
    unsigned char mRes_group;           // +0x8
    unsigned char mRes_id;              // +0x9
    unsigned char _pad_a[0x90 - 0xa];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                       // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];               // +0xe0
    unsigned char _pad_e4[0x382 - 0xe4];
    short m382;                         // +0x382
};

class LOCKON_WORK {
public:
    unsigned char _pad_0[2];
    unsigned char mFlag;                // +0x2
    unsigned char _pad_3;
    classOBJ_MODEL *mpModel;            // +0x4
    unsigned char _pad_8[0x20 - 0x8];
    float mPos[4];                      // +0x20
};

class LOCKON_WORK_QUE {
public:
    void *pRel_lockon_class;
    LOCKON_WORK *pLockon_work;
};

class classCHARACTER : public classOBJ_MODEL {
public:
    unsigned char _pad_384[0x514 - 0x384];
    classCHARACTER *mpTarget;           // +0x514
};

class classLOCKON_MAN {
public:
    signed char mQue_entry_num[2];
    signed char mRead_que_no;
    signed char mSystem_cnt;
    signed char mSearch_parts_no;
    signed char reserved[3];
    LOCKON_WORK_QUE mLockon_work_que[2][64];
    classOBJ_MODEL *target_search_sight_ex_br(classOBJ_MODEL *pObj, float *null_pos, float sight_rad, short sight_ang, short sight_ang_x, int group, int parts_id, int search_opt, unsigned long search_arg, int sight_dir, int pl_ex_flag);
};

int Dir_get_xy(float *, float *, short *, short *);
int Dir_ck(short, short, short);
float Vu0_distance(float *, float *);
int Obstruct_check(classWORK_CORE *pObj, float *pos0, float *pos1, unsigned int attr);
int target_search_enable_check(classOBJ_MODEL *pObj, int group, LOCKON_WORK_QUE *pQue);

extern EM_RES_INFO **DAT_00432c40[];
extern signed char DAT_004b0ad0[4] __attribute__((section(".sdata")));   // joint byte offset per parts
extern classCHARACTER *DAT_004e6e60;
extern int (*DAT_00458d30[])(classOBJ_MODEL *, unsigned long);

classOBJ_MODEL *classLOCKON_MAN::target_search_sight_ex_br(classOBJ_MODEL *pObj, float *null_pos, float sight_rad, short sight_ang, short sight_ang_x, int group, int parts_id, int search_opt, unsigned long search_arg, int sight_dir, int pl_ex_flag)
{
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pLock;
    int cnt;
    classCHARACTER *pTarget_1st;
    classCHARACTER *pTarget_2nd;
    classCHARACTER *pTarget_3rd;
    classCHARACTER *pOther;
    short dir;
    short dir2;
    short ck_ang;
    float dis;
    float min_dis_1st;
    float min_dis_2nd;
    float min_dis_3rd;
    int neck_dir;
    int jnt;

    pTarget_1st = 0;
    pTarget_2nd = 0;
    pTarget_3rd = 0;
    if (mQue_entry_num[mRead_que_no] == 0)
        return 0;
    min_dis_1st = min_dis_2nd = min_dis_3rd = 3.4028235e38f;
    neck_dir = sight_dir == -1 ? pObj->mDir_y : sight_dir;
    pQue = mLockon_work_que[mRead_que_no];
    for (cnt = 0; cnt < (signed char)(int)mQue_entry_num[mRead_que_no]; cnt++, pQue++) {
        if (!target_search_enable_check(pObj, group, pQue))
            continue;
        pLock = pQue->pLockon_work;
        pOther = (classCHARACTER *)pLock->mpModel;
        if (!DAT_00458d30[search_opt](pOther, search_arg))
            continue;
        if (pl_ex_flag) {
            if (pOther == DAT_004e6e60)
                continue;
            if (pOther->mpTarget == DAT_004e6e60 && pl_ex_flag == 2)
                continue;
        }
        dis = Vu0_distance(pLock->mPos, null_pos);
        if (!(dis < sight_rad))
            continue;
        Dir_get_xy(pObj->mPos, pLock->mPos, &dir2, &dir);
        ck_ang = sight_ang;
        if (dis < 250.0f)
            ck_ang = 1024;
        if (Dir_ck(neck_dir, dir, ck_ang))
            continue;
        if (sight_ang_x >= 0 && Dir_ck(0, dir2, sight_ang_x))
            continue;
        jnt = parts_id >= 0 ? ((unsigned char *)DAT_00432c40[pOther->mRes_group][pOther->mRes_id])[DAT_004b0ad0[parts_id]] : 0;
        if (Obstruct_check((classWORK_CORE *)pObj, pOther->mpMtx[jnt][3], null_pos, 0x105))
            continue;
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
    if (pTarget_1st)
        return (classOBJ_MODEL *)pTarget_1st;
    pTarget_2nd = pTarget_2nd ? pTarget_2nd : pTarget_3rd;
    return (classOBJ_MODEL *)pTarget_2nd;
}

#endif
