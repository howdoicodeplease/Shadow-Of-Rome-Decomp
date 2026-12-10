#ifndef RECOVERED_CMS_EE_CMS_DVDMAIN0_CPP
#define RECOVERED_CMS_EE_CMS_DVDMAIN0_CPP

// Recovered from cms_ee.c: Cms_DvdMain0 at 0x281000, 144 bytes.  Takes the
// 0x524668 lock, retries the 9-argument 0x112c28 call up to five times
// (stopping on a zero result):
//   0x112c28(&DAT_00526960, 0x40000, 0, 0, 0, &DAT_005248c0, 96, 0, 0)
// releases the lock and marks DAT_00524667.  The 9th argument lands on the
// stack (`sd zero,0(sp)` in the jal delay); buffer arguments must be symbols
// so MWCC emits retail's lui/addiu pairs.

extern void *DAT_00524668;
extern unsigned char DAT_00524667;
extern unsigned char DAT_00526960[];
extern unsigned char DAT_005248c0[];

extern "C" void ext_0010ed20(void *);
extern "C" void ext_0010ed00(void *);
extern "C" int ext_00112c28(void *, unsigned int, int, void *, int, void *,
                            int, int, int);

void Cms_DvdMain0()
{
    ext_0010ed20(DAT_00524668);
    for (int i = 0; i < 5; i++) {
        if (ext_00112c28(DAT_00526960, 0x40000, 0, 0, 0, DAT_005248c0,
                         96, 0, 0) == 0)
            break;
    }
    ext_0010ed00(DAT_00524668);
    DAT_00524667 = 1;
}

#endif
