// Recovered from c_lockon.cpp: init at 0x173760, 632 bytes.
// classLOCKON::init: exact with 3.0b50 (unrolled clear rebases pointer)

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// classLOCKON::init (0x173760): allocates work_num lock-on slots for a
// model and clears each one. Returns the slot array, or 0 if the heap is
// full.

class classOBJ_MODEL;

class classHEAP {
public:
    void *malloc(unsigned int, int);
};

class LOCKON_WORK {
public:
    unsigned char be_flag;
    signed char work_no;
    unsigned char attr;
    unsigned char prio;
    classOBJ_MODEL *pParent;
    float ((*pMat)[4])[4];
    float (*pPos)[4];
    float lockon_pos[4];
    float lockon_pos_em[4];
    float rad;
    unsigned char init_attr;
    unsigned char reserved1[11];
};

class classLOCKON {
public:
    signed char mWork_num;
    LOCKON_WORK *mpWork_adr;
    classOBJ_MODEL *mpParent;

    LOCKON_WORK *init(classOBJ_MODEL *, int);
};

extern classHEAP DAT_004bd6c0;

LOCKON_WORK *classLOCKON::init(classOBJ_MODEL *pParent, int work_num)
{
    LOCKON_WORK *pWk;
    int i;

    mWork_num = work_num;
    mpParent = pParent;
    mpWork_adr = (LOCKON_WORK *)DAT_004bd6c0.malloc(work_num * sizeof(LOCKON_WORK), 16);
    pWk = mpWork_adr;
    if (pWk == 0) {
        mWork_num = 0;
        return 0;
    }
    for (i = 0; i < work_num; i++, pWk++) {
        pWk->be_flag = 0;
        pWk->work_no = i;
        pWk->init_attr = 0;
        pWk->attr = 0;
        pWk->prio = 0;
        pWk->pParent = pParent;
        pWk->pMat = 0;
        pWk->pPos = 0;
        pWk->lockon_pos[0] = 0;
        pWk->lockon_pos[1] = 0;
        pWk->lockon_pos[2] = 0;
    }
    return mpWork_adr;
}

#endif
