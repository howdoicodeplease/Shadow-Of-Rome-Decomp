// Recovered from area0f5.cpp: area0f5_event_check at 0x3fd7f0, 348 bytes.
// group3 clean C

#ifndef RECOVERED_AREA0F5_EVENT_CHECK_CPP
#define RECOVERED_AREA0F5_EVENT_CHECK_CPP

// area0f5_event_check at 0x3fd7f0 (area0f5.cpp), rewritten from the kit.

class classAREA;
class classACT_ATR;

struct EVE_CK {
    int atari;
    unsigned char scene;
    unsigned char m2;
    unsigned char flag;
    unsigned char m4;
};

extern unsigned char DAT_004c8a59;
extern short DAT_004be2e4;
extern unsigned char DAT_004be2f5;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_00552230[];
extern classACT_ATR DAT_004e8080;

extern "C" int act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);

static inline unsigned char tbl_get(unsigned char *t, unsigned int n)
{
    return t[n];
}

void area0f5_event_check(classAREA *, unsigned int idx)
{
    int one;
    unsigned char area0f5_eve_ck_tbl[20] = {
        0x00, 0x01, 0x4a, 0x90, 0x94,
        0x01, 0x05, 0x4b, 0x91, 0x95,
        0x02, 0x09, 0x4c, 0x92, 0x96,
        0x03, 0x0d, 0x4d, 0x93, 0x97,
    };
    unsigned int bit;
    unsigned int scene;
    int k;
    int atari;

    bit = (one = 1) << (idx * 2);
    k = idx * 5;
    atari = tbl_get(area0f5_eve_ck_tbl, k);
    scene = tbl_get(area0f5_eve_ck_tbl, k + 1);
    if (!(bit & DAT_004c8a59)) {
        if (act_atr_check(&DAT_004e8080, 0, 5, atari, 255)) {
            DAT_004be2e4 = scene;
            DAT_004be2f5 = 255;
            DAT_004c8a59 = bit | DAT_004c8a59;
            DAT_004ea16c |= 0x8000;
        }
    } else if (!((bit << 1) & DAT_004c8a59)) {
        unsigned int no = tbl_get(area0f5_eve_ck_tbl, k + 3);
        if (DAT_00552230[no >> 5] & (one << (no & 0x1f))) {
            DAT_004c8a59 = (bit << 1) | DAT_004c8a59;
            DAT_004be2e4 = scene + 2;
            DAT_004be2f5 = 255;
            DAT_004ea16c |= 0x8000;
        }
    }
}

#endif
