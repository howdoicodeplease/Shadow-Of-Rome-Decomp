// area037_prog  0x3ffe60  (240 bytes)  from area037.cpp
// area037_prog.  A zero update saves the restart data at 0x5542c0, runs
// area037_init, then clears 0x4be2fb and writes 5 to 0x4be318.  Otherwise it
// switches on the area byte at +0: case 0 clears bit 4 of 0x552548 and sets
// +0/+1 to 1/0 when the bit was set; case 1 stores the unsigned-byte result of
// omake_rank_check(0x4fe920, 0x4be2e8, 0x4be330) at 0x552656, zeroes
// 0x552660/0x552664 and calls area_jump_req_set(p, 4, 7, 38, 255).
//
// The two zero stores precede area_jump_req_set: that lets MWCC keep the first
// before the argument setup and fill the jal delay with the second.

class classAREA {
public:
    unsigned char m0;
    unsigned char m1;
};

class classSAVEDATA {
};

extern classSAVEDATA DAT_005542c0;
extern unsigned char DAT_004fe920[];
extern unsigned short DAT_004be2e8;
extern int DAT_004be330;
extern unsigned char DAT_004be2fb;
extern unsigned char DAT_004be318;
extern unsigned char DAT_00552656;
extern unsigned int DAT_00552660;
extern unsigned int DAT_00552664;
extern unsigned int DAT_00552548;

extern "C" void Save_RestartData__13classSAVEDATAFv(classSAVEDATA *);
extern "C" void area037_init__FP9classAREA(classAREA *);
extern "C" unsigned char omake_rank_check__13classAUDIENCEFUsi(void *,
                                                               unsigned short,
                                                               int);
extern "C" void area_jump_req_set__9classAREAFUcUsUcUc(
    classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);

void area037_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        Save_RestartData__13classSAVEDATAFv(&DAT_005542c0);
        area037_init__FP9classAREA(p);
        DAT_004be2fb = 0;
        DAT_004be318 = 5;
        return;
    }
    switch (p->m0) {
    case 0:
        if ((DAT_00552548 & 0x10) != 0) {
            DAT_00552548 &= ~0x10;
            p->m0 = 1;
            p->m1 = 0;
        }
        break;
    case 1:
        DAT_00552656 = omake_rank_check__13classAUDIENCEFUsi(
            DAT_004fe920, DAT_004be2e8, DAT_004be330);
        DAT_00552660 = 0;
        DAT_00552664 = 0;
        area_jump_req_set__9classAREAFUcUsUcUc(p, 4, 7, 38, 255);
        break;
    }
}
