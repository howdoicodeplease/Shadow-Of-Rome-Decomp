// area03c_prog  0x40a6d0  (176 bytes)  from area03c.cpp
// area03c_prog.  Same state machine as area03d_prog but the 4-byte entry table
// is at the absolute address 0x495830 instead of the gp area: a zero rno
// returns; otherwise the index byte at 0x4ea0d0 selects an entry whose signed
// short at +0 must be positive and equal the low 16 bits of the int at
// 0x53e320; its byte at +2 is written to +3 of every SCREFC effect returned by
// get_effect(0x547280, 19, previous) until that returns null, then the index at
// 0x4ea0d0 is incremented.
//
// The effect loop passes the previous result back as get_effect's third
// argument (t = 0 initially), and the exit test materialises the boolean as
// `ok = (t != 0) ? 1 : 0; ok ^= 1; if (ok) break;` so MWCC emits retail's
// sltu/xori/bnez instead of a plain beqz.

class classAREA {
};

struct AREA3C_ENTRY {
    short m0;
    unsigned char m2;
    unsigned char m3;
};

struct SCREFC_HDR {
    char pad0[3];
    unsigned char m3;
};

extern AREA3C_ENTRY DAT_00495830[];
extern unsigned int DAT_0053e320;
extern unsigned char DAT_004ea0d0;
extern unsigned char DAT_00547280[];

extern "C" SCREFC_HDR *get_effect__11classSCREFCF9SCREFC_IDP10SCREFC_HDR(
    void *, int, SCREFC_HDR *);

void area03c_prog(classAREA *p, int rno)
{
    if (rno == 0) {
        return;
    }
    unsigned short g = (unsigned short)DAT_0053e320;
    int idx = DAT_004ea0d0;
    short v = DAT_00495830[idx].m0;
    if (v <= 0) {
        return;
    }
    if (g != v) {
        return;
    }
    unsigned char c = DAT_00495830[idx].m2;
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
