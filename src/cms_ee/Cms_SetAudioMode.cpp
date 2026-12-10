#ifndef RECOVERED_CMS_EE_CMS_SETAUDIOMODE_CPP
#define RECOVERED_CMS_EE_CMS_SETAUDIOMODE_CPP

#include "include/recovered_types.h"

// Recovered from cms_ee.c: Cms_SetAudioMode at 0x27e140, 8 bytes, linkage Cms_SetAudioMode__FP14CMS_BGM_STREAMUs, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sh 218) ending in jr ra.
// Member names come from the DWARF record for CMS_BGM_STREAM,
// resolved through its base-class chain.

void Cms_SetAudioMode(CMS_BGM_STREAM* p0, unsigned short p1)
{
    p0->CmsBgmAudio = p1;
}

#endif
