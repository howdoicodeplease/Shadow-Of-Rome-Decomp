#ifndef RECOVERED_CMS_MOVIE_CMSMPEGNODATA_CPP
#define RECOVERED_CMS_MOVIE_CMSMPEGNODATA_CPP

// Recovered from cms_movie.c: CmsMpegNodata at 0x30ede0, 168 bytes.
// Clears the DMA flag byte (+0x104) and, while the +0x108 buff-full bit
// for the +0x105 send buffer is clear, locks 0x524658, calls Cms_DvdMain,
// unlocks and breaks when the +0xa status has bits 0x18.  The tail calls
// Cms_MovieDMA4Req.  The condition flag must be a C++ bool; an int local
// adds an andi 0xff before the entry branch.

class sceMpeg;
union sceMpegCbData;

struct CMS_MOVIE_STREAM {
    char pad0[0xa];
    unsigned short mStatus;
    char pad1[0x104 - 0xc];
    unsigned char CmsMovieDMAFlag;
    unsigned char CmsMovieDMASendBufNo;
    unsigned char CmsMovieDMAPermission[2];
    unsigned char CmsMovieDMABuffFull;
    unsigned char CmsMovieDemuxBuffNo;
};

extern void *DAT_00524658;

extern "C" void ext_0010ed20(void *);
extern "C" void ext_0010ed00(void *);
extern "C" void Cms_DvdMain();
extern "C" void Cms_MovieDMA4Req(CMS_MOVIE_STREAM *);

void CmsMpegNodata(sceMpeg *pMpeg, sceMpegCbData *pData,
                   CMS_MOVIE_STREAM *mstr)
{
    bool flag;

    mstr->CmsMovieDMAFlag = 0;
    flag = !(mstr->CmsMovieDMABuffFull &
             (1 << mstr->CmsMovieDMASendBufNo));
    if (flag) {
        do {
            ext_0010ed20(DAT_00524658);
            Cms_DvdMain();
            ext_0010ed00(DAT_00524658);
            if ((mstr->mStatus & 0x18) != 0)
                break;
        } while (!(mstr->CmsMovieDMABuffFull &
                   (1 << mstr->CmsMovieDMASendBufNo)));
    }
    Cms_MovieDMA4Req(mstr);
}

#endif
