#ifndef RECOVERED_CMS_MOVIE_CMS_MOVIEPRELOADENDCHECK_CPP
#define RECOVERED_CMS_MOVIE_CMS_MOVIEPRELOADENDCHECK_CPP

#include "include/recovered_types.h"

// Recovered from cms_movie.c: Cms_MoviePreloadEndCheck at 0x30fdf0, 12 bytes, linkage Cms_MoviePreloadEndCheck__FP16CMS_MOVIE_STREAM, return int.
//
// Retail code: 0 store(s) through the object or
// a derived base () ending in jr ra.
// Member names come from the DWARF record for CMS_MOVIE_STREAM,
// resolved through its base-class chain.

int Cms_MoviePreloadEndCheck(CMS_MOVIE_STREAM* p0)
{
    return (*(unsigned char*)&p0->CmsStrStatus & 2);
}

#endif
