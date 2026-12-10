// Recovered from cms_movie.cpp: Cms_MovieSetImage at 0x30ec50, 360 bytes.
// small thread clean C; defined extern C under the retail linkage name

#ifndef RECOVERED_CMS_MOVIESETIMAGE_CPP
#define RECOVERED_CMS_MOVIESETIMAGE_CPP

// Cms_MovieSetImage  0x30ec50  (360 bytes)  from cms_movie.cpp
// Builds a VIF1 direct packet that uploads the decoded movie picture into
// GS memory as 16x16 macroblock images (64 qwords each), column by column,
// and closes the packet.

typedef unsigned int u_long128 __attribute__((mode(TI)));

struct sceVif1Packet;

struct CMS_MOVIE_STREAM {
    unsigned char _pad_0[0x12c];
    unsigned char CmsMoviePictureWidth;  // +0x12c
    unsigned char CmsMoviePictureHeight; // +0x12d
};

extern "C" void FUN_001026b0(sceVif1Packet *, u_long128 *);
extern "C" void FUN_001026c0(sceVif1Packet *);
extern "C" void FUN_00102728(sceVif1Packet *, unsigned int);
extern "C" void FUN_00102c68(sceVif1Packet *, unsigned int);
extern "C" void FUN_00102d18(sceVif1Packet *, int, int, unsigned short, void *, int,
                             int, int, int, int);
extern "C" void FUN_00102950(sceVif1Packet *, unsigned int);
extern "C" void FUN_001026d0(sceVif1Packet *);

// The retail symbol mangles pbase's 128-bit type as "1Pv", which this
// compiler cannot spell, so the function is defined under its linkage name.
extern "C" void Cms_MovieSetImage__FP16CMS_MOVIE_STREAMPvP13sceVif1PacketP1Pv(CMS_MOVIE_STREAM *mstr, void *image, sceVif1Packet *pPacket, u_long128 *pbase)
{
    unsigned int dbw;
    int i;
    int j;

    dbw = (mstr->CmsMoviePictureWidth * 16) / 64;
    FUN_001026b0(pPacket, pbase);
    FUN_001026c0(pPacket);
    FUN_00102728(pPacket, 0);
    FUN_00102c68(pPacket, 0x13000000);
    for (i = 0; i < mstr->CmsMoviePictureWidth; i++) {
        for (j = 0; j < mstr->CmsMoviePictureHeight / 2; j++) {
            FUN_00102d18(pPacket, 0, 0, dbw, image, 64, i * 16, j * 16 + 32, 16, 16);
            image = (char *)image + 1024;
        }
        image = (char *)image + (mstr->CmsMoviePictureHeight * 1024) / 2;
    }
    FUN_00102950(pPacket, 0);
    FUN_001026d0(pPacket);
}

#endif
