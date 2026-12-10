// Recovered from c_effect_common.cpp: seq_pat_no_calc at 0x1f9410, 336 bytes.
// inline_miner clean C

#ifndef RECOVERED_SEQ_PAT_NO_CALC_CPP
#define RECOVERED_SEQ_PAT_NO_CALC_CPP

struct EFD_PAT {
    unsigned char _pad_0[2];
    unsigned char mTime;          // +0x2
    unsigned char mFlag;          // +0x3
};

struct EFD_HEAD {
    unsigned char _pad_0[8];
    int mSeq_ofs[1];              // +0x8
};

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[0x11];
    unsigned char mTime;          // +0x11
    unsigned char _pad_12[2];
    EFD_PAT *mpPat;               // +0x14
};

class classEFFECT {
public:
    unsigned char _pad_0[0x18];
    EFD_HEAD *mpEfd;              // +0x18
    EFD_PAT *mpPat;               // +0x1c
    unsigned char _pad_20[0x2a - 0x20];
    unsigned char mTime;          // +0x2a
    void seq_pat_no_calc(unsigned char Seq_range_min, unsigned char Seq_range_max, unsigned char Pat_range_min, unsigned char Pat_range_max, unsigned int Rand0, unsigned int Rand1, EFC_PCKT_POLYGON *pPckt);
};

static inline int pat_num_get(EFD_PAT *pPat)
{
    int num;

    num = 0;
    while (pPat->mTime != 0 && (pPat->mFlag & 0x10) == 0) {
        pPat++;
        num++;
    }
    return num;
}

// Start of one sequence's patterns. As an inline the first lookup keeps its own
// load of mSeq_ofs[seq], so the two tails below reload it as retail does.
static inline EFD_PAT *seq_top(EFD_HEAD *pEfd, unsigned char seq)
{
    return (EFD_PAT *)((int *)pEfd + pEfd->mSeq_ofs[seq]);
}

void classEFFECT::seq_pat_no_calc(unsigned char Seq_range_min, unsigned char Seq_range_max, unsigned char Pat_range_min, unsigned char Pat_range_max, unsigned int Rand0, unsigned int Rand1, EFC_PCKT_POLYGON *pPckt)
{
    unsigned char seq_no;
    unsigned char pat_no;

    if (Seq_range_min == Seq_range_max) {
        seq_no = Seq_range_min;
    } else {
        seq_no = Seq_range_min + Rand0 % (Seq_range_max - Seq_range_min + 1);
    }
    pat_no = pat_num_get(seq_top(mpEfd, seq_no));
    if (Pat_range_max >= pat_no - 1) {
        Pat_range_max = pat_no - 1;
        if (Pat_range_min >= Pat_range_max) {
            Pat_range_min = Pat_range_max;
        }
    }
    if (Pat_range_min == Pat_range_max) {
        pat_no = Pat_range_min;
    } else {
        pat_no = Pat_range_min + Rand1 % (Pat_range_max - Pat_range_min + 1);
    }
    if (pPckt) {
        pPckt->mpPat = (EFD_PAT *)((int *)mpEfd + (pat_no + mpEfd->mSeq_ofs[seq_no]));
        pPckt->mTime = pPckt->mpPat->mTime;
    } else {
        mpPat = (EFD_PAT *)((int *)mpEfd + (pat_no + mpEfd->mSeq_ofs[seq_no]));
        mTime = mpPat->mTime;
    }
}

#endif
