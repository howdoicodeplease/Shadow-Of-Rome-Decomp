#ifndef RECOVERED_CMS_MOVIE_CMS_MOVIEPLAYCHECK_CPP
#define RECOVERED_CMS_MOVIE_CMS_MOVIEPLAYCHECK_CPP

#include "include/recovered_types.h"

// Recovered from cms_movie.c: Cms_MoviePlayCheck at 0x30fd60, 8 bytes, linkage Cms_MoviePlayCheck__FP16CMS_MOVIE_STREAM, return int.
//
// Retail code: 0 store(s) through the object or
// a derived base () ending in jr ra.
// Member names come from the DWARF record for CMS_MOVIE_STREAM,
// resolved through its base-class chain.

int Cms_MoviePlayCheck(CMS_MOVIE_STREAM* p0)
{
    return (unsigned int)(p0->CmsStrStatus);
}

#endif
