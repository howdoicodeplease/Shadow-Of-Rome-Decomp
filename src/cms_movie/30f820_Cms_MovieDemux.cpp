// Recovered from cms_movie.cpp: Cms_MovieDemux at 0x30f820, 460 bytes.
// the callee at 0x10da80 is sceMpegDemuxPssRing: CmsStrBuffAdr and CmsStrBuffSize are also passed as arguments 4 and 5 (a3, t0)

// Cms_MovieDemux at 0x30f820, 460 bytes. Recovered from cms_movie.c.
// The call at 0x10da80 takes five arguments (data pointer plus ring buffer
// start and size), so it is sceMpegDemuxPssRing.
// Demultiplexes size bytes of the current half of the double-buffered
// stream. Returns -1 when that half is empty, not ready or already
// consumed, 1 when the stream is ending, otherwise the demuxed byte count.
// A short read ends the stream; a full half hands over to the other half.

#ifndef RECOVERED_CMS_MOVIEDEMUX_CPP
#define RECOVERED_CMS_MOVIEDEMUX_CPP

struct sceMpeg {
    unsigned char _pad_0[0x5c];
};

struct CMS_MOVIE_STREAM {
    unsigned char _pad_0[0xa];
    unsigned short CmsStrStatus;            // +0xa
    unsigned char _pad_c[0x12 - 0xc];
    unsigned char CmsStrLoadPermission[2];           // +0x12
    unsigned char _pad_14[0x18 - 0x14];
    unsigned char *CmsStrBuffAdr;              // +0x18
    unsigned char _pad_1c[0x20 - 0x1c];
    unsigned int CmsStrBuffSize;               // +0x20
    unsigned char _pad_24[0x88 - 0x24];
    sceMpeg CmsMovieMpeg;                   // +0x88
    unsigned char _pad_e4[0x108 - 0xe4];
    unsigned char CmsMovieDMABuffFull;              // +0x108
    unsigned char CmsMovieDemuxBuffNo;                // +0x109
    unsigned char CmsMovieDemuxPermission[2];          // +0x10a
    unsigned int CmsMovieDemuxCnt[2];                      // +0x10c
    unsigned int CmsMovieDemuxReqSize[2];                   // +0x114
};

extern "C" int sceMpegDemuxPssRing(sceMpeg *, unsigned char *, int, unsigned char *, unsigned int);

int Cms_MovieDemux(CMS_MOVIE_STREAM *mstr, int size)
{
    int cnt;
    int ret = -1;

    if (mstr->CmsMovieDemuxReqSize[mstr->CmsMovieDemuxBuffNo] == 0)
        return ret;
    if (!mstr->CmsMovieDemuxPermission[mstr->CmsMovieDemuxBuffNo])
        return ret;
    if (mstr->CmsMovieDMABuffFull & (1 << mstr->CmsMovieDemuxBuffNo))
        return ret;
    mstr->CmsMovieDemuxReqSize[mstr->CmsMovieDemuxBuffNo] -= size;
    if (mstr->CmsStrStatus & 0x18)
        return 1;
    if (size > 0) {
        ret = cnt = sceMpegDemuxPssRing(&mstr->CmsMovieMpeg, mstr->CmsStrBuffAdr + mstr->CmsMovieDemuxCnt[mstr->CmsMovieDemuxBuffNo] + mstr->CmsMovieDemuxBuffNo * mstr->CmsStrBuffSize / 2, size, mstr->CmsStrBuffAdr, mstr->CmsStrBuffSize);
        if (cnt < size) {
            mstr->CmsStrStatus |= 8;
            mstr->CmsMovieDemuxCnt[mstr->CmsMovieDemuxBuffNo] = 0;
            mstr->CmsMovieDemuxPermission[mstr->CmsMovieDemuxBuffNo] = 0;
            mstr->CmsMovieDMABuffFull |= (unsigned char)(1 << mstr->CmsMovieDemuxBuffNo);
            mstr->CmsMovieDemuxBuffNo ^= 1;
        } else {
            if ((mstr->CmsMovieDemuxCnt[mstr->CmsMovieDemuxBuffNo] += cnt) >= mstr->CmsStrBuffSize / 2) {
                mstr->CmsStrLoadPermission[mstr->CmsMovieDemuxBuffNo] = 1;
                mstr->CmsMovieDemuxCnt[mstr->CmsMovieDemuxBuffNo] = 0;
                mstr->CmsMovieDemuxPermission[mstr->CmsMovieDemuxBuffNo] = 0;
                mstr->CmsMovieDMABuffFull |= (unsigned char)(1 << mstr->CmsMovieDemuxBuffNo);
                mstr->CmsMovieDemuxBuffNo ^= 1;
            }
        }
    }
    return ret;
}

#endif
