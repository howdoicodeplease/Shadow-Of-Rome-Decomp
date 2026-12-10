// Recovered from c_cockpit.cpp: race_mode_disp at 0x20cda0, 956 bytes.
// race_mode_disp

#ifndef RECOVERED_RACE_MODE_DISP_CPP
#define RECOVERED_RACE_MODE_DISP_CPP

class classPRIM_OT;
class classTEX_HANDLE;
class classVRAM;

struct SPRT_UV {
    unsigned int mTag0;             // +0x00
    unsigned int mTag1;             // +0x04
    unsigned int mRgba;             // +0x08
    unsigned char _pad_c[3];
    unsigned char mF;               // +0x0f
    classTEX_HANDLE * mpTex;        // +0x10
    short mU;                       // +0x14
    short mV;                       // +0x16
    unsigned int mUv0;              // +0x18
    unsigned int mXy0;              // +0x1c
    unsigned int mUv1;              // +0x20
    unsigned int mZ;                // +0x24
    unsigned int mXy1;              // +0x28
    unsigned int _pad_2c;
};

struct CTRL_SUB {
    unsigned char _pad_0[0x2c];
    signed char mRace;              // +0x2c
};

struct CTRL_WK {
    unsigned char _pad_0[2];
    unsigned char mType;            // +0x02
    unsigned char _pad_3[0x18 - 3];
    unsigned char mId;              // +0x18
    unsigned char _pad_19[0x3a4 - 0x19];
    CTRL_SUB * mpSub;               // +0x3a4
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST * mpNext;         // +0x00
    CTRL_WK * mpWork;               // +0x04
};

class classCOCKPIT {
public:
    unsigned char _pad_0[17373];
    unsigned char mRace_old; // +0x43dd
    unsigned char _pad_43de[54];
    unsigned char mRace_rno; // +0x4414
    void race_mode_disp(void);
};

extern unsigned short DAT_004b1c38 __attribute__((section(".sdata")));
extern WORK_MAN_LIST * DAT_004e6a10;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;
extern int DAT_004ecd50;
extern SPRT_UV * DAT_004ecd3c;
extern unsigned int DAT_004411f4;
extern int DAT_004f0800;

extern "C" classTEX_HANDLE * get_tex_handle(classVRAM *, unsigned char, unsigned int);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);

inline int get_lang(void)
{
    if (!DAT_0055140f) {
        return DAT_00551404 == 2 ? 1 : DAT_00551404;
    }
    return 2;
}

void classCOCKPIT::race_mode_disp(void)
{
    SPRT_UV * pSprt;
    classTEX_HANDLE * pTex_handle;
    WORK_MAN_LIST * pList;
    CTRL_WK * pCtr;
    unsigned int x_hosei;
    unsigned int x_hosei2;

    for (pList = DAT_004e6a10; pList; pList = pList->mpNext) {
        pCtr = pList->mpWork;
        if ((pCtr->mId >> 4) > 4 && pCtr->mType == 1 && pCtr->mpSub->mRace != mRace_old) {
            mRace_old = pCtr->mpSub->mRace & 1;
            mRace_rno = mRace_old * 10 + 1;
            DAT_004b1c38 = 0;
            break;
        }
    }
    switch ((unsigned char)get_lang()) {
    case 1:
    case 2:
        x_hosei = 0;
        x_hosei2 = 0;
        break;
    case 4:
        x_hosei = 14;
        x_hosei2 = 0;
        break;
    case 5:
        x_hosei = 0;
        x_hosei2 = 0;
        break;
    case 6:
        x_hosei = 0;
        x_hosei2 = 0;
        break;
    case 7:
        x_hosei = -11;
        x_hosei2 = 25;
        break;
    case 8:
        x_hosei = 0;
        x_hosei2 = 0;
        break;
    }
    switch (mRace_rno) {
    case 1:
        DAT_004b1c38++;
        if (DAT_004b1c38 > 30) {
            mRace_rno = 0;
            DAT_004b1c38 = 30;
        }
        pTex_handle = get_tex_handle((classVRAM *)&DAT_004ecd50, 3, 274);
        if (pTex_handle) {
            pSprt = DAT_004ecd3c;
            pSprt->mTag0 = 0x80000000;
            pSprt->mTag1 = 0x202801d6;
            pSprt->mRgba = ((120 - DAT_004b1c38 * 4) << 24) | 0x606060;
            pSprt->mUv1 = (((x_hosei + 2000) << 4) & 0xffff) | 0x7ab00000;
            pSprt->mZ = 0xfffff9;
            pSprt->mXy1 = ((x_hosei2 + 112) << 4) | 0x4000000;
            pSprt->mUv0 = 0xc000000;
            pSprt->mXy0 = ((x_hosei2 + 112) << 4) | 0x10000000;
            pSprt->mpTex = pTex_handle;
            pSprt->mU = 0;
            pSprt->mV = 0;
            pSprt->mTag1 |= *(unsigned char *)&DAT_004411f4 << 11;
            pSprt->mF = DAT_004411f4 >> 8;
            entry((classPRIM_OT *)&DAT_004f0800, pSprt, 0);
            DAT_004ecd3c = pSprt + 1;
        }
        break;
    case 11:
        DAT_004b1c38++;
        if (DAT_004b1c38 > 30) {
            DAT_004b1c38 = 30;
        }
        pTex_handle = get_tex_handle((classVRAM *)&DAT_004ecd50, 3, 274);
        if (pTex_handle) {
            pSprt = DAT_004ecd3c;
            pSprt->mTag0 = 0x80000000;
            pSprt->mTag1 = 0x202801d6;
            pSprt->mRgba = ((DAT_004b1c38 * 4) << 24) | 0x606060;
            pSprt->mUv1 = (((x_hosei + 2000) << 4) & 0xffff) | 0x7ab00000;
            pSprt->mZ = 0xfffff9;
            pSprt->mXy1 = ((x_hosei2 + 112) << 4) | 0x4000000;
            pSprt->mUv0 = 0xc000000;
            pSprt->mXy0 = ((x_hosei2 + 112) << 4) | 0x10000000;
            pSprt->mpTex = pTex_handle;
            pSprt->mU = 0;
            pSprt->mV = 0;
            pSprt->mTag1 |= *(unsigned char *)&DAT_004411f4 << 11;
            pSprt->mF = DAT_004411f4 >> 8;
            entry((classPRIM_OT *)&DAT_004f0800, pSprt, 0);
            DAT_004ecd3c = pSprt + 1;
        }
        break;
    }
}

#endif
