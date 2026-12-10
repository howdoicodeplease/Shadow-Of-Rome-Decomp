// Recovered from area08c.cpp: area08c_init at 0x3d03d0, 420 bytes.
// group2: area08c_init (one-case switch, STAGE_SET_B)

// area08c_init at 0x3d03d0, 420 bytes.

#ifndef RECOVERED_AREA08C_INIT_CPP
#define RECOVERED_AREA08C_INIT_CPP

class classAREA;
class classSAVEDATA;
struct COLOSSEUM_INFO;

class classCOLOSSEUM {
public:
    void area_init(COLOSSEUM_INFO *pInfo, int no);
};

extern short DAT_004be2e0;
extern volatile unsigned int DAT_00552234;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern classSAVEDATA DAT_00551c00;
extern short DAT_0055f8f4;
extern void *DAT_0055f8ec;
extern char DAT_00476eb0[];
extern unsigned char DAT_004c8a58;
extern unsigned char DAT_0055f8e7;
extern classCOLOSSEUM DAT_0055f830;
extern COLOSSEUM_INFO DAT_004853f0;

extern "C" void pl_body_reset(classSAVEDATA *);
void NPC_Gauge_on(unsigned char);

static inline void STAGE_SET_B(unsigned char stage, unsigned char sub)
{
    if (DAT_00552505 < stage) {
        DAT_00552505 = stage;
        DAT_00552504 = sub;
        DAT_00552234 &= ~0x100000;
        DAT_00552234 &= ~0x200000;
        DAT_00552234 &= ~0x400000;
        DAT_00552234 &= ~0x800000;
        DAT_00552234 &= ~0x1000000;
        DAT_00552234 &= ~0x2000000;
    } else if (DAT_00552505 == stage && DAT_00552504 < sub) {
        DAT_00552504 = sub;
        DAT_00552234 &= ~0x2000000;
    }
}

void area08c_init(classAREA *pArea)
{
    switch (DAT_004be2e0) {
    case 0:
        pl_body_reset(&DAT_00551c00);
        DAT_0055f8f4 = 0;
        DAT_0055f8ec = DAT_00476eb0;
        DAT_004c8a58 = 1;
        DAT_0055f8e7 = 0;
        DAT_0055f830.area_init(&DAT_004853f0, 0);
        NPC_Gauge_on(18);
        STAGE_SET_B(68, 4);
        break;
    }
}

#endif
