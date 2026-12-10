// remove  0x2e60e0  (136 bytes)  from c_screfc.cpp
// classSCREFC::remove.  Pushes the two work pointers held by an SCREFC_HDR
// packet into the two ring buffers at +0x7400 and +0x7600, clears the packet's
// pointers, and clears the 0x7845 busy byte when the packet's flag 0x8000 is set.
//
// The ring stores must be written as array subscripts on the member base
// (`((void **)((char *)this + 0x7400))[n] = x`).  Byte-offset arithmetic makes
// MWCC emit `addu v1,a0,v1`; the subscript form gives retail's `addu v1,v1,a0`.
// Each count is loaded, incremented and stored before the item, exactly as the
// two `n = count; count = n + 1; buf[n] = item;` sequences do.

class SCREFC_HDR {
public:
    unsigned char m0;
    char pad1[3];
    unsigned short m4;
    char pad2[6];
    void *mc;
};

class classSCREFC {
public:
    void remove(SCREFC_HDR *h);
};

void classSCREFC::remove(SCREFC_HDR *h)
{
    void **pp = (void **)h->mc;
    if (pp != 0) {
        void *x = pp[0];
        if (x != 0) {
            int n = *(int *)((char *)this + 0x7800);
            *(int *)((char *)this + 0x7800) = n + 1;
            ((void **)((char *)this + 0x7400))[n] = x;
        }
        void *y = pp[1];
        if (y != 0) {
            int n = *(int *)((char *)this + 0x7804);
            *(int *)((char *)this + 0x7804) = n + 1;
            ((void **)((char *)this + 0x7600))[n] = y;
        }
        pp[0] = 0;
        pp[1] = 0;
    }
    if ((h->m4 & 0x8000) != 0) {
        *(unsigned char *)((char *)this + 0x7845) = 0;
    }
    h->mc = 0;
    h->m0 = 0;
    h->m4 = 0;
}
