#ifndef RECOVERED_CMS_EE_CMS_DATALOADFILEID_CPP
#define RECOVERED_CMS_EE_CMS_DATALOADFILEID_CPP

#include "include/recovered_types.h"

// Recovered from cms_ee.c: Cms_DataLoadFileID at 0x27e0d0, 32 bytes, linkage Cms_DataLoadFileID__FP14CMS_BGM_STREAMPUciUc, return void.
//
// Retail code: 6 store(s) through the object or
// a derived base (sb 12; sb 13; sw 24; sb 16; sw 36; sh 10) ending in jr ra.
// Member names come from the DWARF record for CMS_BGM_STREAM,
// resolved through its base-class chain.

void Cms_DataLoadFileID(CMS_BGM_STREAM* p0, unsigned char* p1, int p2, unsigned char p3)
{
    p0->CmsStrRno0 = 1;
    p0->CmsStrRno1 = 0;
    p0->CmsStrBuffAdr = (unsigned short*)p1;
    p0->CmsStrImageBank = p3;
    p0->CmsStrFileID = p2;
    p0->CmsStrStatus = 1;
}

#endif
