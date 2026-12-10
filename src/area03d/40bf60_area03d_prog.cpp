// area03d_prog  0x40bf60  (168 bytes)  from area03d.cpp
// area03d_prog.  A zero rno returns.  Otherwise an index byte at 0x4ea0d0
// selects a 4-byte entry from the gp-relative table at 0x4b1b40: the entry's
// signed short at +0 must be positive and equal the low 16 bits of the int at
// 0x53e320, then its byte at +2 is written to +3 of every SCREFC effect
// returned by get_effect(0x547280, 19, 0) until get_effect returns null, and
// finally the index at 0x4ea0d0 is incremented.
//
// gp-relative access needs --gp 0x4b8a70.  The entry struct is 4 bytes:
// short m0, unsigned char m2, unsigned char m3.  The global at 0x53e320 is read
// as an int and truncated by the (unsigned short) cast (lhu + andi).
// get_effect is a classSCREFC member with a third SCREFC_HDR* argument; passing
// the literal 0 makes MWCC hoist `move a2,zero` out of the loop, which is what
// frees a2 for the result copy and yields retail's sltu/xori loop test.

class classAREA {
};

struct AREA3D_ENTRY {
    short m0;
    unsigned char m2;
    unsigned char m3;
};

struct SCREFC_HDR {
    char pad0[3];
    unsigned char m3;
};

extern AREA3D_ENTRY DAT_004b1b40[] __attribute__((section(".sdata")));
extern unsigned int DAT_0053e320;
extern unsigned char DAT_004ea0d0;
extern unsigned char DAT_00547280[];

extern "C" SCREFC_HDR *get_effect__11classSCREFCF9SCREFC_IDP10SCREFC_HDR(
    void *, int, SCREFC_HDR *);

void area03d_prog(classAREA *p, int rno)
{
    if (rno == 0) {
        return;
    }
    unsigned short g = (unsigned short)DAT_0053e320;
    int idx = DAT_004ea0d0;
    short v = DAT_004b1b40[idx].m0;
    if (v <= 0) {
        return;
    }
    if (g != v) {
        return;
    }
    unsigned char c = DAT_004b1b40[idx].m2;
    SCREFC_HDR *t = 0;
    for (;;) {
        t = get_effect__11classSCREFCF9SCREFC_IDP10SCREFC_HDR(
            DAT_00547280, 19, t);
        int ok = (t != 0) ? 1 : 0;
        ok ^= 1;
        if (ok) {
            break;
        }
        t->m3 = c;
    }
    DAT_004ea0d0++;
}
