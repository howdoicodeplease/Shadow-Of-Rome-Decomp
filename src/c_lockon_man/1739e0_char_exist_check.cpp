// Recovered from c_lockon_man.cpp: char_exist_check at 0x1739e0, 160 bytes.
// group1 clean C

#ifndef RECOVERED_CHAR_EXIST_CHECK_CPP
#define RECOVERED_CHAR_EXIST_CHECK_CPP

// Recovered from c_lockon_man.cpp: char_exist_check at 0x1739e0, 160 bytes.
// Returns the model of the first lock-on entry in the current read queue
// whose work is active (flag 2) and whose model is in the given group.

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x450];
    unsigned char mGroup;               // +0x450
};

class LOCKON_WORK {
public:
    unsigned char _pad_0[2];
    unsigned char mFlag;                // +0x2
    unsigned char _pad_3;
    classOBJ_MODEL *mpModel;            // +0x4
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
    classOBJ_MODEL *char_exist_check(int group);
};

classOBJ_MODEL *classLOCKON_MAN::char_exist_check(int group)
{
    signed char num = mQue_entry_num[mRead_que_no];
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pWork;
    int i;

    if (num == 0) {
        return 0;
    }
    pQue = mLockon_work_que[mRead_que_no];
    for (i = 0; i < (int)(signed char)num; i++, pQue++) {
        if (pQue->pRel_lockon_class != 0 && (pWork = pQue->pLockon_work) != 0 &&
            (pWork->mFlag & 2) && pWork->mpModel->mGroup == group) {
            return pWork->mpModel;
        }
    }
    return 0;
}

#endif
