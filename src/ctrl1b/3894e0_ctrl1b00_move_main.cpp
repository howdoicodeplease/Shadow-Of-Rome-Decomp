// Recovered from ctrl1b.cpp: ctrl1b00_move_main at 0x3894e0, 4304 bytes.
// ctrl1b00_move_main: switch on ctrl state, effect spawns per frame; malloc result tested via assignment in the if

#ifndef RECOVERED_CTRL1B00_MOVE_MAIN_CPP
#define RECOVERED_CTRL1B00_MOVE_MAIN_CPP

class EFC_SET_DATA;
class TEX_ANM_INIT_TBL;
class TEX_FIX_WORK;
class TEX_ANM_WORK;

class classMODEL_BASE {
public:
    char pad[0x100];
};

class classOM {
public:
    char pad0[0x50];
    classMODEL_BASE mModel;
    float m150[3];
    char pad15c[0x690 - 0x15c];
    unsigned int m690;
    unsigned char m694;
};

class classTEX_FIX {
public:
    classMODEL_BASE *mpModel;
    int mWork_num;
    TEX_FIX_WORK *mpWork_adr;
};

class classTEX_ANM {
public:
    classTEX_FIX mTex;
    int mWork_num;
    TEX_ANM_WORK *mpWork_adr;
    void *init(classMODEL_BASE *, TEX_ANM_INIT_TBL *);
};

class CTRL1B_FREE {
public:
    classTEX_ANM Tex_anm_efc;
    classOM *pOm;
    int pad[27];
};

class classCTRL {
public:
    char pad[944];
    int mFree[32];
};

class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

class classWORK_MAN {
public:
    void *malloc(unsigned int, unsigned int, unsigned int, unsigned int);
};

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern unsigned int DAT_0053e34c;
extern classEFC_SYS_COMMON DAT_004e7490;
extern classWORK_MAN DAT_004e69e0;
extern TEX_ANM_INIT_TBL DAT_0047dee0;

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);

extern EFC_SET_DATA DAT_0047a8f0;
extern EFC_SET_DATA DAT_0047a960;
extern EFC_SET_DATA DAT_0047a9d0;
extern EFC_SET_DATA DAT_0047aa40;
extern EFC_SET_DATA DAT_0047aab0;
extern EFC_SET_DATA DAT_0047ab20;
extern EFC_SET_DATA DAT_0047ab90;
extern EFC_SET_DATA DAT_0047ac00;
extern EFC_SET_DATA DAT_0047ac70;
extern EFC_SET_DATA DAT_0047ace0;
extern EFC_SET_DATA DAT_0047ad50;
extern EFC_SET_DATA DAT_0047adc0;
extern EFC_SET_DATA DAT_0047ae30;
extern EFC_SET_DATA DAT_0047aea0;
extern EFC_SET_DATA DAT_0047af10;
extern EFC_SET_DATA DAT_0047af80;
extern EFC_SET_DATA DAT_0047aff0;
extern EFC_SET_DATA DAT_0047b060;
extern EFC_SET_DATA DAT_0047b0d0;
extern EFC_SET_DATA DAT_0047b140;
extern EFC_SET_DATA DAT_0047b1b0;
extern EFC_SET_DATA DAT_0047b220;
extern EFC_SET_DATA DAT_0047b290;
extern EFC_SET_DATA DAT_0047b300;
extern EFC_SET_DATA DAT_0047b370;
extern EFC_SET_DATA DAT_0047b3e0;
extern EFC_SET_DATA DAT_0047b450;
extern EFC_SET_DATA DAT_0047b4c0;
extern EFC_SET_DATA DAT_0047b530;
extern EFC_SET_DATA DAT_0047b5a0;
extern EFC_SET_DATA DAT_0047b610;
extern EFC_SET_DATA DAT_0047b680;
extern EFC_SET_DATA DAT_0047b6f0;
extern EFC_SET_DATA DAT_0047b760;
extern EFC_SET_DATA DAT_0047b7d0;
extern EFC_SET_DATA DAT_0047b840;
extern EFC_SET_DATA DAT_0047b8b0;
extern EFC_SET_DATA DAT_0047b920;
extern EFC_SET_DATA DAT_0047b990;
extern EFC_SET_DATA DAT_0047ba00;
extern EFC_SET_DATA DAT_0047ba70;
extern EFC_SET_DATA DAT_0047bae0;
extern EFC_SET_DATA DAT_0047bb50;
extern EFC_SET_DATA DAT_0047bbc0;
extern EFC_SET_DATA DAT_0047bc30;
extern EFC_SET_DATA DAT_0047bca0;
extern EFC_SET_DATA DAT_0047bd10;
extern EFC_SET_DATA DAT_0047bd80;
extern EFC_SET_DATA DAT_0047bdf0;
extern EFC_SET_DATA DAT_0047be60;
extern EFC_SET_DATA DAT_0047bed0;
extern EFC_SET_DATA DAT_0047bf40;
extern EFC_SET_DATA DAT_0047bfb0;
extern EFC_SET_DATA DAT_0047c020;
extern EFC_SET_DATA DAT_0047c090;
extern EFC_SET_DATA DAT_0047c100;
extern EFC_SET_DATA DAT_0047c170;
extern EFC_SET_DATA DAT_0047c1e0;
extern EFC_SET_DATA DAT_0047c250;
extern EFC_SET_DATA DAT_0047c2c0;
extern EFC_SET_DATA DAT_0047c330;
extern EFC_SET_DATA DAT_0047c3a0;
extern EFC_SET_DATA DAT_0047c410;
extern EFC_SET_DATA DAT_0047c480;
extern EFC_SET_DATA DAT_0047c4f0;
extern EFC_SET_DATA DAT_0047c560;
extern EFC_SET_DATA DAT_0047c5d0;
extern EFC_SET_DATA DAT_0047c640;
extern EFC_SET_DATA DAT_0047c6b0;
extern EFC_SET_DATA DAT_0047c720;
extern EFC_SET_DATA DAT_0047c790;
extern EFC_SET_DATA DAT_0047c8e0;
extern EFC_SET_DATA DAT_0047c950;
extern EFC_SET_DATA DAT_0047c9c0;
extern EFC_SET_DATA DAT_0047ca30;
extern EFC_SET_DATA DAT_0047caa0;
extern EFC_SET_DATA DAT_0047cb10;
extern EFC_SET_DATA DAT_0047cb80;
extern EFC_SET_DATA DAT_0047cbf0;
extern EFC_SET_DATA DAT_0047cc60;
extern EFC_SET_DATA DAT_0047ccd0;
extern EFC_SET_DATA DAT_0047cd40;
extern EFC_SET_DATA DAT_0047cdb0;
extern EFC_SET_DATA DAT_0047ce20;
extern EFC_SET_DATA DAT_0047ce90;
extern EFC_SET_DATA DAT_0047cf00;
extern EFC_SET_DATA DAT_0047cf70;
extern EFC_SET_DATA DAT_0047cfe0;
extern EFC_SET_DATA DAT_0047d050;
extern EFC_SET_DATA DAT_0047d0c0;
extern EFC_SET_DATA DAT_0047d130;
extern EFC_SET_DATA DAT_0047d1a0;
extern EFC_SET_DATA DAT_0047d210;
extern EFC_SET_DATA DAT_0047d280;
extern EFC_SET_DATA DAT_0047d2f0;
extern EFC_SET_DATA DAT_0047d360;
extern EFC_SET_DATA DAT_0047d3d0;
extern EFC_SET_DATA DAT_0047d440;
extern EFC_SET_DATA DAT_0047d4b0;
extern EFC_SET_DATA DAT_0047d520;
extern EFC_SET_DATA DAT_0047d590;
extern EFC_SET_DATA DAT_0047d600;
extern EFC_SET_DATA DAT_0047d670;
extern EFC_SET_DATA DAT_0047d6e0;
extern EFC_SET_DATA DAT_0047d750;
extern EFC_SET_DATA DAT_0047d7c0;
extern EFC_SET_DATA DAT_0047d830;
extern EFC_SET_DATA DAT_0047d8a0;
extern EFC_SET_DATA DAT_0047d910;
extern EFC_SET_DATA DAT_0047d980;
extern EFC_SET_DATA DAT_0047d9f0;
extern EFC_SET_DATA DAT_0047da60;
extern EFC_SET_DATA DAT_0047dad0;
extern EFC_SET_DATA DAT_0047db40;
extern EFC_SET_DATA DAT_0047dbb0;
extern EFC_SET_DATA DAT_0047dc20;
extern EFC_SET_DATA DAT_0047dc90;
extern EFC_SET_DATA DAT_0047dd00;
extern EFC_SET_DATA DAT_0047dd70;

void ctrl1b00_move_main(classCTRL *pCtrl)
{
    CTRL1B_FREE *pFree = (CTRL1B_FREE *)pCtrl->mFree;

    switch (DAT_0053e30f) {
    case 2:
        if (DAT_0053e326 == 181) {
            Set_single_package_effect(&DAT_0047a8f0, 0x01000002);
        }
        break;
    case 9:
        if (DAT_0053e326 == 151) {
            Set_single_package_effect(&DAT_0047d830, 0x02000002);
            Set_single_package_effect(&DAT_0047d8a0, 0x02000002);
        }
        break;
    case 10:
        if (DAT_0053e326 == 133) {
            Set_single_package_effect(&DAT_0047a960, 0x01000002);
            Set_single_package_effect(&DAT_0047ab90, 0x01000002);
            Set_single_package_effect(&DAT_0047ac00, 0x01000002);
            Set_single_package_effect(&DAT_0047ac70, 0x01000002);
            Set_single_package_effect(&DAT_0047a9d0, 0x02000002);
            Set_single_package_effect(&DAT_0047aa40, 0x02000002);
            Set_single_package_effect(&DAT_0047aab0, 0x02000002);
            Set_single_package_effect(&DAT_0047ab20, 0x02000002);
        }
        if (DAT_0053e326 == 189) {
            Set_single_package_effect(&DAT_0047ace0, 0x01000002);
            Set_single_package_effect(&DAT_0047ad50, 0x01000002);
            Set_single_package_effect(&DAT_0047adc0, 0x01000002);
            Set_single_package_effect(&DAT_0047ae30, 0x01000002);
            Set_single_package_effect(&DAT_0047aea0, 0x01000002);
            Set_single_package_effect(&DAT_0047af10, 0x01000002);
            Set_single_package_effect(&DAT_0047af80, 0x01000002);
            Set_single_package_effect(&DAT_0047aff0, 0x01000002);
        }
        if (DAT_0053e326 == 208) {
            Set_single_package_effect(&DAT_0047b060, 0x01000002);
        }
        if (DAT_0053e326 == 241) {
            Set_single_package_effect(&DAT_0047b0d0, 0x01000002);
            Set_single_package_effect(&DAT_0047b140, 0x01000002);
            Set_single_package_effect(&DAT_0047b1b0, 0x01000002);
            Set_single_package_effect(&DAT_0047b220, 0x01000002);
            Set_single_package_effect(&DAT_0047b290, 0x01000002);
            Set_single_package_effect(&DAT_0047b300, 0x01000002);
            Set_single_package_effect(&DAT_0047b370, 0x01000002);
            Set_single_package_effect(&DAT_0047b3e0, 0x01000002);
            Set_single_package_effect(&DAT_0047b450, 0x01000002);
            Set_single_package_effect(&DAT_0047b4c0, 0x01000002);
            Set_single_package_effect(&DAT_0047b530, 0x01000002);
        }
        if (DAT_0053e326 == 298) {
            Set_single_package_effect(&DAT_0047b5a0, 0x01000002);
            Set_single_package_effect(&DAT_0047b610, 0x01000002);
            Set_single_package_effect(&DAT_0047b680, 0x01000002);
            Set_single_package_effect(&DAT_0047b6f0, 0x01000002);
            Set_single_package_effect(&DAT_0047b760, 0x01000002);
            Set_single_package_effect(&DAT_0047b7d0, 0x01000002);
            Set_single_package_effect(&DAT_0047b840, 0x01000002);
        }
        if (DAT_0053e326 == 334) {
            Set_single_package_effect(&DAT_0047b8b0, 0x01000002);
            Set_single_package_effect(&DAT_0047b920, 0x01000002);
            Set_single_package_effect(&DAT_0047b990, 0x01000002);
            Set_single_package_effect(&DAT_0047ba00, 0x01000002);
            Set_single_package_effect(&DAT_0047ba70, 0x01000002);
            Set_single_package_effect(&DAT_0047bae0, 0x01000002);
            Set_single_package_effect(&DAT_0047bb50, 0x01000002);
            Set_single_package_effect(&DAT_0047bbc0, 0x01000002);
        }
        if (DAT_0053e326 == 382) {
            Set_single_package_effect(&DAT_0047bc30, 0x01000002);
            Set_single_package_effect(&DAT_0047bd10, 0x01000002);
            Set_single_package_effect(&DAT_0047be60, 0x01000002);
            Set_single_package_effect(&DAT_0047bed0, 0x01000002);
            Set_single_package_effect(&DAT_0047bca0, 0x00000002);
            Set_single_package_effect(&DAT_0047bd80, 0x00000002);
            Set_single_package_effect(&DAT_0047bdf0, 0x00000002);
            Set_single_package_effect(&DAT_0047bf40, 0x00000002);
        }
        break;
    case 12:
        if (DAT_0053e326 == 119) {
            Set_single_package_effect(&DAT_0047bfb0, 0x01000002);
        }
        if (DAT_0053e326 == 141) {
            Set_single_package_effect(&DAT_0047c020, 0x08000002);
            Set_single_package_effect(&DAT_0047c090, 0x08000002);
            Set_single_package_effect(&DAT_0047c250, 0x08000002);
            Set_single_package_effect(&DAT_0047c2c0, 0x08000002);
            Set_single_package_effect(&DAT_0047c330, 0x08000002);
            Set_single_package_effect(&DAT_0047c3a0, 0x08000002);
            Set_single_package_effect(&DAT_0047c410, 0x08000002);
            Set_single_package_effect(&DAT_0047c480, 0x08000002);
            Set_single_package_effect(&DAT_0047c720, 0x08000002);
            Set_single_package_effect(&DAT_0047c790, 0x08000002);
            Set_single_package_effect(&DAT_0047c100, 0x04000002);
            Set_single_package_effect(&DAT_0047c170, 0x04000002);
            Set_single_package_effect(&DAT_0047c1e0, 0x04000002);
        }
        break;
    case 13:
        if (DAT_0053e326 == 61) {
            Set_single_package_effect(&DAT_0047c4f0, 0x04000002);
        }
        if (DAT_0053e326 == 96) {
            Set_single_package_effect(&DAT_0047c560, 0x04000002);
            Set_single_package_effect(&DAT_0047c5d0, 0x04000002);
            Set_single_package_effect(&DAT_0047c640, 0x04000002);
        }
        break;
    case 14:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x08000000, -1);
        }
        break;
    case 15:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x04000000, -1);
        }
        break;
    case 16:
        if (DAT_0053e326 == 43) {
            Set_single_package_effect(&DAT_0047c6b0, 0x01000002);
        }
        break;
    case 17:
        if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_0047c8e0, 0x04000002);
            Set_single_package_effect(&DAT_0047c950, 0x04000002);
        }
        break;
    case 19:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x04000000, -1);
        }
        break;
    case 21:
        if (DAT_0053e326 == 31) {
            Set_single_package_effect(&DAT_0047c9c0, 0x01000002);
        }
        if (DAT_0053e326 == 53) {
            Set_single_package_effect(&DAT_0047ca30, 0x01000002);
        }
        if (DAT_0053e326 == 95) {
            Set_single_package_effect(&DAT_0047caa0, 0x01000002);
        }
        break;
    case 22:
        if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_0047cb10, 0x04000002);
            Set_single_package_effect(&DAT_0047cb80, 0x04000002);
        }
        break;
    case 24:
        if (DAT_0053e326 == 25) {
            if ((pFree->pOm = (classOM *)DAT_004e69e0.malloc(8, 52, 0, 0)) != 0) {
                pFree->pOm->m690 = DAT_0053e34c;
                pFree->pOm->m694 = 10;
            }
        }
        if (DAT_0053e326 == 26 && pFree->pOm) {
            pFree->pOm->m150[0] = 0.88f;
            pFree->pOm->m150[1] = 0.88f;
            pFree->pOm->m150[2] = 0.88f;
            pFree->Tex_anm_efc.init(&pFree->pOm->mModel, &DAT_0047dee0);
        }
        if (DAT_0053e326 == 135) {
            Set_single_package_effect(&DAT_0047cbf0, 0x01000002);
        }
        if (DAT_0053e326 == 181) {
            Set_single_package_effect(&DAT_0047cc60, 0x01000002);
        }
        if (DAT_0053e326 == 253) {
            Set_single_package_effect(&DAT_0047cbf0, 0x01000002);
        }
        if (DAT_0053e326 == 271) {
            Set_single_package_effect(&DAT_0047cdb0, 0x01000002);
        }
        if (DAT_0053e326 == 276) {
            Set_single_package_effect(&DAT_0047cf00, 0x01000002);
            Set_single_package_effect(&DAT_0047ce20, 0x10000002);
        }
        if (DAT_0053e326 == 286) {
            Set_single_package_effect(&DAT_0047ccd0, 0x01000002);
            Set_single_package_effect(&DAT_0047cd40, 0x01000002);
        }
        if (DAT_0053e326 == 351) {
            Set_single_package_effect(&DAT_0047cf70, 0x10000002);
        }
        if (DAT_0053e326 == 298) {
            DAT_004e7490.quit(0x04000000, -1);
        }
        break;
    case 25:
        if (DAT_0053e326 == 51) {
            Set_single_package_effect(&DAT_0047d910, 0x08000002);
            Set_single_package_effect(&DAT_0047d980, 0x08000002);
            Set_single_package_effect(&DAT_0047d9f0, 0x08000002);
            Set_single_package_effect(&DAT_0047da60, 0x08000002);
            Set_single_package_effect(&DAT_0047dad0, 0x08000002);
            Set_single_package_effect(&DAT_0047db40, 0x08000002);
            Set_single_package_effect(&DAT_0047dbb0, 0x08000002);
            Set_single_package_effect(&DAT_0047dc20, 0x08000002);
        }
        break;
    case 26:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x10000000, -1);
        }
        if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_0047ce90, 0x02000002);
        }
        break;
    case 27:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x08000000, -1);
        }
        if (DAT_0053e326 == 91) {
            Set_single_package_effect(&DAT_0047dc90, 0x08000002);
        }
        break;
    case 28:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
        }
        break;
    case 29:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x08000000, -1);
            Set_single_package_effect(&DAT_0047dd00, 0x02000002);
            Set_single_package_effect(&DAT_0047dd70, 0x02000002);
        }
        break;
    case 32:
        if (DAT_0053e326 == 173) {
            Set_single_package_effect(&DAT_0047b0d0, 0x01000002);
            Set_single_package_effect(&DAT_0047b140, 0x01000002);
            Set_single_package_effect(&DAT_0047b1b0, 0x01000002);
            Set_single_package_effect(&DAT_0047b220, 0x01000002);
            Set_single_package_effect(&DAT_0047b290, 0x01000002);
            Set_single_package_effect(&DAT_0047b300, 0x01000002);
            Set_single_package_effect(&DAT_0047b370, 0x01000002);
            Set_single_package_effect(&DAT_0047b3e0, 0x01000002);
            Set_single_package_effect(&DAT_0047b450, 0x01000002);
            Set_single_package_effect(&DAT_0047b4c0, 0x01000002);
            Set_single_package_effect(&DAT_0047b530, 0x01000002);
        }
        if (DAT_0053e326 == 189) {
            Set_single_package_effect(&DAT_0047cfe0, 0x01000002);
            Set_single_package_effect(&DAT_0047d050, 0x01000002);
            Set_single_package_effect(&DAT_0047d0c0, 0x01000002);
            Set_single_package_effect(&DAT_0047d130, 0x01000002);
            Set_single_package_effect(&DAT_0047d1a0, 0x01000002);
            Set_single_package_effect(&DAT_0047d210, 0x01000002);
            Set_single_package_effect(&DAT_0047d280, 0x01000002);
        }
        if (DAT_0053e326 == 221) {
            Set_single_package_effect(&DAT_0047b5a0, 0x01000002);
            Set_single_package_effect(&DAT_0047b610, 0x01000002);
            Set_single_package_effect(&DAT_0047b680, 0x01000002);
            Set_single_package_effect(&DAT_0047b6f0, 0x01000002);
            Set_single_package_effect(&DAT_0047b760, 0x01000002);
            Set_single_package_effect(&DAT_0047b7d0, 0x01000002);
            Set_single_package_effect(&DAT_0047b840, 0x01000002);
        }
        break;
    case 33:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
        }
        if (DAT_0053e326 == 216) {
            Set_single_package_effect(&DAT_0047d2f0, 0x01000002);
            Set_single_package_effect(&DAT_0047d360, 0x01000002);
            Set_single_package_effect(&DAT_0047d3d0, 0x01000002);
            Set_single_package_effect(&DAT_0047d440, 0x01000002);
            Set_single_package_effect(&DAT_0047d4b0, 0x01000002);
            Set_single_package_effect(&DAT_0047d520, 0x01000002);
        }
        if (DAT_0053e326 == 270) {
            Set_single_package_effect(&DAT_0047d590, 0x01000002);
            Set_single_package_effect(&DAT_0047d600, 0x01000002);
            Set_single_package_effect(&DAT_0047d670, 0x01000002);
            Set_single_package_effect(&DAT_0047d6e0, 0x01000002);
            Set_single_package_effect(&DAT_0047d750, 0x01000002);
            Set_single_package_effect(&DAT_0047d7c0, 0x01000002);
        }
        break;
    }
}

#endif
