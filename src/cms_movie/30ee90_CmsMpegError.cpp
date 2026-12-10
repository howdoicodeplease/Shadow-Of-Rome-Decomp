// CmsMpegError  0x30ee90  (84 bytes)  from cms_movie.c
// CmsMpegError.  Reports an MPEG callback error through the debug print at
// 0x126f60: first the callback's code at cb+4, then the mpeg/stream pointers,
// and always returns 1.
//
// The two format strings are absolute data at 0x4a0fe0 / 0x4a1000, so they are
// declared as external byte arrays instead of literals; a literal would be
// placed in .rodata and change the lui/addiu base.  The second print is a
// three-argument call, so the helper is declared variadic (or split into two
// prototypes, both defsym'd to 0x126f60).  Verified byte-exact.

class sceMpeg;
class sceMpegCbData;
class CMS_MOVIE_STREAM;

extern "C" void FUN_00126f60(char *, ...);
extern unsigned char DAT_004a0fe0[];
extern unsigned char DAT_004a1000[];

int CmsMpegError(sceMpeg *mpeg, sceMpegCbData *cb, CMS_MOVIE_STREAM *str)
{
    FUN_00126f60((char *)DAT_004a0fe0, *(int *)((char *)cb + 4));
    FUN_00126f60((char *)DAT_004a1000, mpeg, str);
    return 1;
}
