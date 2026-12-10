#ifndef RECOVERED_C_CHAIN_GET_WORK_SIZE_CPP
#define RECOVERED_C_CHAIN_GET_WORK_SIZE_CPP

// Recovered from c_chain.cpp: classCHAIN::get_work_size at 0x328020, 200
// bytes.  It is a static member (no this).  Magic +0x2 must be 5; when the
// +0x5 init flag is clear it relocates the +0xc offset and the +0x10 offset
// array, then each node's +0x20 offset array, adding the header base through
// a (char *)phdr + offset pointer expression so the addu keeps the base in
// a0.  The node pointer is re-derived from phdr->mpNode[i] inside the inner
// loop (forcing the reload retail shows), the +0x5 flag is set, and 0x840 is
// returned; a bad magic returns 0.

struct CHAIN_NODE {
    char pad0[0x3];
    unsigned char m3;
    char pad1[0x20 - 0x4];
    unsigned int mpWork[1];
};

struct CHAIN_HEAD {
    char pad0[0x2];
    unsigned short m2;
    unsigned char m4;
    unsigned char m5;
    char pad1[0xc - 0x6];
    unsigned int mC;
    unsigned int mpNode[1];
};

class classCHAIN {
public:
    static int get_work_size(CHAIN_HEAD *phdr);
};

int classCHAIN::get_work_size(CHAIN_HEAD *phdr)
{
    unsigned int i;
    unsigned int j;

    if (phdr->m2 != 5)
        return 0;
    if (phdr->m5 == 0) {
        phdr->mC = (unsigned int)((char *)phdr + phdr->mC);
        for (i = 0; i < phdr->m4; i++) {
            phdr->mpNode[i] =
                (unsigned int)((char *)phdr + phdr->mpNode[i]);
            for (j = 0;
                 j < ((CHAIN_NODE *)phdr->mpNode[i])->m3; j++) {
                ((CHAIN_NODE *)phdr->mpNode[i])->mpWork[j] =
                    (unsigned int)((char *)phdr +
                                   ((CHAIN_NODE *)phdr->mpNode[i])->mpWork[j]);
            }
        }
        phdr->m5 = 1;
    }
    return 0x840;
}

#endif
