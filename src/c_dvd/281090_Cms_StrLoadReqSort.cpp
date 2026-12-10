// Cms_StrLoadReqSort  0x281090  (176 bytes)  from c_dvd.cpp
// Cms_StrLoadReqSort.  Sorts the 16-bit request ids at handle+4 in descending
// key order, where the key of id x is the dword at DAT_00525e00 + x*12 + 4.
// The outer loop walks i = 0..n-2 and the inner j = 1..n-1, swapping e[i]/e[j]
// whenever key(e[i]) < key(e[j]); n is the byte at +3 and is reloaded every
// iteration because the stores may alias it.
//
// The j element must be loaded before the i element (`b` before `a`), which
// puts the j value in t0 and the i value in a3 exactly as retail does; the
// swap then stores a into e[j] and b into e[i].

class CMS_LOAD_HANDLE {
public:
    char pad0[3];
    unsigned char m3;
    unsigned short m4[1];
};

extern unsigned char DAT_00525e00[];

void Cms_StrLoadReqSort(CMS_LOAD_HANDLE *h)
{
    int i;
    for (i = 0; i < h->m3 - 1; i++) {
        int j;
        for (j = 1; j < h->m3; j++) {
            unsigned short b = *(unsigned short *)((char *)h + 4 + j * 2);
            unsigned short a = *(unsigned short *)((char *)h + 4 + i * 2);
            unsigned int ka =
                *(unsigned int *)(DAT_00525e00 + (unsigned int)a * 12 + 4);
            unsigned int kb =
                *(unsigned int *)(DAT_00525e00 + (unsigned int)b * 12 + 4);
            if (ka < kb) {
                *(unsigned short *)((char *)h + 4 + j * 2) = a;
                *(unsigned short *)((char *)h + 4 + i * 2) = b;
            }
        }
    }
}
