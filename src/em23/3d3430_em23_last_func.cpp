// em23_last_func  0x3d3430  (272 bytes)  from em23.cpp
// classEMNPC_CORE::em23_last_func.  Resolves the player work, caches the
// EM23 free block at pEm+0x9a0 in the gp slot at 0x4b1fe4, runs the
// weapon-supply timers when m15 == 1, updates the 20-frame attack timer from
// pPl's condition word, and advances the motion spline by 0x80000.
//
// The slot must be a pointer in .sdata and every access must go through
// DAT_004b1fe4, not a local `pFree`.  The stores through the pointer may alias
// the slot itself, so retail reloads `lw a0,-27276(gp)` after each store; a
// cached local lets MWCC keep one base register and is 40 bytes short.  The
// pointer type of the slot also keeps the base/derived-pointer registers in
// retail's order (see em23_wep_supply_prog).  Built with --gp 0x4b8a70.

extern unsigned char *DAT_004b1fe4 __attribute__((section(".sdata")));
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
    char pad4c9[0x4c9 - 0x220];
    signed char m4c9;
};

void em23_last_func(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl = (classPLAYER *)get_pl_work_adr(DAT_004e69e0, 0, 0);
    DAT_004b1fe4 = (unsigned char *)((char *)pEm + 0x9a0);
    if (pEm->m15 == 1) {
        DAT_004b1fe4[0x1c] = 0;
        if (*(int *)(DAT_004b1fe4 + 0x18) != -1)
            (*(int *)(DAT_004b1fe4 + 0x18))++;
        if (DAT_004b1fe4[0x1d] != 0)
            *(int *)(DAT_004b1fe4 + 0x18) = 0;
        if (pEm->m4c9 == 0)
            DAT_004b1fe4[0x2c] = 0;
    }
    unsigned long cond = pPl->mCondition;
    if ((cond & 0x80000000UL) != 0
        && (cond & 0x200000000UL) == 0) {
        *(short *)(DAT_004b1fe4 + 0x20) = 20;
    }
    else if (*(short *)(DAT_004b1fe4 + 0x20) != 0) {
        (*(short *)(DAT_004b1fe4 + 0x20))--;
    }
    seq_off((void *)pEm->m21c, 0x80000, 0);
}
