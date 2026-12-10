// Recovered from c_effect_common.cpp: mass_packet_malloc at 0x1f9560, 904 bytes.
// classEFFECT mass packet buffer; sibling of packet_malloc 0x1f98f0

// classEFFECT::mass_packet_malloc  0x1f9560  (904 bytes)
// Like packet_malloc, for mass particles: Num is rounded up to a multiple
// of 16, every packet is entry type 23 with one primitive, and after the
// packets comes a table of 32 texture rectangles taken from sequence
// Seq_no of the effect's data (stopping early at an end or empty entry).

#ifndef RECOVERED_MASS_PACKET_MALLOC_CPP
#define RECOVERED_MASS_PACKET_MALLOC_CPP

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

struct EFC_PCKT_HEAD {
    unsigned char mType;            // +0x0
    unsigned char mPnum;            // +0x1
    unsigned short mNum;            // +0x2
    unsigned short mSize;           // +0x4
    unsigned char mSeq_no;          // +0x6
    unsigned char mFlag;            // +0x7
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

struct PARTICLE_UV {
    unsigned short mU0;
    unsigned short mV0;
    unsigned short mU1;
    unsigned short mV1;
};

struct EFC_SEQ {
    unsigned short mPat_no;
    unsigned char mTime;
    unsigned char mFlag;
};

struct EFC_PAT {
    int m0;
    unsigned short mU;
    unsigned short mV;
    short mW;
    short mH;
};

class classEFFECT {
public:
    unsigned char _pad_0[0x18];
    int *mpData;                    // +0x18
    unsigned char _pad_1c[0x38 - 0x1c];
    EFC_PCKT_HEAD *mpPckt;          // +0x38
    unsigned char _pad_3c[0x4e - 0x3c];
    unsigned char mEntry_type;      // +0x4e
    unsigned int mass_packet_malloc(unsigned char Type, unsigned short Num, unsigned int Size,
                                    unsigned char Seq_no, unsigned char Rot_flag, unsigned char Ot_flag);
};

extern classHEAP DAT_004bd6c0;
extern "C" void *memset(void *, int, unsigned int);

unsigned int classEFFECT::mass_packet_malloc(unsigned char Type, unsigned short Num, unsigned int Size,
                                             unsigned char Seq_no, unsigned char Rot_flag, unsigned char Ot_flag)
{
    unsigned int psize;
    unsigned int bsize;
    int ctr;
    int num;
    classEFC_PCKT_SYS *pSys;
    unsigned char *pBuff;
    EFC_PCKT_HEAD *pHead;
    PARTICLE_UV *pUv;
    EFC_SEQ *pSeq;
    EFC_PAT *pPat;

    switch (Type) {
    case 4:
        psize = 64;
        break;
    case 5:
        psize = 80;
        break;
    case 6:
        psize = 48;
        break;
    case 7:
        psize = Size;
        break;
    default:
        return 0;
    }
    Num = (Num + 15) & 0xfff0;
    bsize = psize * Num + 272;
    if ((mpPckt = (EFC_PCKT_HEAD *)DAT_004bd6c0.malloc(bsize, 16)) == 0)
        return 0;
    memset(mpPckt, 0, bsize);
    mEntry_type = 23;
    pHead = mpPckt;
    pHead->mType = Type;
    pHead->mPnum = 1;
    pHead->mNum = Num;
    pHead->mSize = psize;
    pHead->mEnd = -1;
    pHead->mTop = -1;
    pHead->mUse_num = 0;
    num = (int)Num - 1;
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
    pUv = (PARTICLE_UV *)((unsigned char *)mpPckt + (psize * Num + 16));
    pSeq = (EFC_SEQ *)(mpData + mpData[Seq_no + 2]);
    pHead->mSeq_no = Seq_no;
    pHead->mFlag = 0;
    if (Rot_flag)
        pHead->mFlag |= 1;
    if (Ot_flag)
        pHead->mFlag |= 2;
    for (ctr = 0; ctr < 32;) {
        if ((pSeq->mFlag & 0x10) || pSeq->mTime == 0) {
            ctr = 32;
        } else {
            pPat = (EFC_PAT *)(mpData + mpData[1]) + pSeq->mPat_no;
            pUv->mU0 = pPat->mU;
            pUv->mV0 = pPat->mV;
            pUv->mU1 = pPat->mU + pPat->mW;
            pUv->mV1 = pPat->mV + pPat->mH;
            pUv++;
            pSeq++;
            ctr++;
        }
    }
    return 1;
}

#endif
