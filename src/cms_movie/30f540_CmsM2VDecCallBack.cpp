#ifndef RECOVERED_CMS_MOVIE_CMSM2VDECCALLBACK_CPP
#define RECOVERED_CMS_MOVIE_CMSM2VDECCALLBACK_CPP

// Recovered from cms_movie.c: CmsM2VDecCallBack at 0x30f540, 136 bytes.
//
// Copies the demuxed MPEG payload to the DMA buffer at
// (CmsMovieDMABuff + CmsMovieDMANext + CmsMovieDMAReqSize[DemuxBuffNo]) with
// the top four address bits replaced by 0x2000_0000, then advances that
// request-size slot by the copied length and returns 1.
//
// The address sum must be written as pointer arithmetic on
// CmsMovieDMABuff (an `unsigned char *`).  The integer spelling
// `(unsigned int)Buff + Next + ReqSize[...]` lets MWCC keep the second term
// as the sum destination and is two words off (`addu v1,a0,v1` where retail
// has `addu a0,a0,v1`, plus the following load target); the pointer form makes
// the buffer the primary operand and reproduces retail exactly.

class sceMpeg;

struct sceMpegCbDataStr {
    int type;
    unsigned char *header;
    unsigned char *data;
    unsigned int len;
    long pts;
    long dts;
};

union sceMpegCbData {
    sceMpegCbDataStr str;
};

struct CMS_MOVIE_STREAM {
    char pad0[0xf0];
    unsigned char *CmsMovieDMABuff;
    int CmsMovieDMABuffSize;
    int CmsMovieDMAReqSize[2];
    unsigned int CmsMovieDMANext;
    unsigned char CmsMovieDMAFlag;
    unsigned char CmsMovieDMASendBufNo;
    unsigned char CmsMovieDMAPermission[2];
    unsigned char CmsMovieDMABuffFull;
    unsigned char CmsMovieDemuxBuffNo;
};

extern "C" void *memcpy(void *, const void *, unsigned int);

int CmsM2VDecCallBack(sceMpeg *pMpeg, sceMpegCbData *pData, void *data)
{
    CMS_MOVIE_STREAM *mstr = (CMS_MOVIE_STREAM *)data;
    unsigned int addr = (unsigned int)(mstr->CmsMovieDMABuff
        + mstr->CmsMovieDMANext
        + mstr->CmsMovieDMAReqSize[mstr->CmsMovieDemuxBuffNo]);
    unsigned char *dst =
        (unsigned char *)((addr & 0x0fffffff) | 0x20000000);
    memcpy(dst, pData->str.data, pData->str.len);
    mstr->CmsMovieDMAReqSize[mstr->CmsMovieDemuxBuffNo] += pData->str.len;
    return 1;
}

#endif
