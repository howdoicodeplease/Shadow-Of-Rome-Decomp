#ifndef RECOVERED_CMS_TEXT_CMS_SET_BGM_VOLUME_CPP
#define RECOVERED_CMS_TEXT_CMS_SET_BGM_VOLUME_CPP

// Recovered from cms_text.cpp: Cms_SetBgmVolume at 0x27da90, 140 bytes.
// Stores the volume at 0x5246ba, takes the 0x524668 lock, retries the
// 9-argument 0x112c28 call up to five times (stopping on a zero result):
//   0x112c28(&DAT_00526960, 0x50000, 0, &DAT_00524670, 76, 0, 0, 0, 0)
// then releases the lock.  The two buffer addresses must be passed as
// symbols so MWCC emits retail's lui/addiu pairs; the 9th argument lands on
// the stack (`sd zero,0(sp)` in the jal delay).

extern unsigned short DAT_005246ba;
extern void *DAT_00524668;
extern unsigned char DAT_00526960[];
extern unsigned char DAT_00524670[];

extern "C" void ext_0010ed20(void *);
extern "C" void ext_0010ed00(void *);
extern "C" int ext_00112c28(void *, unsigned int, int, void *, int, int,
                            int, int, int);

void Cms_SetBgmVolume(unsigned short vol)
{
    DAT_005246ba = vol;
    ext_0010ed20(DAT_00524668);
    for (int i = 0; i < 5; i++) {
        if (ext_00112c28(DAT_00526960, 0x50000, 0, DAT_00524670, 76,
                         0, 0, 0, 0) == 0)
            break;
    }
    ext_0010ed00(DAT_00524668);
}

#endif
