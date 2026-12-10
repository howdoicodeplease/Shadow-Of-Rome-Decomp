// em31_last_func  0x3a2900  (320 B)  from em31.cpp
// classEMNPC free-block timer update, sibling of emf2_last_func.  Caches the
// EMNPC free block at pEm+0x9a0 in the gp-relative .sdata slot, clears the
// byte at slot+0x4c when m15 == 1, drives the slot+0x49 byte from pPl's
// condition word (20 while bit 31 is set and bit 33 clear, otherwise count
// down), decrements the slot+0x42 signed-short and slot+0x46 / slot+0x4a
// unsigned-short timers, clears the dword at slot+0x20 when slot+0x45 is
// zero, and advances the motion spline by 0x80000.
//
// The slot is at 0x4b1f4c (gp-27428), **not** the 0x4b1ee8 used by
// emf2_last_func; the rest of the prologue and the two callees are shared.
// Every access goes through the global pointer so MWCC reloads it after each
// store, matching retail.  Built with --gp 0x4b8a70.  Verified byte-exact.

extern unsigned char *DAT_004b1f4c __attribute__((section(".sdata")));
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

void em31_last_func(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl = (classPLAYER *)get_pl_work_adr(DAT_004e69e0, 0, 0);
    DAT_004b1f4c = (unsigned char *)((char *)pEm + 0x9a0);
    if (pEm->m15 == 1) {
        DAT_004b1f4c[0x4c] = 0;
    }
    unsigned long cond = pPl->mCondition;
    if ((cond & 0x80000000UL) != 0
        && (cond & 0x200000000UL) == 0) {
        DAT_004b1f4c[0x49] = 20;
    }
    else if (DAT_004b1f4c[0x49] != 0) {
        DAT_004b1f4c[0x49]--;
    }
    if (*(short *)(DAT_004b1f4c + 0x42) != 0)
        (*(short *)(DAT_004b1f4c + 0x42))--;
    if (*(unsigned short *)(DAT_004b1f4c + 0x46) != 0)
        (*(unsigned short *)(DAT_004b1f4c + 0x46))--;
    if (DAT_004b1f4c[0x45] == 0)
        *(unsigned int *)(DAT_004b1f4c + 0x20) = 0;
    if (*(unsigned short *)(DAT_004b1f4c + 0x4a) != 0)
        (*(unsigned short *)(DAT_004b1f4c + 0x4a))--;
    seq_off((void *)pEm->m21c, 0x80000, 0);
}
