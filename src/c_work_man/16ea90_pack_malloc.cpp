// Recovered from c_work_man.cpp: pack_malloc at 0x16ea90, 216 bytes.
// group1 clean C

#ifndef RECOVERED_PACK_MALLOC_CPP
#define RECOVERED_PACK_MALLOC_CPP

// Recovered from c_work_man.cpp: classWORK_MAN::pack_malloc at 0x16ea90, 216 bytes.
// Allocates one work group per table row (ended by -1) and initialises it;
// returns the count, negated if any allocation failed.

struct WORK_INIT_TBL {
    signed char mType;             // +0x00
    unsigned char mKind;           // +0x01
    unsigned char mNo;             // +0x02
    unsigned char mNum;            // +0x03
    unsigned char mSub;            // +0x04
    unsigned char m05;             // +0x05
    unsigned char _pad_6[2];
    signed char m08[4];            // +0x08
    unsigned char _pad_c[0x1c - 0xc];
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[5];
    unsigned char m05;             // +0x05
    unsigned char _pad_6[0x18 - 0x6];
    signed char m18[4];            // +0x18
};

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int, unsigned int, unsigned int, unsigned int);
    void work_group_init(classOBJ_MODEL *, WORK_INIT_TBL *);
    int pack_malloc(WORK_INIT_TBL *pTbl);
};

int classWORK_MAN::pack_malloc(WORK_INIT_TBL *pTbl)
{
    classOBJ_MODEL *pObj;
    int num = 0;
    int sign = 1;

    while (pTbl->mType != -1) {
        pObj = malloc(pTbl->mKind, pTbl->mNo, pTbl->mNum, pTbl->mSub);
        if (pObj == 0) {
            sign = -1;
            pTbl++;
        } else {
            num++;
            pObj->m05 = pTbl->m05;
            pObj->m18[0] = pTbl->m08[0];
            pObj->m18[1] = pTbl->m08[1];
            pObj->m18[2] = pTbl->m08[2];
            pObj->m18[3] = pTbl->m08[3];
            work_group_init(pObj, pTbl);
            pTbl++;
        }
    }
    return num * sign;
}

#endif
