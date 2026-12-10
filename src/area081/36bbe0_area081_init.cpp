// Recovered from area081.cpp: area081_init at 0x36bbe0, 1584 bytes.
// big10 clean C

#ifndef RECOVERED_AREA081_INIT_CPP
#define RECOVERED_AREA081_INIT_CPP

// Recovered from area081.cpp: area081_init at 0x36bbe0.
#ifndef RECOVERED_area081_init_CPP
#define RECOVERED_area081_init_CPP

class classAREA {
public:
    unsigned char m0;              // +0x00
    unsigned char m1;              // +0x01
    unsigned char _pad_2[0x3b - 2];
    unsigned char m3b;             // +0x3b
};

extern short DAT_004be2e0;
extern unsigned int DAT_00552230;
extern volatile unsigned int DAT_00552234;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern unsigned char DAT_00507ec6;
extern unsigned char DAT_00507ec8;

extern "C" void Pl_anteroom_init(void);
void Torch_SE_Controler_081(int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

#define SE_START() \
    if (!DAT_00507ec6) { \
        se_call(0x80c00, 2064, 0, 0, 0, 0); \
        Torch_SE_Controler_081(no); \
        DAT_00507ec6 = 1; \
    }

#define STAGE_SET(stage, sub) \
    if (DAT_00552505 < (stage)) { \
        DAT_00552504 = (sub); \
        DAT_00552505 = (stage); \
        DAT_00552234 &= ~0x100000; \
        DAT_00552234 &= ~0x200000; \
        DAT_00552234 &= ~0x400000; \
        DAT_00552234 &= ~0x800000; \
        DAT_00552234 &= ~0x1000000; \
        DAT_00552234 &= ~0x2000000; \
    } else if (DAT_00552505 == (stage) && DAT_00552504 < (sub)) { \
        DAT_00552504 = (sub); \
        DAT_00552234 &= ~0x2000000; \
    }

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

void area081_init(classAREA *pArea, int no)
{
    pArea->m3b = 1;
    Pl_anteroom_init();
    switch (DAT_004be2e0) {
    case 1:
        SE_START()
        break;
    case 2:
    case 3:
        STAGE_SET(66, 0)
    case 4:
        DAT_00507ec8 = 0;
    case 5:
        SE_START()
        break;
    case 6:
        STAGE_SET_B(66, 1);
    case 7:
        DAT_00507ec8 = 0;
    case 8:
        SE_START()
        break;
    case 9:
        STAGE_SET(68, 0)
    case 10:
        DAT_00507ec8 = 0;
    case 11:
        SE_START()
        break;
    case 12:
        STAGE_SET_B(68, 1);
    case 13:
        DAT_00507ec8 = 0;
    case 14:
        SE_START()
        break;
    }
}

#endif

#endif
