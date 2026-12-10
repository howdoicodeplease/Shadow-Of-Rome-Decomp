#ifndef RECOVERED_CMS_EE_CMS_DATALOADFNAME_CPP
#define RECOVERED_CMS_EE_CMS_DATALOADFNAME_CPP

#include "include/recovered_types.h"

// Recovered from cms_ee.c: Cms_DataLoadFname at 0x27e0f0, 76 bytes, return void.
// String variant of Cms_DataLoadFileID: stores the buffer pointer and copies
// the file name into CmsStrFilename (offset 0x28).

extern "C" char *strcpy(char *dst, const char *src);

extern "C" void Cms_DataLoadFname(CMS_BGM_STREAM* p0, unsigned short* adrs, char* string)
{
    p0->CmsStrRno0 = 1;
    p0->CmsStrRno1 = 0;
    p0->CmsStrBuffAdr = adrs;
    p0->CmsStrFileID = -1;
    strcpy(p0->CmsStrFilename, string);
    p0->CmsStrStatus = 1;
}

#endif
