// area060_prog  0x37bcd0  (288 bytes)  from area060.cpp
// area060_prog.  A zero update runs Pl_anteroom_init, clears bit 3 of
// 0x4ea16c, saves the restart data at 0x5542c0, sets weapon 0, initialises the
// COLOSSEUM from 0x473810 with mode 1, appends the info table entry
// 0x4737d0[rno], clears 0x55f8e7 and stores rno into 0x55f8f4.  A non-zero
// update requires move(&COLOSSEUM, 0) != 0, raises the rno bit of the u16 at
// 0x5528c4, calls pl_change(&SAVEDATA(0x551c00), 2, 0) and
// area_jump_req_set(p, 1, 97, 0, 255).
//
// Address trap: the bit word is 0x5528c4 (lui 0x55 + 10436), not 0x5522c4.

class classAREA {
};

class classSAVEDATA {
};

extern classSAVEDATA DAT_005542c0;
extern classSAVEDATA DAT_00551c00;
extern unsigned char DAT_0055f830[];
extern unsigned char DAT_00473810[];
extern int DAT_004737d0[];
extern unsigned char DAT_0055f8e7;
extern unsigned short DAT_0055f8f4;
extern unsigned short DAT_005528c4;
extern unsigned int DAT_004ea16c;
extern short DAT_004be2e0;

extern "C" void Pl_anteroom_init__Fv(void);
extern "C" void Save_RestartData__13classSAVEDATAFv(classSAVEDATA *);
extern "C" void Area010_wep_set__FUs(unsigned short);
extern "C" void area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(
    void *, void *, int);
extern "C" void em_append_info_reentry__14classCOLOSSEUMFP14EM_APPEND_INFO(
    void *, void *);
extern "C" int move__14classCOLOSSEUMFi(void *, int);
extern "C" void pl_change__13classSAVEDATAFUcUc(classSAVEDATA *,
                                                unsigned char,
                                                unsigned char);
extern "C" void area_jump_req_set__9classAREAFUcUsUcUc(
    classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);

void area060_prog(classAREA *p, int a1)
{
    if (a1 == 0) {
        Pl_anteroom_init__Fv();
        DAT_004ea16c &= ~8;
        Save_RestartData__13classSAVEDATAFv(&DAT_005542c0);
        Area010_wep_set__FUs(0);
        area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(
            DAT_0055f830, DAT_00473810, 1);
        short be = DAT_004be2e0;
        em_append_info_reentry__14classCOLOSSEUMFP14EM_APPEND_INFO(
            DAT_0055f830, (void *)DAT_004737d0[be]);
        DAT_0055f8e7 = 0;
        DAT_0055f8f4 = DAT_004be2e0;
        return;
    }
    if (move__14classCOLOSSEUMFi(DAT_0055f830, 0) == 0) {
        return;
    }
    DAT_005528c4 |= (unsigned short)(1 << DAT_004be2e0);
    pl_change__13classSAVEDATAFUcUc(&DAT_00551c00, 2, 0);
    area_jump_req_set__9classAREAFUcUsUcUc(p, 1, 97, 0, 255);
}
