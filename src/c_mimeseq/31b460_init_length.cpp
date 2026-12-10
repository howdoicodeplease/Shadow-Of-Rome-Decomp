#ifndef RECOVERED_C_MIMESEQ_INIT_LENGTH_CPP
#define RECOVERED_C_MIMESEQ_INIT_LENGTH_CPP

// Recovered from c_mimeseq.cpp: classMIMESEQ::init_length at 0x31b460,
// 192 bytes.
//
// When mMode (+0x1d) is set, it takes the last eye key-frame length from the
// FCE header's eye table and then the maximum over the mime_num FCE mime
// headers; otherwise it reads the length from the mSeq_no-th 12-byte entry
// after the header's +8 offset.
//
// Two source shapes are byte-exact levers:
//  - the eye lookup must be a `unsigned short` subscript on the
//    `pPointer - 4` base (`((unsigned short *)((char *)pPointer - 4))[k * 2]`);
//    writing it as `*(unsigned short *)(pPointer + k * 4 - 4)` leaves the
//    commutative `addu` operands reversed (`addu v1,a1,v1` instead of
//    `addu v1,v1,a1`) and is one word off;
//  - the else arm must accumulate on a byte pointer, `p = (unsigned char
//    *)mpData; p += *(unsigned int *)(p + 8);`; using pFceHeader directly
//    keeps the intermediate in a1 instead of reusing a3 (two words off).

struct FCE_EYE_HEADER {
    unsigned short keyframe_num;
    unsigned short reserved;
    unsigned int pOffset;
};

struct FCE_MIME_HEADER {
    unsigned short keyframe_num;
    unsigned short reserved;
    unsigned int pOffset;
};

struct FCE_HEADER {
    char pad0[0x4];
    unsigned char mime_num;
    char pad1[0x8 - 0x5];
    unsigned int reserved2;
    unsigned int reserved3;
    FCE_EYE_HEADER eye;
    FCE_MIME_HEADER mime[1];
};

class classMIMESEQ {
public:
    char pad0[0x14];
    FCE_HEADER *mpData;
    char pad1[0x1c - 0x18];
    unsigned char mSeq_no;
    unsigned char mMode;
    char pad2[0x2c - 0x1e];
    unsigned int mTotal_length;

    void init_length();
};

void classMIMESEQ::init_length()
{
    int i;
    unsigned int total_length = 0;
    FCE_HEADER *pFceHeader;
    unsigned int length;
    unsigned char *pPointer;

    if (mMode != 0) {
        pFceHeader = mpData;
        pPointer = (unsigned char *)pFceHeader + pFceHeader->eye.pOffset;
        length = ((unsigned short *)((char *)pPointer - 4))
            [pFceHeader->eye.keyframe_num * 2];
        if (total_length < length)
            total_length = length;
        for (i = 0; i < pFceHeader->mime_num; i++) {
            pPointer = (unsigned char *)pFceHeader +
                       pFceHeader->mime[i].pOffset;
            length = *(unsigned short *)(pPointer +
                                         pFceHeader->mime[i].keyframe_num * 4 -
                                         4);
            if (total_length < length)
                total_length = length;
        }
    }
    else {
        unsigned char *p = (unsigned char *)mpData;
        p += *(unsigned int *)(p + 8);
        total_length = *(unsigned int *)(p + mSeq_no * 12 + 4);
    }
    mTotal_length = total_length;
}

#endif
