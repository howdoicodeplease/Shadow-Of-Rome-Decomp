// Recovered from c_effect_common.cpp: packet_malloc at 0x1f98f0, 688 bytes.
// small clean C

// classEFFECT::packet_malloc  0x1f98f0  (688 bytes)
// Allocates an effect's packet buffer: a 16-byte header followed by Num
// packets whose size, vertex count and entry type depend on Type (type 7
// takes its size from Size). The packets are cleared and chained into a
// doubly linked list by index (-1 at both ends). Returns 1, or 0 for an
// unknown type or when the allocation fails.

#ifndef RECOVERED_PACKET_MALLOC_CPP
#define RECOVERED_PACKET_MALLOC_CPP

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

struct EFC_PCKT_HEAD {
    unsigned char mType;            // +0x0
    unsigned char mPnum;            // +0x1
    unsigned short mNum;            // +0x2
    unsigned short mSize;           // +0x4
    unsigned char _pad_6[2];
    short mTop;                     // +0x8
    short mEnd;                     // +0xa
    unsigned short mUse_num;        // +0xc
    unsigned short mFree_end;       // +0xe
};

class classEFC_PCKT_SYS {
public:
    short mPrev;                    // +0x0
    short mNext;                    // +0x2
    short mNo;                      // +0x4
};

class classEFFECT {
public:
    unsigned char _pad_0[0x38];
    EFC_PCKT_HEAD *mpPckt;          // +0x38
    unsigned char _pad_3c[0x4e - 0x3c];
    unsigned char mEntry_type;      // +0x4e
    unsigned int packet_malloc(unsigned char Type, unsigned short Num, unsigned int Size);
};

extern classHEAP DAT_004bd6c0;
extern "C" void *memset(void *, int, unsigned int);

unsigned int classEFFECT::packet_malloc(unsigned char Type, unsigned short Num, unsigned int Size)
{
    unsigned int psize;
    unsigned int bsize;
    unsigned int etype;
    unsigned int pnum;
    int ctr;
    int num;
    classEFC_PCKT_SYS *pSys;
    unsigned char *pBuff;
    EFC_PCKT_HEAD *pHead;

    switch (Type) {
    case 0:
        psize = 64;
        etype = 8;
        pnum = 2;
        break;
    case 1:
        psize = 80;
        etype = 9;
        pnum = 3;
        break;
    case 2:
        psize = 112;
        etype = 10;
        pnum = 5;
        break;
    case 3:
        psize = 176;
        etype = 17;
        pnum = 9;
        break;
    case 4:
        psize = 64;
        etype = 11;
        pnum = 1;
        break;
    case 5:
        psize = 80;
        etype = 11;
        pnum = 1;
        break;
    case 6:
        psize = 48;
        etype = 11;
        pnum = 1;
        break;
    case 7:
        psize = Size;
        etype = 11;
        pnum = 1;
        break;
    default:
        return 0;
    }
    bsize = psize * (int)Num + 16;
    if ((mpPckt = (EFC_PCKT_HEAD *)DAT_004bd6c0.malloc(bsize, 16)) == 0)
        return 0;
    memset(mpPckt, 0, bsize);
    mEntry_type = etype;
    pHead = mpPckt;
    num = Num - 1;
    pHead->mType = Type;
    pHead->mPnum = pnum;
    pHead->mNum = Num;
    pHead->mSize = psize;
    pHead->mEnd = -1;
    pHead->mTop = -1;
    pHead->mUse_num = 0;
    pHead->mFree_end = num;
    pBuff = (unsigned char *)mpPckt + 16;
    pSys = (classEFC_PCKT_SYS *)pBuff;
    pSys->mPrev = -1;
    pSys->mNext = 1;
    pSys->mNo = 0;
    pBuff += psize;
    for (ctr = 1; ctr < num; ctr++) {
        pSys = (classEFC_PCKT_SYS *)pBuff;
        pSys->mPrev = ctr - 1;
        pSys->mNext = ctr + 1;
        pSys->mNo = ctr;
        pBuff += psize;
    }
    pSys = (classEFC_PCKT_SYS *)pBuff;
    pSys->mPrev = num - 1;
    pSys->mNext = -1;
    pSys->mNo = num;
    return 1;
}

#endif
