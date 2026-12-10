// emfa_init  0x40a400  (116 B)  from emfa.cpp
// classEMNPC_EX::emfa_init.  Clears the emfa free block at pEm+0x9a0, snapshots
// the global at 0x4e6e60 into pEm+0x514, clears the four emfa state bytes at
// pEm+0x738..0x73b, seeds the 300-frame timer at block+0x14, then tail-calls
// se_call(0x2afa0900, pEm, (float *)(pEm + 0x90), 0, 0, 0).
//
// The block is the DWARF `pFree` local: (EMFA_FREE *)((char *)pEm + 0x9a0).
// The store order matters for the schedule: the +0x18 = 1 store comes first,
// then +0x8/+0xc/+0xe, then the global/state stores, with +0x16 = 0 before the
// four state bytes and +0x16 = 1 afterwards.  The +0x22/+0x23 fields need
// explicit padding; declaring the three tail bytes consecutively loses a byte
// and changes three stores.  Verified byte-exact.

extern int DAT_004e6e60;
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int,
                        signed char, unsigned char);

struct EMFA_FREE {
    int m0;
    int m4;
    int m8;
    short mc;
    short me;
    char pad10[0x14 - 0x10];
    short m14;
    unsigned char m16;
    int m18;
    char pad1c[0x20 - 0x1c];
    unsigned char m20;
    char pad21[0x22 - 0x21];
    unsigned char m22;
    unsigned char m23;
};

class classEMNPC_EX {
public:
    char pad514[0x514];
    int m514;
    char pad738[0x738 - 0x518];
    unsigned char m738;
    unsigned char m739;
    unsigned char m73a;
    unsigned char m73b;
};

void emfa_init(classEMNPC_EX *pEm);

void emfa_init(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = (EMFA_FREE *)((char *)pEm + 0x9a0);
    pFree->m18 = 1;
    pFree->m8 = 0;
    pFree->mc = 0;
    pFree->me = 0;
    pEm->m514 = DAT_004e6e60;
    pFree->m16 = 0;
    pEm->m738 = 0;
    pEm->m739 = 0;
    pEm->m73a = 0;
    pEm->m73b = 0;
    pFree->m16 = 1;
    pFree->m14 = 300;
    pFree->m0 = 0;
    pFree->m4 = 0;
    pFree->m20 = 0;
    pFree->m22 = 0;
    pFree->m23 = 0;
    se_call(0x2afa0900u, (unsigned int)pEm,
            (float *)((char *)pEm + 0x90), 0, 0, 0);
}
