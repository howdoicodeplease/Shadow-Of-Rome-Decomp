// Recovered from c_efc05.cpp: Efc05 at 0x198400, 1236 bytes.
// Efc05

// Recovered from c_efc05.cpp: Efc05 at 0x198400, 1236 bytes.
// Efc05: the move entry of the blood effects. The effect's kind picks the
// mover. The small kinds are done here: a timed burst that sets four smoke
// puffs twice and ends, drops that grow and fade and then leave a mark on
// the ground, a plain timer, a fading trail and a fast-fading splash.

#ifndef RECOVERED_EFC05_CPP
#define RECOVERED_EFC05_CPP

class classCHARACTER;
class classWEAPON;

class classEFFECT {
public:
    unsigned char _pad_0[3];
    unsigned char mKind;            // +0x03
    unsigned int m4;                // +0x04
    unsigned char _pad_8[8];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0xe];
    unsigned char mCol[4];          // +0x20
    unsigned short mSize;           // +0x24
    unsigned short mSize2;          // +0x26
    unsigned char _pad_28[4];
    unsigned char mRno0;            // +0x2c
    unsigned char _pad_2d[0x1d];
    short mAng_y;                   // +0x4a
    unsigned char _pad_4c[0x44];
    int mFree[4];                   // +0x90
};

// The kinds done here reach the effect's work through raw offsets (0x90
// timer, 0x94 character, 0x98 weapon, 0x9c flag, 0x2c step, 0x23 alpha).
// Retail keeps the address of each such field in its own register, which
// only this style of access gives.
#define EFC_U32(p, n) (*(unsigned int *)((char *)(p) + (n)))
#define EFC_U8(p, n) (*(unsigned char *)((char *)(p) + (n)))
#define EFC_S16(p, n) (*(short *)((char *)(p) + (n)))

extern unsigned char DAT_004e7490[];

extern "C" void efc0500_blood_normal(classEFFECT *);
extern "C" void efc0501_blood_smoke(classEFFECT *);
extern "C" void efc0502_blood_earth(classEFFECT *);
extern "C" void efc0503_blood_pline(classEFFECT *);
extern "C" void efc0505_blood_finish(classEFFECT *);
extern "C" void efc0506_blood_mouth(classEFFECT *);
extern "C" void efc0507_blood_pool(classEFFECT *);
extern "C" void efc0508_blood_thrust(classEFFECT *);
extern "C" void efc050d_blood_whip(classEFFECT *);
extern "C" void efc050e_blood_whip2(classEFFECT *);
extern "C" void efc0510_blood_mouth3(classEFFECT *);
extern "C" void efc0511_blood_pool_circle(classEFFECT *);
extern "C" classEFFECT *call(void *, unsigned long);
extern "C" void efc0501_blood_smoke_init(classEFFECT *, classCHARACTER *, classWEAPON *, unsigned int);
extern "C" void efc0502_blood_earth_init(classEFFECT *, classEFFECT *);
extern "C" unsigned int vertex_malloc(classEFFECT *, unsigned int);
extern "C" void vertex_move(classEFFECT *, unsigned int);

void Efc05(classEFFECT *pEfc)
{
    classEFFECT *pChild;
    unsigned int i;

    switch (pEfc->mKind) {
    case 0:
        efc0500_blood_normal(pEfc);
        break;
    case 1:
        efc0501_blood_smoke(pEfc);
        break;
    case 2:
        efc0502_blood_earth(pEfc);
        break;
    case 3:
        efc0503_blood_pline(pEfc);
        break;
    case 4:
        break;
    case 5:
        efc0505_blood_finish(pEfc);
        break;
    case 6:
        efc0506_blood_mouth(pEfc);
        break;
    case 7:
        efc0507_blood_pool(pEfc);
        break;
    case 8:
        efc0508_blood_thrust(pEfc);
        break;
    case 9:
        EFC_U32(pEfc, 0x90)--;
        if (EFC_U32(pEfc, 0x90) == 13 || EFC_U32(pEfc, 0x90) == 5) {
            for (i = 0; i < 4; i++) {
                if ((pChild = call(DAT_004e7490, (((unsigned long)EFC_U32(pEfc, 0x4) & 0xffffffffUL) << 32) | 2)) != 0) {
                    pChild->mAng_y = EFC_S16(pEfc, 0x4a);
                    efc0501_blood_smoke_init(pChild, (classCHARACTER *)EFC_U32(pEfc, 0x94), (classWEAPON *)EFC_U32(pEfc, 0x98), EFC_U32(pEfc, 0x9c));
                }
            }
        }
        if (EFC_U32(pEfc, 0x90) < 5) {
            pEfc->mStatus |= 0x8000;
        }
        break;
    case 10:
        switch (EFC_U8(pEfc, 0x2c)) {
        case 0:
            EFC_U8(pEfc, 0x2c) = 1;
        case 1:
            pEfc->mSize += 4;
            if (--pEfc->mCol[3] == 0) {
                EFC_U8(pEfc, 0x2c) = 2;
            }
            break;
        case 2:
            if ((pChild = call(DAT_004e7490, ((unsigned long)pEfc->m4 & 0xffffffffUL) << 32)) != 0) {
                efc0502_blood_earth_init(pChild, pEfc);
            }
            pEfc->mStatus |= 0x8000;
            break;
        }
        break;
    case 11:
        switch (EFC_U8(pEfc, 0x2c)) {
        case 0:
            EFC_U8(pEfc, 0x2c) = 1;
        case 1:
            if (--pEfc->mFree[0] == 0) {
                EFC_U8(pEfc, 0x2c) = 2;
            }
            break;
        case 2:
            pEfc->mStatus |= 0x8000;
            break;
        }
        break;
    case 12:
        switch (EFC_U8(pEfc, 0x2c)) {
        case 0:
            EFC_U8(pEfc, 0x2c) = 1;
        case 1:
            pEfc->mSize += 4;
            if (--pEfc->mCol[3] == 0) {
                EFC_U8(pEfc, 0x2c) = 2;
            }
            break;
        case 2:
            if ((pChild = call(DAT_004e7490, ((unsigned long)pEfc->m4 & 0xffffffffUL) << 32)) != 0) {
                efc0502_blood_earth_init(pChild, pEfc);
            }
            pEfc->mStatus |= 0x8000;
            break;
        }
        break;
    case 13:
        efc050d_blood_whip(pEfc);
        break;
    case 14:
        efc050e_blood_whip2(pEfc);
        break;
    case 15:
        switch (EFC_U8(pEfc, 0x2c)) {
        case 0:
            if (vertex_malloc(pEfc, 0x17f0803) == 0) {
                pEfc->mStatus |= 0x8000;
                return;
            }
            EFC_U8(pEfc, 0x2c) = 1;
        case 1:
            pEfc->mSize += 1;
            if (--pEfc->mCol[3] == 0) {
                EFC_U8(pEfc, 0x2c) = 2;
            }
            break;
        case 2:
            pEfc->mStatus |= 0x8000;
            break;
        }
        vertex_move(pEfc, 1);
        break;
    case 16:
        efc0510_blood_mouth3(pEfc);
        break;
    case 17:
        efc0511_blood_pool_circle(pEfc);
        break;
    case 18:
        switch (EFC_U8(pEfc, 0x2c)) {
        case 0:
            pEfc->mSize += 24;
            pEfc->mSize2 += 64;
            if (EFC_U8(pEfc, 0x23) < 20) {
                pEfc->mStatus |= 0x8000;
            } else {
                EFC_U8(pEfc, 0x23) -= 20;
            }
            break;
        }
        break;
    }
}

#endif
