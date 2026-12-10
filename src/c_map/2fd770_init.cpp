// Recovered from c_map.cpp: init at 0x2fd770, 720 bytes.
// DeepSeek rewrite (2026-12-09), from 5 words; registered by Opus thread 3

// classMAP::init at 0x2fd770, 720 bytes.

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classPLAYER;

struct ORG_DATA {
    int area;                       // +0x00
    float x0;                       // +0x04
    float z0;                       // +0x08
    short map_x0;                   // +0x0c
    short map_y0;                   // +0x0e
    float x1;                       // +0x10
    float z1;                       // +0x14
    short map_x1;                   // +0x18
    short map_y1;                   // +0x1a
};

struct MAP_SYMBOL_DATA {
    short area;                     // +0x00
    short m2;
    short type;                     // +0x04
    short x;                        // +0x06
    short y;                        // +0x08
    short ma;
};

class classMAP {
public:
    unsigned char _pad_0[8];
    unsigned char m8;
    unsigned char m9;
    unsigned char mA;
    unsigned char mB;
    unsigned char _pad_c;
    unsigned char mD;
    unsigned char mE;
    signed char mF;
    short m10;
    short m12;
    short m14;
    short m16;
    short m18;
    short m1a;
    short m1c;
    unsigned char _pad_1e[6];
    unsigned int m24;
    unsigned char _pad_28[0xc];
    int mMap_x0;                    // +0x34
    int mMap_y0;
    int mMap_x1;
    int mMap_y1;
    float mX0;                      // +0x44
    float mZ0;
    float mX1;
    float mZ1;
    float mRate_x;                  // +0x54
    float mRate_z;                  // +0x58
    void init(void);
    void org_set(int map_x0, float x0, int map_y0, float z0, int map_x1, float x1, int map_y1, float z1)
    {
        mMap_x0 = map_x0;
        mMap_y0 = map_y0;
        mMap_x1 = map_x1;
        mMap_y1 = map_y1;
        mX0 = x0;
        mZ0 = z0;
        mX1 = x1;
        mZ1 = z1;
        mRate_x = (mX1 - mX0) / (float)(mMap_x1 - mMap_x0);
        mRate_z = (mZ1 - mZ0) / (float)(mMap_y1 - mMap_y0);
    }
};

extern classWORK_MAN DAT_004e69e0;
extern ORG_DATA DAT_00466900[];
extern MAP_SYMBOL_DATA DAT_00467700[];
extern unsigned short DAT_004be2e8;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea184;
extern unsigned int DAT_004ea188;

void pl_control(classPLAYER *);
extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int aux_control_start(classPLAYER *, void *, void *, unsigned int, unsigned int);
extern "C" void se_call(unsigned int, classMAP *, float *, unsigned int, signed char, unsigned char);

void classMAP::init(void)
{
    int cnt;
    ORG_DATA *pOgd;
    classPLAYER *pPl;
    MAP_SYMBOL_DATA *pMsd;
    int aux_ret;

    pMsd = DAT_00467700;
    mB = 0;
    mA = 0;
    m9 = 0;
    m8 = 0;
    mD = 0;
    m10 = 0;
    mE = 0;
    m12 = 46;
    m14 = -160;
    m16 = 0;
    cnt = 0;
    pOgd = 0;
    pMsd = DAT_00467700;
    m18 = 0;
    m1a = 512;
    m1c = 448;
    for (; pMsd->area >= 0; pMsd++) {
        if (pMsd->area == DAT_004be2e8) {
            switch (pMsd->type) {
            case 8:
                m16 = pMsd->x;
                m18 = pMsd->y;
                break;
            case 9:
                m1a = pMsd->x;
                m1c = pMsd->y;
                break;
            }
        }
    }
    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (pPl) {
        aux_ret = aux_control_start(pPl, 0, (void *)pl_control, 0, 1);
        mF = -(aux_ret != 0);
        DAT_004ea188 |= 0x8000000;
        DAT_004ea184 |= DAT_004ea188;
    }
    m24 = DAT_004ea16c;
    DAT_004ea16c |= 0x4000;
    for (; DAT_00466900[cnt].area >= 1; cnt++) {
        if (DAT_004be2e8 == DAT_00466900[cnt].area) {
            pOgd = &DAT_00466900[cnt];
            break;
        }
    }
    if (pOgd) {
        se_call(0xf000400, this, 0, 0, 0, 0);
        org_set(pOgd->map_x0, pOgd->x0, pOgd->map_y0, pOgd->z0,
                pOgd->map_x1, pOgd->x1, pOgd->map_y1, pOgd->z1);
    } else {
        mD |= 2;
    }
}

#endif
