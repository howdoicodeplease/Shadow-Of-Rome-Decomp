// Recovered from c_lockon_man.cpp: target_check_sight at 0x173c50, 624 bytes.
// small clean C

// classLOCKON_MAN::target_check_sight  0x173c50  (624 bytes)
// Checks whether pObj can see pTarget: the target must be in the current
// lock-on queue as a live entry, not hidden by stealth, closer than
// sight_rad, within sight_ang of the facing (sight_dir, or the object's own
// direction when -1; widened to 1024 inside 250 units) and, when
// sight_ang_x >= 0, within sight_ang_x vertically. With oc_flag the line
// from null_pos to the target's parts_id joint must also be unobstructed.

#ifndef RECOVERED_TARGET_CHECK_SIGHT_CPP
#define RECOVERED_TARGET_CHECK_SIGHT_CPP

class classWORK_CORE;
struct EM_RES_INFO;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;           // +0x8
    unsigned char mRes_id;              // +0x9
    unsigned char _pad_a[0x90 - 0xa];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                       // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];               // +0xe0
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

class classLOCKON_MAN {
public:
    signed char mQue_entry_num[2];
    signed char mRead_que_no;
    signed char mSystem_cnt;
    signed char mSearch_parts_no;
    signed char reserved[3];
    LOCKON_WORK_QUE mLockon_work_que[2][64];
    int target_check_sight(classOBJ_MODEL *pObj, float *null_pos, classOBJ_MODEL *pTarget, float sight_rad, short sight_ang, short sight_ang_x, int oc_flag, int parts_id, int sight_dir);
};

extern "C" {
int Pl_stealth_check(classOBJ_MODEL *);
int Dir_get_xy(float *, float *, short *, short *);
int Dir_ck(short, short, short);
}
float Vu0_distance(float *, float *);
int Obstruct_check(classWORK_CORE *pObj, float *pos0, float *pos1, unsigned int attr);

extern EM_RES_INFO **DAT_00432c40[];
extern signed char DAT_004b0ad0[4] __attribute__((section(".sdata")));   // joint byte offset per parts

int classLOCKON_MAN::target_check_sight(classOBJ_MODEL *pObj, float *null_pos, classOBJ_MODEL *pTarget, float sight_rad, short sight_ang, short sight_ang_x, int oc_flag, int parts_id, int sight_dir)
{
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pLock;
    LOCKON_WORK *pTarget_lock;
    int cnt;
    short dir2;
    short dir;
    short ck_ang;
    float dis;
    int neck_dir;
    int jnt;

    if (mQue_entry_num[mRead_que_no] == 0)
        return 0;
    neck_dir = sight_dir == -1 ? pObj->mDir_y : sight_dir;
    pTarget_lock = 0;
    pQue = mLockon_work_que[mRead_que_no];
    for (cnt = 0; cnt < (signed char)(int)mQue_entry_num[mRead_que_no]; cnt++, pQue++) {
        if (pQue->pRel_lockon_class) {
            pLock = pQue->pLockon_work;
            if (pLock && (pLock->mFlag & 2) && pLock->mpModel == pTarget) {
                pTarget_lock = pLock;
                break;
            }
        }
    }
    if (!pTarget_lock)
        return 0;
    if (Pl_stealth_check(pTarget))
        return 0;
    dis = Vu0_distance(pTarget_lock->mPos, null_pos);
    if (dis < sight_rad) {
        Dir_get_xy(pObj->mPos, pLock->mPos, &dir, &dir2);
        ck_ang = sight_ang;
        if (dis < 250.0f)
            ck_ang = 1024;
        if (!Dir_ck(neck_dir, dir2, ck_ang)) {
            if (sight_ang_x < 0 || !Dir_ck(0, dir, sight_ang_x)) {
                if (oc_flag) {
                    jnt = parts_id >= 0 ? ((unsigned char *)DAT_00432c40[pTarget->mRes_group][pTarget->mRes_id])[DAT_004b0ad0[parts_id]] : 0;
                    if (Obstruct_check((classWORK_CORE *)pObj, pTarget->mpMtx[jnt][3], null_pos, 0x105))
                        goto end;
                }
                return 1;
            }
        }
    }
end:
    return 0;
}

#endif
