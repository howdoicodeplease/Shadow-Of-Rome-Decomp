// Recovered from cms_movie.cpp: CmsADPCMDecSub at 0x30f280, 404 bytes.
// small thread clean C

#ifndef RECOVERED_CMSADPCMDECSUB_CPP
#define RECOVERED_CMSADPCMDECSUB_CPP

// CmsADPCMDecSub  0x30f280  (404 bytes)  from cms_movie.c
// Splits the movie's ADPCM stream data into the left and right channel
// buffers in 32-byte blocks, alternating channels, finishing a block left
// over from the previous call first and restarting both buffers when the
// 2048-byte page is full.

struct CMS_MOVIE_STREAM {
    unsigned char _pad_0[0x13f];
    unsigned char CmsMovieBgmLR;            // +0x13f
    unsigned short CmsMovieBgmPageRest;     // +0x140
    unsigned char CmsMovieBgmBlockRest;     // +0x142
    unsigned char _pad_143[0x148 - 0x143];
    unsigned char *CmsMovieBgmBuffL;        // +0x148
    unsigned char *CmsMovieBgmBuffR;        // +0x14c
};

extern "C" void *memcpy(void *, const void *, unsigned int);

void CmsADPCMDecSub(CMS_MOVIE_STREAM *mstr, unsigned char *sdata, unsigned int size)
{
    unsigned char *buff_r;
    unsigned char *buff_l;
    unsigned int cnt;

    if (size == 0)
        return;
    if ((cnt = mstr->CmsMovieBgmBlockRest) != 0) {
        if (mstr->CmsMovieBgmLR == 0) {
            memcpy(mstr->CmsMovieBgmBuffR, sdata, cnt);
            mstr->CmsMovieBgmBuffR += cnt;
        } else {
            memcpy(mstr->CmsMovieBgmBuffL, sdata, cnt);
            mstr->CmsMovieBgmBuffL += cnt;
        }
        mstr->CmsMovieBgmPageRest -= cnt;
        size -= cnt;
        sdata += cnt;
        mstr->CmsMovieBgmLR ^= 1;
    }
    mstr->CmsMovieBgmBlockRest = 0;
    buff_r = mstr->CmsMovieBgmBuffR;
    buff_l = mstr->CmsMovieBgmBuffL;
    while (size) {
        if (mstr->CmsMovieBgmPageRest == 0) {
            buff_r = buff_l;
            mstr->CmsMovieBgmPageRest = 2048;
            buff_l += 1024;
            mstr->CmsMovieBgmLR = 0;
        }
        cnt = 32;
        if (size < 32) {
            cnt = size;
            mstr->CmsMovieBgmBlockRest = 32 - size;
        }
        if (mstr->CmsMovieBgmLR == 0) {
            memcpy(buff_r, sdata, cnt);
            buff_r += cnt;
        } else {
            memcpy(buff_l, sdata, cnt);
            buff_l += cnt;
        }
        if (cnt == 32)
            mstr->CmsMovieBgmLR ^= 1;
        mstr->CmsMovieBgmPageRest -= cnt;
        size -= cnt;
        sdata += cnt;
    }
    mstr->CmsMovieBgmBuffR = buff_r;
    mstr->CmsMovieBgmBuffL = buff_l;
}

#endif
