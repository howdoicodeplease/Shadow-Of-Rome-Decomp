// Recovered from c_efc18.cpp: Set_blood_neck2 at 0x2f3c00, 316 bytes.
// group3 clean C

#ifndef RECOVERED_SET_BLOOD_NECK2_CPP
#define RECOVERED_SET_BLOOD_NECK2_CPP

class classEFC18;
class classEFC_SYS_COMMON;
class classEFFECT;

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char mGroup;          // +0x1
};

class classEFC18 {
public:
    unsigned char _pad_0[0x40];
    classCHARACTER *pChar;         // +0x40
};

extern char DAT_004e7490[];
extern unsigned char DAT_00551403;

extern "C" classEFC18 *call(classEFC_SYS_COMMON *, unsigned long);
extern "C" void efc1804_blood_neck2_init(classEFC18 *, float *, unsigned int, unsigned int);

static inline unsigned int grp_attr(int group)
{
    unsigned int attr;
    switch (group) {
    case 0:
        attr = 0x14000;
        break;
    case 2:
        attr = 0x44000;
        break;
    case 1:
        attr = 0x84000;
        break;
    default:
        attr = 0x4000;
        break;
    }
    return attr;
}

unsigned int Set_blood_neck2(classCHARACTER *pChar, float *offset, unsigned int timer, unsigned int flag)
{
    classEFC18 *pEfc;
    unsigned int attr;

    if (DAT_00551403 & 1)
        return 0;
    if (pChar)
        attr = grp_attr(pChar->mGroup);
    else
        attr = 0x4000;
    pEfc = call((classEFC_SYS_COMMON *)DAT_004e7490, (((unsigned long)attr & 0xffffffff) << 32) | 0x4180002);
    if (pEfc) {
        pEfc->pChar = pChar;
        efc1804_blood_neck2_init(pEfc, offset, timer, flag);
        return 1;
    }
    return 0;
}

#endif
