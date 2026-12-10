// Recovered from area0ee.cpp: area0ee_prog at 0x363830, 520 bytes.
// group3 clean C

#ifndef RECOVERED_AREA0EE_PROG_CPP
#define RECOVERED_AREA0EE_PROG_CPP

// area0ee_prog at 0x363830, 520 bytes (area0ee.cpp).
// Area 0ee: on entry, sets up the scene's enemies, switches which of the
// two action points is live and marks the area started. While running, it
// watches for the alert and shows the hint message at action point 5.

class classAREA {
public:
    char pad0[0x3b];
    unsigned char m3b;                // +0x3b
};

struct ACT_ATR_DATA {
    char pad0[4];
    unsigned short mFlag;             // +0x04
};

class classACT_ATR {
public:
    ACT_ATR_DATA *data_get(unsigned char type, unsigned char no, unsigned char id);
    void *act_atr_check(unsigned char a, unsigned char b, unsigned char c, unsigned char d);
};

class classENEMY_MAN {
public:
    void unit_set_area_by_file(int no, int a, int b);
    void unit_free(int no, int a);
};

class classMESSAGE {
public:
    int queue(short, unsigned char, unsigned int);
};

class classSAVEDATA {
public:
    unsigned short get_scene_no(unsigned short);
};

extern classENEMY_MAN DAT_004e7ce0;
extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classSAVEDATA DAT_00551c00;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_00552526;
extern unsigned char DAT_0055140f;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void area0e1_alert_check(classAREA *);

void area0ee_prog(classAREA *pArea, int rno)
{
    ACT_ATR_DATA *pData;

    if (rno == 0) {
        switch (DAT_00551c00.get_scene_no(DAT_004be2e8)) {
        case 2:
            DAT_004e7ce0.unit_set_area_by_file(48, -1, 0);
            pData = DAT_004e8080.data_get(3, 1, 255);
            if (pData != 0) {
                pData->mFlag |= 2;
            }
            pData = DAT_004e8080.data_get(5, 1, 255);
            if (pData != 0) {
                pData->mFlag &= ~2;
            }
            break;
        case 3:
            pData = DAT_004e8080.data_get(3, 1, 255);
            if (pData != 0) {
                pData->mFlag &= ~2;
            }
            pData = DAT_004e8080.data_get(5, 1, 255);
            if (pData != 0) {
                pData->mFlag |= 2;
            }
            break;
        case 1:
            DAT_00552526 = 0;
            DAT_004e7ce0.unit_free(8, -1);
            se_call(0x210c00, 3808, 0, 0, 0, 0);
            break;
        }
        pArea->m3b = 1;
    } else {
        switch (DAT_00551c00.get_scene_no(DAT_004be2e8)) {
        case 2:
        case 3:
            area0e1_alert_check(pArea);
            if (DAT_004e8080.act_atr_check(1, 5, 1, 255)) {
                DAT_004f0830.queue(730, DAT_0055140f ? 3 : 0, 0);
            }
            break;
        }
    }
}

#endif
