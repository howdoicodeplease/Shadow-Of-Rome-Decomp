// Recovered from c_event.cpp: ev_scheduler_init at 0x2abce0, 320 bytes.
// group1 clean C

#ifndef RECOVERED_EV_SCHEDULER_INIT_CPP
#define RECOVERED_EV_SCHEDULER_INIT_CPP

// Recovered from c_event.cpp: classEVENT::ev_scheduler_init at 0x2abce0, 320 bytes.
// Resets the event scheduler and, if this scene has an event program,
// starts it and raises the scenario number to the program's minimum.

struct EVENT_PRC_TBL {
    unsigned char *mpPrc;           // +0x0
    short mScenario;                // +0x4
};

class classMESSAGE {
public:
    void reset();
};

extern classMESSAGE DAT_004f0830;
extern unsigned int DAT_004ea16c;
extern unsigned short DAT_00552b30;

EVENT_PRC_TBL *Search_event_prc_tbl();

class classEVENT {
public:
    char pad0[0x284];
    unsigned int m284;              // +0x284
    char pad288[0x28a - 0x288];
    short m28a;                     // +0x28a
    char pad28c[0x28e - 0x28c];
    unsigned char m28e;             // +0x28e
    char pad28f;
    unsigned char m290;             // +0x290
    unsigned char m291;             // +0x291
    unsigned char m292;             // +0x292
    unsigned char m293;             // +0x293
    char pad294;
    unsigned char m295;             // +0x295
    short m296;                     // +0x296
    short m298;                     // +0x298
    char pad29a[0x2ac - 0x29a];
    unsigned char *mpPrc_top;       // +0x2ac
    unsigned char *mp2b0;           // +0x2b0
    char pad2b4[0x2bc - 0x2b4];
    short m2bc;                     // +0x2bc
    unsigned char m2be;             // +0x2be
    char pad2bf;
    int m2c0[48];                   // +0x2c0
    unsigned char m380[48];         // +0x380
    void ev_scheduler_init();
};

void classEVENT::ev_scheduler_init()
{
    EVENT_PRC_TBL *pTbl;
    int i;

    DAT_004ea16c &= ~0x40000000;
    m291 = 0;
    m290 = 0;
    m284 = 0;
    m28a = -1;
    m28e = 0;
    m292 = 0;
    m293 = 0xff;
    m2bc = 0;
    m295 = 0;
    m296 = -1;
    m298 = -1;
    for (i = 0; i < 48; i++) {
        m2c0[i] = 0;
        m380[i] = 0;
    }
    m2be = 0;
    DAT_004f0830.reset();
    pTbl = Search_event_prc_tbl();
    mpPrc_top = 0;
    if (pTbl != 0) {
        if (pTbl->mpPrc != 0) {
            DAT_004ea16c |= 0x40000000;
            mpPrc_top = mp2b0 = pTbl->mpPrc;
        }
        if (pTbl->mScenario >= 0 && DAT_00552b30 < pTbl->mScenario) {
            DAT_00552b30 = pTbl->mScenario;
        }
    }
}

#endif
