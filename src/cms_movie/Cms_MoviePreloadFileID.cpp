#ifndef RECOVERED_CMS_MOVIE_CMS_MOVIEPRELOADFILEID_CPP
#define RECOVERED_CMS_MOVIE_CMS_MOVIEPRELOADFILEID_CPP

#include "include/recovered_types.h"

// Recovered from cms_movie.c: Cms_MoviePreloadFileID at 0x30fe00, 24 bytes, linkage Cms_MoviePreloadFileID__FP16CMS_MOVIE_STREAMiUc, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sb 16; sw 36; sb 12; sh 10) ending in jr ra.
// Member names come from the DWARF record for CMS_MOVIE_STREAM,
// resolved through its base-class chain.

void Cms_MoviePreloadFileID(CMS_MOVIE_STREAM* p0, int p1, unsigned char p2)
{
    p0->CmsStrImageBank = p2;
    p0->CmsStrFileID = p1;
    p0->CmsStrRno0 = 1;
    p0->CmsStrStatus = 1;
}

#endif
