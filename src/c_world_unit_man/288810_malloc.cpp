// Recovered from c_world_unit_man.cpp: malloc at 0x288810, 360 bytes.
// exact; case 0x40 leaves work_size unset as in retail

#ifndef RECOVERED_MALLOC_CPP
#define RECOVERED_MALLOC_CPP

class classHEAP {
public:
    void *malloc(unsigned int, int);
};

class classWORLD_UNIT {
public:
    unsigned char mBe_flag;
    unsigned char mGroup;
    unsigned char mId;
    unsigned char mType;
    unsigned char mKind;
    char pad5;
    short m6;
    char pad8[4];
    int mUnq_id;
    char pad10[4];
    unsigned char m14;
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
};

struct UNIT_NODE {
    UNIT_NODE *pNext;
    classWORLD_UNIT *pUnit;
    char pad8[8];
};

class classWORLD_UNIT_MAN {
public:
    UNIT_NODE *mpHead[16];
    UNIT_NODE *mpTail[16];
    classWORLD_UNIT *malloc(unsigned int group, unsigned int id, unsigned int type, unsigned int kind);
    void work_unq_id_get(classWORLD_UNIT *, int);
};

extern classHEAP DAT_004bd6f0;
extern "C" void *memset(void *, int, unsigned int);

classWORLD_UNIT *classWORLD_UNIT_MAN::malloc(unsigned int group, unsigned int id, unsigned int type, unsigned int kind)
{
    int work_size;
    unsigned char *pWork;
    classWORLD_UNIT *pUnit;

    switch (group) {
    case 0x40:
        break;
    case 0x42:
    case 0x41:
        work_size = 0xda0;
        break;
    case 0x44:
        work_size = 0x90;
        break;
    default:
        return 0;
    }
    pWork = (unsigned char *)DAT_004bd6f0.malloc(work_size + 16, 16);
    if (!pWork)
        return 0;
    memset(pWork, 0, work_size + 16);
    pUnit = (classWORLD_UNIT *)(pWork + 16);
    pUnit->mBe_flag = 0;
    pUnit->m6 = 3;
    pUnit->mGroup = group;
    pUnit->mId = id;
    pUnit->mType = type;
    pUnit->mKind = kind;
    pUnit->m14 = 0;
    pUnit->m15 = 0;
    pUnit->m16 = 0;
    pUnit->m17 = 0;
    pUnit->mUnq_id = -1;
    work_unq_id_get(pUnit, group);
    if (!mpTail[group - 0x40])
        mpHead[group - 0x40] = (UNIT_NODE *)pWork;
    else
        mpTail[group - 0x40]->pNext = (UNIT_NODE *)pWork;
    ((UNIT_NODE *)pWork)->pNext = 0;
    ((UNIT_NODE *)pWork)->pUnit = pUnit;
    mpTail[group - 0x40] = (UNIT_NODE *)pWork;
    return pUnit;
}

#endif
