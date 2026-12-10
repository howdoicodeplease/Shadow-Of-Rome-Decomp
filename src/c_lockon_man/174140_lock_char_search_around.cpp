// Recovered from c_lockon_man.cpp: lock_char_search_around at 0x174140, 368 bytes.
// small thread clean C; 6th int param unused (retail linkage)

#ifndef RECOVERED_LOCK_CHAR_SEARCH_AROUND_CPP
#define RECOVERED_LOCK_CHAR_SEARCH_AROUND_CPP

// classLOCKON_MAN::lock_char_search_around  0x174140  (368 bytes)
// from c_lockon_man.cpp.  Among the entries of the current lockon queue
// that pObj may target, finds the character whose own target belongs to
// lock_group and that is nearest to null_pos (within sight_rad when
// sight_rad is positive).  Returns it, or 0.

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x450];
    unsigned char mGroup;               // +0x450
};

class classCHARACTER : public classOBJ_MODEL {
public:
    unsigned char _pad_451[0x514 - 0x451];
    classOBJ_MODEL *mpTarget;           // +0x514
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
    classOBJ_MODEL *lock_char_search_around(classOBJ_MODEL *pObj, float *null_pos, float sight_rad, int group, int lock_group, int);
};

float Vu0_distance(float *, float *);
int target_search_enable_check(classOBJ_MODEL *pObj, int group, LOCKON_WORK_QUE *pQue);

classOBJ_MODEL *classLOCKON_MAN::lock_char_search_around(classOBJ_MODEL *pObj, float *null_pos, float sight_rad, int group, int lock_group, int)
{
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pLock;
    int cnt;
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
            if (pOther->mpTarget && pOther->mpTarget->mGroup == lock_group) {
                dis = Vu0_distance(pLock->mPos, null_pos);
                if ((sight_rad <= 0.0f || dis < sight_rad) && min_dis > dis) {
                    pTarget = pOther;
                    min_dis = dis;
                }
            }
        }
    }
    return pTarget;
}

#endif
