#ifndef RECOVERED_EMFA_OIUCHI_CK_CPP
#define RECOVERED_EMFA_OIUCHI_CK_CPP

// Recovered from emfa.cpp: emfa_oiuchi_ck at 0x408e90, 168 bytes.
// Follow-up-hit gate.  All four guards must pass:
//   - mEmnpc_free[0x16] (pEm+0x9b6) is set
//   - EMFA_FREE::m14 (pEm+0x9b4) is zero
//   - pEm->m514 (+0x514, snapshot of the global at 0x4e6e60) is non-null
//   - bit 3 of the 64-bit word at m514+0x30 is set
// Then the free flag clears, the four state bytes +0x738..+0x73b become
// {31,0,0,0}, and m14 is reloaded from the 32-bit LCG/XOR at 0x4ec270:
//     r = ((x << 1) + (x >> 31) + 1) ^ 0x873ca9e5; x = r;
//     m14 = r % 180 + 240;
// returning 1; otherwise 0.
//
// The guards must be one short-circuit `&&` chain: separate early returns
// make MWCC emit a private match-zero block per guard and grow the function
// to 200 bytes, while the chain funnels every failure into the single
// `move v0,zero` block at the end.  mEmnpc_free is `unsigned char[96]` at
// +0x9a0 (retail uses lbu); the m14 access goes through the EMFA_FREE cast.

extern unsigned int DAT_004ec270;

struct EMFA_FREE {
    int m0;
    int m4;
    int m8;
    short mc;
    short me;
    char pad10[0x14 - 0x10];
    short m14;
    unsigned char m16;
};

class classEMNPC_EX {
public:
    char pad0[0x514];
    unsigned long *m514;
    char pad1[0x738 - 0x518];
    unsigned char m738;
    unsigned char m739;
    unsigned char m73a;
    unsigned char m73b;
    char pad2[0x9a0 - 0x73c];
    unsigned char mEmnpc_free[96];
};

unsigned char emfa_oiuchi_ck(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = (EMFA_FREE *)((char *)pEm + 0x9a0);
    if (pEm->mEmnpc_free[0x16] != 0 && pFree->m14 == 0 &&
        pEm->m514 != 0 &&
        (*(unsigned long *)((char *)pEm->m514 + 0x30) & 8) != 0) {
        pEm->mEmnpc_free[0x16] = 0;
        pEm->m738 = 31;
        pEm->m739 = 0;
        pEm->m73a = 0;
        pEm->m73b = 0;
        unsigned int r = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^
                         0x873ca9e5;
        DAT_004ec270 = r;
        pFree->m14 = (short)(r % 180 + 240);
        return 1;
    }
    return 0;
}

#endif
