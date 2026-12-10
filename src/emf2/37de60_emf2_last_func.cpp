// emf2_last_func  0x37de60  (200 bytes)  from emf2.cpp
// classEMNPC_CORE::emf2_last_func.  Direct sibling of em23_last_func: caches
// the EMNPC free block at pEm+0x9a0 in the .sdata slot at 0x4b1ee8, clears
// the byte at slot+0x1c when m15 == 1, drives the 20-frame timer at slot+0xe
// from pPl's condition word (set to 20 while bit 31 is set and bit 33 clear,
// otherwise count down), and advances the motion spline by 0x80000.
//
// The slot must be a pointer in .sdata and every access goes through the
// global, so retail reloads the slot after the m15 store.  The timer is an
// **unsigned** short: the countdown reloads it with `lhu v0,14(v0)` followed by
// `addiu v0,v0,-1; sh v0,0(v1)`, not the signed `lh`.  Built with
// --gp 0x4b8a70.

extern unsigned char *DAT_004b1ee8 __attribute__((section(".sdata")));
extern unsigned char DAT_004e69e0[];

extern "C" void *get_pl_work_adr(void *, int, float (*)[4]);
extern "C" void seq_off(void *, unsigned int, unsigned int);

class classPLAYER {
public:
    char pad20[0x20];
    unsigned long mCondition;
};

class classEMNPC_CORE {
public:
    char pad15[0x15];
    unsigned char m15;
    char pad21c[0x21c - 0x16];
    unsigned int m21c;
};

void emf2_last_func(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl = (classPLAYER *)get_pl_work_adr(DAT_004e69e0, 0, 0);
    DAT_004b1ee8 = (unsigned char *)((char *)pEm + 0x9a0);
    if (pEm->m15 == 1) {
        DAT_004b1ee8[0x1c] = 0;
    }
    unsigned long cond = pPl->mCondition;
    if ((cond & 0x80000000UL) != 0
        && (cond & 0x200000000UL) == 0) {
        *(unsigned short *)(DAT_004b1ee8 + 0xe) = 20;
    }
    else if (*(unsigned short *)(DAT_004b1ee8 + 0xe) != 0) {
        (*(unsigned short *)(DAT_004b1ee8 + 0xe))--;
    }
    seq_off((void *)pEm->m21c, 0x80000, 0);
}
