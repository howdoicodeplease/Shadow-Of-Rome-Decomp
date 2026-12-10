#ifndef RECOVERED_CMS_MOVIE_CMS_MOVIEPLAY_CPP
#define RECOVERED_CMS_MOVIE_CMS_MOVIEPLAY_CPP

#include "include/recovered_types.h"

// Recovered from cms_movie.c: Cms_MoviePlay at 0x30fde0, 16 bytes, linkage Cms_MoviePlay__FP16CMS_MOVIE_STREAM, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sh 10) ending in jr ra.
// Member names come from the DWARF record for CMS_MOVIE_STREAM,
// resolved through its base-class chain.

void Cms_MoviePlay(CMS_MOVIE_STREAM* p0)
{
    p0->CmsStrStatus = ((unsigned int)(p0->CmsStrStatus) | 4);
}

#endif
