// Recovered from cpsnd_e.cpp: CpCheckEE_IOPComEnd at 0x148130, 380 bytes.
// __I_nop() delay loops (approved exception)

#ifndef RECOVERED_CPCHECKEE_IOPCOMEND_CPP
#define RECOVERED_CPCHECKEE_IOPCOMEND_CPP

// Recovered from cpsnd_e.c: CpCheckEE_IOPComEnd at 0x148130. Reports
// whether an IOP sound command is still running by reading its busy bit in
// the uncached gEEStat word (bit 0 for 0x100000, bit 1 for 0x110000). Mode
// 0 waits until the bit clears; any other mode returns the bit at once.
// Unknown commands are reported and return -1.
//
// The wait loops are four __I_nop() intrinsic calls each (approved exception
// to the no-asm rule, see CLAUDE.md: one nop per source line, no asm). The
// second loop's gEEStat read is not volatile, so it is hoisted above the nops.
// opt_rebuildconditionals off plus the block-local `r` copy keep retail's
// non-threaded if/else join (`b L2; nop; L1: li s0,1; L2: b exit`): without
// the copy the join jump is threaded straight to the exit, and without the
// pragma the r=0/r=1 diamond collapses to sltu. Byte-exact.

#ifndef RECOVERED_CPSND_E_CP_CHECK_EE_IOP_COM_END_CPP
#define RECOVERED_CPSND_E_CP_CHECK_EE_IOP_COM_END_CPP

extern unsigned int gEEStat;
extern "C" void func_126f60(const char *, ...);
extern unsigned char DAT_0049dc00[];

#define EE_STAT_UNCACHED (*(volatile unsigned int *)((unsigned int)&gEEStat | 0x20000000))
#define EE_STAT_UNCACHED_NV (*(unsigned int *)((unsigned int)&gEEStat | 0x20000000))

extern "C" int CpCheckEE_IOPComEnd(int com, int mode);

#pragma opt_rebuildconditionals off
int CpCheckEE_IOPComEnd(int com, int mode)
{
    int ret = -1;

    switch (com) {
    case 0x100000:
        if (mode == 0) {
            do {
                __I_nop();
                __I_nop();
                __I_nop();
                __I_nop();
                if (!(EE_STAT_UNCACHED & 1)) {
                    ret = 0;
                } else {
                    ret = 1;
                }
            } while (ret);
        } else {
            int r;
            if (!(EE_STAT_UNCACHED & 1)) {
                r = 0;
            } else {
                r = 1;
            }
            ret = r;
        }
        break;
    case 0x110000:
        if (mode == 0) {
            do {
                __I_nop();
                __I_nop();
                __I_nop();
                __I_nop();
                if (!(EE_STAT_UNCACHED_NV & 2)) {
                    ret = 0;
                } else {
                    ret = 1;
                }
            } while (ret);
        } else {
            int r;
            if (!(EE_STAT_UNCACHED & 2)) {
                r = 0;
            } else {
                r = 1;
            }
            ret = r;
        }
        break;
    default:
        func_126f60((const char *)DAT_0049dc00, com & 0xffff0000);
        break;
    }
    return ret;
}
#pragma opt_rebuildconditionals reset

#endif

#endif
