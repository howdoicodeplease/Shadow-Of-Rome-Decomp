// Recovered from c_lockon_man.cpp: target_sight_presearch at 0x175800, 656 bytes.
// small clean C

// classLOCKON_MAN::target_sight_presearch  0x175800  (656 bytes)
// Collects up to limit lock-on candidates that pObj can see: live entries of
// the current queue other than pObj itself, not flagged (attr bit 3) and
// with a non-negative +0x382, closer than sight_rad to null_pos, within
// sight_ang of the facing (sight_dir, or the object's own direction when -1;
// widened to 1024 inside 250 units), within sight_ang_x vertically when that
// is >= 0, and with a clear line to their parts_id joint. Each hit is stored
// with its distance in pList. Returns the number stored.

#ifndef RECOVERED_TARGET_SIGHT_PRESEARCH_CPP
#define RECOVERED_TARGET_SIGHT_PRESEARCH_CPP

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

struct LOCKON_PRESEARCH_WORK {
    float mDis;                         // +0x0
    classOBJ_MODEL *mpModel;            // +0x4
};

class classLOCKON_MAN {
public:
    signed char mQue_entry_num[2];
    signed char mRead_que_no;
    signed char mSystem_cnt;
    signed char mSearch_parts_no;
    signed char reserved[3];
    LOCKON_WORK_QUE mLockon_work_que[2][64];
    int target_sight_presearch(LOCKON_PRESEARCH_WORK *pList, int limit, classOBJ_MODEL *pObj, float *null_pos, float sight_rad, short sight_ang, short sight_ang_x, int parts_id, int sight_dir);
};

int Dir_get_xy(float *, float *, short *, short *);
int Dir_ck(short, short, short);
float Vu0_distance(float *, float *);
int Obstruct_check(classWORK_CORE *pObj, float *pos0, float *pos1, unsigned int attr);

extern EM_RES_INFO **DAT_00432c40[];
extern signed char DAT_004b0ad0[4] __attribute__((section(".sdata")));   // joint byte offset per parts

int classLOCKON_MAN::target_sight_presearch(LOCKON_PRESEARCH_WORK *pList, int limit, classOBJ_MODEL *pObj, float *null_pos, float sight_rad, short sight_ang, short sight_ang_x, int parts_id, int sight_dir)
{
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pLock;
    int cnt;
    int list_num;
    classOBJ_MODEL *pOther;
    short dir2;
    short dir;
    short ck_ang;
    float dis;
    int neck_dir;
    int jnt;

    list_num = 0;
    if (mQue_entry_num[mRead_que_no] == 0)
        return 0;
    neck_dir = sight_dir == -1 ? pObj->mDir_y : sight_dir;
    pQue = mLockon_work_que[mRead_que_no];
    for (cnt = 0; cnt < (signed char)(int)mQue_entry_num[mRead_que_no]; cnt++, pQue++) {
        if (!pQue->pRel_lockon_class)
            continue;
        pLock = pQue->pLockon_work;
        if (!pLock)
            continue;
        pOther = pLock->mpModel;
        if (pOther == pObj)
            continue;
        if (pOther->mAttr & 8)
            continue;
        if (pOther->m382 < 0)
            continue;
        if (limit <= 0)
            continue;
        dis = Vu0_distance(pLock->mPos, null_pos);
        if (!(dis < sight_rad))
            continue;
        Dir_get_xy(null_pos, pLock->mPos, &dir, &dir2);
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
        pList->mDis = dis;
        list_num++;
        pList->mpModel = pOther;
        limit--;
        pList++;
    }
    return list_num;
}

#endif
