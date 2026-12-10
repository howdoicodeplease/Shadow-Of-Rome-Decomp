// Cms_MovieBgmPlayCheck  0x30fd30  (48 B)  from cms_movie.c
// Cms_MovieBgmPlayCheck.  Looks up the 12-byte BGM entry at 0x5248c0 by the
// stream's byte at +8 and returns -1 when the entry's first word is 1, else 0.
// The table is an external BGM_ENTRY array; the comparison/ternary emits the
// xori/sltiu/negu sequence.  Verified byte-exact.

struct BGM_ENTRY {
    int m0;
    int m4;
    int m8;
};

extern BGM_ENTRY DAT_005248c0[];

class CMS_MOVIE_STREAM {
public:
    char pad8[8];
    unsigned char m8;
};

int Cms_MovieBgmPlayCheck(CMS_MOVIE_STREAM *mstr);

int Cms_MovieBgmPlayCheck(CMS_MOVIE_STREAM *mstr)
{
    return (DAT_005248c0[mstr->m8].m0 == 1) ? -1 : 0;
}
