// Recovered from c_mimeseq.cpp: entry_clo at 0x31c720, 200 bytes.
// inline_miner clean C

#ifndef RECOVERED_ENTRY_CLO_CPP
#define RECOVERED_ENTRY_CLO_CPP

// classMIMESEQ_MAN::entry_clo (0x31c720)

class classHEAP {
public:
    void *malloc(unsigned int size, int align);
};

struct MIMESEQ_CLO {
    MIMESEQ_CLO *mpNext;            // +0x00
    void *mpFile_clo;               // +0x04
    unsigned char mGroup;           // +0x08
    unsigned char mId;              // +0x09
    unsigned char mType;            // +0x0a
};

extern classHEAP DAT_004bd6c0;
extern unsigned int DAT_004b1e40 __attribute__((section(".sdata")));
extern MIMESEQ_CLO DAT_00556b00[16];

class classMIMESEQ_MAN {
public:
    unsigned char _pad_0[4];
    MIMESEQ_CLO *mpClo;             // +0x04
    int entry_clo(void *pFile_clo, unsigned char group, unsigned char id, unsigned char type);
};

int classMIMESEQ_MAN::entry_clo(void *pFile_clo, unsigned char group, unsigned char id, unsigned char type)
{
    MIMESEQ_CLO *pInfo;

    pInfo = 0;
    if (group == 0) {
        if (DAT_004b1e40 < 16) {
            pInfo = &DAT_00556b00[DAT_004b1e40++];
        }
    } else {
        pInfo = (MIMESEQ_CLO *)DAT_004bd6c0.malloc(sizeof(MIMESEQ_CLO), 16);
    }
    pInfo->mpFile_clo = pFile_clo;
    pInfo->mGroup = group;
    pInfo->mId = id;
    pInfo->mType = type;
    pInfo->mpNext = mpClo;
    mpClo = pInfo;
    return 0;
}

#endif
