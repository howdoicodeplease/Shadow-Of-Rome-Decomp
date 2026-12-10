// area077_prog  0x36ebe0  (192 bytes)  from area077.cpp
// area077_prog.  A zero update switches on the short at 0x4be2e0: case 1
// initialises the COLOSSEUM at 0x55f830 from the info block at 0x473130 with
// mode 1, clears the short at 0x55f8f4 and the byte at 0x55f8e7, sets the enemy
// file and turns gauge 7 on; then the area's bytes +0/+1 are cleared.  A
// non-zero update switches on the same short and, for case 1, calls
// move(&COLOSSEUM, 0).
//
// Both zero-stores precede om_set_by_file in source order; that lets MWCC keep
// the sh before the call args and fill the jal delay slot with the sb, matching
// retail.  Writing the sb after the call makes the scheduler put the sh in the
// delay instead (nine bytes off).

class classAREA {
public:
    unsigned char m0;
    unsigned char m1;
};

extern unsigned char DAT_0055f830[];
extern unsigned char DAT_00473130[];
extern unsigned short DAT_0055f8f4;
extern unsigned char DAT_0055f8e7;
extern unsigned char DAT_004e7ce0[];
extern short DAT_004be2e0;

extern "C" void area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(
    void *, void *, int);
extern "C" void om_set_by_file__14classENEMY_MANFi(void *, int);
extern "C" void NPC_Gauge_on__FUc(unsigned char);
extern "C" void move__14classCOLOSSEUMFi(void *, int);

void area077_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        switch (DAT_004be2e0) {
        case 1:
            area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(
                DAT_0055f830, DAT_00473130, 1);
            DAT_0055f8f4 = 0;
            DAT_0055f8e7 = 0;
            om_set_by_file__14classENEMY_MANFi(DAT_004e7ce0, 1);
            NPC_Gauge_on__FUc(7);
            break;
        }
        pArea->m0 = 0;
        pArea->m1 = 0;
        return;
    }
    switch (DAT_004be2e0) {
    case 1:
        move__14classCOLOSSEUMFi(DAT_0055f830, 0);
        break;
    }
}
