/* cms_movie.cpp: current movie frame buffer. */

#include "include/recovered_types.h"

extern "C" unsigned char* Cms_MovieGetFrame(CMS_MOVIE_STREAM* mstr)
{
    return mstr->CmsMoviePictureBuff;
}
