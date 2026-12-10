// Recovered from c_lockon_man.cpp: lock_char_search_sight at 0x1742b0, 644 bytes.
// big10 clean C

// classLOCKON_MAN::lock_char_search_sight at 0x1742b0 (target_search_sight
// limited to characters whose target belongs to lock_group).

#ifndef RECOVERED_LOCK_CHAR_SEARCH_SIGHT_CPP
#define RECOVERED_LOCK_CHAR_SEARCH_SIGHT_CPP

// Returns the nearest lock-on target inside the sight cone and range with a
// clear line of sight.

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

class classCHARACTER;

class classCHARACTER {
public:
    unsigned char _pad_0[0x450];
    unsigned char mLock_group;          // +0x450
    unsigned char _pad_451[0x514 - 0x451];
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
    classOBJ_MODEL *lock_char_search_sight(classOBJ_MODEL *pObj, float *null_pos, float sight_rad, short sight_ang, short sight_ang_x, int group, int lock_group, int parts_id, int sight_dir);
};

int Dir_get_xy(float *, float *, short *, short *);
int Dir_ck(short, short, short);
float Vu0_distance(float *, float *);
int Obstruct_check(classWORK_CORE *pObj, float *pos0, float *pos1, unsigned int attr);
int target_search_enable_check(classOBJ_MODEL *pObj, int group, LOCKON_WORK_QUE *pQue);

extern EM_RES_INFO **DAT_00432c40[];
extern signed char DAT_004b0ad0[4] __attribute__((section(".sdata")));   // joint byte offset per parts
extern classOBJ_MODEL *DAT_004e6e60;
extern int (*DAT_00458d30[])(classOBJ_MODEL *, unsigned long);

classOBJ_MODEL *classLOCKON_MAN::lock_char_search_sight(classOBJ_MODEL *pObj, float *null_pos, float sight_rad, short sight_ang, short sight_ang_x, int group, int lock_group, int parts_id, int sight_dir)
{
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pLock;
    int cnt;
    classOBJ_MODEL *pTarget;
    classOBJ_MODEL *pOther;
    short dir2;
    short dir;
    short ck_ang;
    float dis;
    float min_dis;
    int neck_dir;
    int jnt;

    pTarget = 0;
    if (mQue_entry_num[mRead_que_no] == 0)
        return 0;
    min_dis = 3.4028235e38f;
    neck_dir = sight_dir == -1 ? pObj->mDir_y : sight_dir;
    pQue = mLockon_work_que[mRead_que_no];
    for (cnt = 0; cnt < (signed char)(int)mQue_entry_num[mRead_que_no]; cnt++, pQue++) {
        if (!target_search_enable_check(pObj, group, pQue))
            continue;
        pLock = pQue->pLockon_work;
        pOther = pLock->mpModel;
        if (!((classCHARACTER *)pOther)->mpTarget || ((classCHARACTER *)pOther)->mpTarget->mLock_group != lock_group)
            continue;
        dis = Vu0_distance(pLock->mPos, null_pos);
        if (!(dis < sight_rad))
            continue;
        Dir_get_xy(pObj->mPos, pLock->mPos, &dir, &dir2);
        ck_ang = sight_ang;
        if (dis < 250.0f)
            ck_ang = 1024;
        if (Dir_ck(neck_dir, dir2, ck_ang))
            continue;
        if (sight_ang_x >= 0 && Dir_ck(0, dir, sight_ang_x))
            continue;
        jnt = parts_id >= 0 ? ((unsigned char *)DAT_00432c40[pOther->mRes_group][pOther->mRes_id])[DAT_004b0ad0[parts_id]] : 0;
        if (Obstruct_check((classWORK_CORE *)pObj, pOther->mpMtx[jnt][3], null_pos, 0x105))
            continue;
        if (min_dis > dis) {
            pTarget = pOther;
            min_dis = dis;
        }
    }
    return pTarget;
}

#endif
