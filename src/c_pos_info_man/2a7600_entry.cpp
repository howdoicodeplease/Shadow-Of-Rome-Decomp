// Recovered from c_pos_info_man.cpp: entry at 0x2a7600, 364 bytes.
// inline work_get; block-scoped size locals

#ifndef RECOVERED_ENTRY_CPP
#define RECOVERED_ENTRY_CPP

// classPOS_INFO_MAN::entry at 0x2a7600, 364 bytes.

#ifndef RECOVERED_POS_INFO_ENTRY_CPP
#define RECOVERED_POS_INFO_ENTRY_CPP

struct POS_INFO_MAN_WORK {
    signed char mKind;              // +0x0
    signed char mType;              // +0x1
    signed char mNo;                // +0x2
    signed char mVer;               // +0x3
    POS_INFO_MAN_WORK *mpNext;      // +0x4
    int mNum;                       // +0x8
    void *mpPos_info;               // +0xc
    void *mpAppend_info;            // +0x10
};

struct SET_POS_INFO_FILE_HEAD {
    unsigned char _pad_0[4];
    int mVer;                       // +0x4
    unsigned int mAppend_size;      // +0x8
    unsigned char _pad_c[4];
    int mOffset[2];                 // +0x10
};

struct SET_POS_INFO_HEAD {
    int mNum;                       // +0x0
    unsigned char _pad_4[12];
    unsigned char mData[1];         // +0x10
};

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

class classPOS_INFO_MAN {
public:
    POS_INFO_MAN_WORK *mpPos_info_man_work_tag;
    POS_INFO_MAN_WORK *mpPos_info_man_work_last;
    POS_INFO_MAN_WORK *work_get();
    POS_INFO_MAN_WORK *entry(signed char *pFile, int group, int id, int type);
};

extern classHEAP DAT_004bd6c0;
extern void Clear_mem(unsigned int *, unsigned int *);
extern "C" void FUN_00125ba0(void *, void *, unsigned int);

inline POS_INFO_MAN_WORK *classPOS_INFO_MAN::work_get()
{
    POS_INFO_MAN_WORK *pWork;

    pWork = (POS_INFO_MAN_WORK *)DAT_004bd6c0.malloc(sizeof(POS_INFO_MAN_WORK), 16);
    if (!pWork)
        return 0;
    Clear_mem((unsigned int *)pWork, (unsigned int *)(pWork + 1));
    if (!mpPos_info_man_work_last)
        mpPos_info_man_work_tag = pWork;
    else
        mpPos_info_man_work_last->mpNext = pWork;
    mpPos_info_man_work_last = pWork;
    return pWork;
}

POS_INFO_MAN_WORK *classPOS_INFO_MAN::entry(signed char *pFile, int group, int id, int type)
{
    SET_POS_INFO_FILE_HEAD *pFile_head;
    int *pOffset_adr;
    SET_POS_INFO_HEAD *pPos_info_head;
    signed char *pAppend_info_adr;
    POS_INFO_MAN_WORK *pWork;

    pWork = work_get();
    if (!pWork)
        return 0;
    pFile_head = (SET_POS_INFO_FILE_HEAD *)pFile;
    pWork->mKind = group;
    pWork->mType = id;
    pWork->mNo = type;
    pWork->mVer = pFile_head->mVer;
    pOffset_adr = pFile_head->mOffset;
    pPos_info_head = (SET_POS_INFO_HEAD *)(pFile + pOffset_adr[0]);
    pWork->mNum = pPos_info_head->mNum;
    {
        unsigned int size = pWork->mNum * 32;
        pWork->mpPos_info = DAT_004bd6c0.malloc(size, 16);
        if (pWork->mpPos_info)
            FUN_00125ba0(pWork->mpPos_info, pPos_info_head->mData, size);
    }
    {
        unsigned int size = pFile_head->mAppend_size;
        if (size) {
            pAppend_info_adr = pFile + pOffset_adr[1];
            pWork->mpAppend_info = DAT_004bd6c0.malloc(size, 16);
            if (pWork->mpAppend_info)
                FUN_00125ba0(pWork->mpAppend_info, pAppend_info_adr, size);
        }
    }
    return pWork;
}

#endif

#endif
