// auto_delay_entry  0x226dc0  (120 bytes)  from c_snddrv.cpp
// classSNDDRV::auto_delay_entry.  Scans the four 16-byte slots at this+0x2f90
// for a free one (first word zero), then fills it from the VCH manager and the
// arguments, copies the two per-type bytes from the gp-relative table at
// 0x4b0d58 and returns.  If all four slots are busy the function just returns.
//
// Two shape details matter.  The table entry must be exactly 8 bytes (the
// gp-relative bytes at +0 and +4), otherwise MWCC folds a 9*a3 stride.  And the
// loop must pre-test slot 0, increment both the counter and the slot pointer and
// only then test the bound: `while (slot->m0 != 0) { i++; slot++; if (i >= 4)
// return; }` with an unsigned counter gives retail's sltiu and the slot
// increment in the branch delay.  Needs --gp 0x4b8a70 and
// --defsym DAT_004b0d58=0x4b0d58.

class VCH_MANAGER {
public:
    char pad10[0x10];
    int m10;
    int m14;
};

struct SNDDRV_DELAY {
    int m0;
    int m4;
    int m8;
    unsigned char mc;
    unsigned char md;
    unsigned char me;
    unsigned char mf;
};

struct DELAY_TBL {
    unsigned char a;
    char pad[3];
    signed char b;
    char pad2[3];
};

extern DELAY_TBL DAT_004b0d58[] __attribute__((section(".sdata")));

class classSNDDRV {
public:
    char pad2f90[0x2f90];
    SNDDRV_DELAY m2f90[4];
    void auto_delay_entry(VCH_MANAGER *mgr, unsigned int a2,
                          unsigned int a3);
};

void classSNDDRV::auto_delay_entry(VCH_MANAGER *mgr, unsigned int a2,
                                   unsigned int a3)
{
    SNDDRV_DELAY *slot = m2f90;
    unsigned int i = 0;
    while (slot->m0 != 0) {
        i++;
        slot++;
        if (i >= 4) {
            return;
        }
    }
    slot->m0 = mgr->m10;
    slot->m4 = mgr->m14;
    slot->m8 = a2;
    slot->mc = a3;
    slot->md = 0;
    slot->me = DAT_004b0d58[a3].a;
    slot->mf = DAT_004b0d58[a3].b;
}
