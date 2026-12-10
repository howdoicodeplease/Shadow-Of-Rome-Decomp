#ifndef RECOVERED_EMFA_TURN_CK_CPP
#define RECOVERED_EMFA_TURN_CK_CPP

// Recovered from emfa.cpp: emfa_turn_ck at 0x408f40, 156 bytes.
// Turn gate.  With the +0x514 snapshot non-null it calls 0x131c80 with the
// short at pEm+0xb2 and pFree->mc (+0xc), limit 512, and keeps the 16-bit
// result.  Only when that result is non-zero and pFree->m17 (+0x17) has bit
// 1 set does it clear that bit, clear mEmnpc_free[0x16], set the state bytes
// +0x738..+0x73b to {3,0,0,0} and return 1.  The m514 check is a separate
// early return (its zero lands in the top block); the result and flag tests
// form one && chain so their failure shares the bottom `move v0,zero`.
// EMFA_FREE::m17 must be declared explicitly to keep m18 at +0x18.

struct EMFA_FREE {
    int m0;
    int m4;
    int m8;
    short mc;
    short me;
    char pad10[0x14 - 0x10];
    short m14;
    unsigned char m16;
    unsigned char m17;
};

class classEMNPC_EX {
public:
    char pad0[0xb2];
    short mB2;
    char pad1[0x514 - 0xb4];
    unsigned long *m514;
    char pad2[0x738 - 0x518];
    unsigned char m738;
    unsigned char m739;
    unsigned char m73a;
    unsigned char m73b;
    char pad3[0x9a0 - 0x73c];
    unsigned char mEmnpc_free[96];
};

extern "C" int ext_00131c80(int, int, int);

unsigned char emfa_turn_ck(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = (EMFA_FREE *)((char *)pEm + 0x9a0);
    short result;
    if (pEm->m514 == 0)
        return 0;
    result = (short)ext_00131c80(pEm->mB2, pFree->mc, 512);
    if (result != 0 && (pFree->m17 & 2) != 0) {
        pFree->m17 &= 0xfd;
        pEm->mEmnpc_free[0x16] = 0;
        pEm->m738 = 3;
        pEm->m739 = 0;
        pEm->m73a = 0;
        pEm->m73b = 0;
        return 1;
    }
    return 0;
}

#endif
