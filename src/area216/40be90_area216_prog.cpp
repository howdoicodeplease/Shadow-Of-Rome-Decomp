// area216_prog  0x40be90  (204 bytes)  from area216.cpp
// area216_prog.  A zero rno returns.  Otherwise it scans the four 4-byte
// entries at 0x495880 for one whose u16 at +0 matches the u16 at 0x53e320; for
// a match it reads the byte at +3 (value) and +2 (key) and walks the SCREFC
// effects with get_effect(0x547280, 3, previous), passing each result back as
// the next previous pointer, writing value to +3 of every effect whose +2
// equals key and stopping at the first match (or at a null result).
//
// The found flag is a `bool` (retail's daddiu s3,zero,1) and the do-while
// condition is `!found`, which produces retail's sltu/xori/bnez chain without
// the extra andi that `found == 0` or the `? 1 : 0` ternary would add.

class classAREA {
};

struct AREA216_ENTRY {
    unsigned short m0;
    unsigned char m2;
    unsigned char m3;
};

struct SCREFC_HDR {
    char pad0[2];
    unsigned char m2;
    unsigned char m3;
};

extern AREA216_ENTRY DAT_00495880[];
extern unsigned short DAT_0053e320;
extern unsigned char DAT_00547280[];

extern "C" SCREFC_HDR *get_effect__11classSCREFCF9SCREFC_IDP10SCREFC_HDR(
    void *, int, SCREFC_HDR *);

void area216_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        return;
    }
    unsigned short no = DAT_0053e320;
    for (int i = 0; i < 4; i++) {
        AREA216_ENTRY *e = &DAT_00495880[i];
        if (no != e->m0) {
            continue;
        }
        unsigned char val = e->m3;
        bool found = false;
        unsigned char key = e->m2;
        SCREFC_HDR *t = 0;
        do {
            t = get_effect__11classSCREFCF9SCREFC_IDP10SCREFC_HDR(
                DAT_00547280, 3, t);
            if (t == 0) {
                break;
            }
            if (t->m2 == key) {
                t->m3 = val;
                found = true;
            }
        } while (!found);
    }
}
