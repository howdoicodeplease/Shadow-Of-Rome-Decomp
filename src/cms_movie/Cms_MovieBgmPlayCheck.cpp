#ifndef RECOVERED_CMS_MOVIE_CMS_MOVIEBGMPLAYCHECK_CPP
#define RECOVERED_CMS_MOVIE_CMS_MOVIEBGMPLAYCHECK_CPP

#include "include/recovered_types.h"

extern "C" unsigned char _data_5248c0[];

// Recovered from cms_movie.c: Cms_MovieBgmPlayCheck at 0x30fd30, 48 bytes, linkage Cms_MovieBgmPlayCheck__FP16CMS_MOVIE_STREAM, return int.
//
// Retail code: 0 store(s) through the object or
// a derived base () ending in jr ra.
// Member names come from the DWARF record for CMS_MOVIE_STREAM,
// resolved through its base-class chain.

int Cms_MovieBgmPlayCheck(CMS_MOVIE_STREAM* p0)
{
    return (0 - ((unsigned int)(*(unsigned int*)((char *)(_data_5248c0 + (p0->CmsStrId * 12)) + 0) ^ 1) < 1));
}

#endif
