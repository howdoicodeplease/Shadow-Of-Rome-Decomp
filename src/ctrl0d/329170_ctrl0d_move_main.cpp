// Recovered from ctrl0d.cpp: ctrl0d_move_main at 0x329170, 2456 bytes.
// ctrl0d_move_main: flower table scan + per-cut effects; get_effect loop as if/do-while with assignment, frame counter volatile (retail reloads it after a pointer store)

#ifndef RECOVERED_CTRL0D_MOVE_MAIN_CPP
#define RECOVERED_CTRL0D_MOVE_MAIN_CPP

class EFC_SET_DATA;
struct WEP_BLUR_INIT_TBL { int m[2]; };

struct SCREFC_HDR {
    char pad0[3];
    unsigned char m3;
};

enum SCREFC_ID { SCREFC_ID_14 = 14 };

class classSCREFC {
public:
    SCREFC_HDR *get_effect(SCREFC_ID, SCREFC_HDR *);
};

struct FLOWER_SET_TBL {
    unsigned short m0;
    char pad[62];
};

class classOBJ_MODEL;

class classCHARACTER {
public:
    char pad0[9];
    unsigned char m9;
    char pada[800 - 10];
    unsigned int mFlag;
};

class classCTRL {
public:
    char pad0[22];
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mFree0;
    char pad19[944 - 25];
    int mFree[32];
};

class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

extern unsigned char DAT_0053e30f;
extern volatile unsigned short DAT_0053e326;
extern classCHARACTER *DAT_0053e34c;
extern classEFC_SYS_COMMON DAT_004e7490;
extern classSCREFC DAT_00547280;
extern WEP_BLUR_INIT_TBL DAT_00433410[];
extern FLOWER_SET_TBL DAT_0046dac0[];

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);
unsigned int Set_obj_blur(classOBJ_MODEL *, WEP_BLUR_INIT_TBL *, unsigned char);
unsigned int Set_flower_shower_tbl(FLOWER_SET_TBL *);

extern EFC_SET_DATA DAT_0046cd30;
extern EFC_SET_DATA DAT_0046cda0;
extern EFC_SET_DATA DAT_0046ce10;
extern EFC_SET_DATA DAT_0046ce80;
extern EFC_SET_DATA DAT_0046cef0;
extern EFC_SET_DATA DAT_0046cf60;
extern EFC_SET_DATA DAT_0046cfd0;
extern EFC_SET_DATA DAT_0046d040;
extern EFC_SET_DATA DAT_0046d0b0;
extern EFC_SET_DATA DAT_0046d120;
extern EFC_SET_DATA DAT_0046d190;
extern EFC_SET_DATA DAT_0046d200;
extern EFC_SET_DATA DAT_0046d270;
extern EFC_SET_DATA DAT_0046d2e0;
extern EFC_SET_DATA DAT_0046d350;
extern EFC_SET_DATA DAT_0046d3c0;
extern EFC_SET_DATA DAT_0046d430;
extern EFC_SET_DATA DAT_0046d4a0;
extern EFC_SET_DATA DAT_0046d510;
extern EFC_SET_DATA DAT_0046d580;
extern EFC_SET_DATA DAT_0046d5f0;
extern EFC_SET_DATA DAT_0046d660;
extern EFC_SET_DATA DAT_0046d6d0;
extern EFC_SET_DATA DAT_0046d740;
extern EFC_SET_DATA DAT_0046d7b0;
extern EFC_SET_DATA DAT_0046d820;
extern EFC_SET_DATA DAT_0046d890;
extern EFC_SET_DATA DAT_0046d900;
extern EFC_SET_DATA DAT_0046d970;
extern EFC_SET_DATA DAT_0046d9e0;
extern EFC_SET_DATA DAT_0046da50;

static inline void scrfc_flag_set(unsigned char f)
{
    SCREFC_HDR *pHdr;

    if ((pHdr = DAT_00547280.get_effect(SCREFC_ID_14, 0)) != 0) do {
        pHdr->m3 = f;
    } while ((pHdr = DAT_00547280.get_effect(SCREFC_ID_14, pHdr)) != 0);
}

void ctrl0d_move_main(classCTRL *pCtrl)
{
    classCHARACTER *pChar;

    if (pCtrl->mRno2 == 0) {
        pChar = DAT_0053e34c;
        Set_obj_blur((classOBJ_MODEL *)pChar, &DAT_00433410[pChar->m9], 0);
        pChar->mFlag &= ~1;
        pCtrl->mRno2++;
    }
    if (pCtrl->mFree[0] > DAT_0053e326) {
        pCtrl->mFree0 = 0;
        while (DAT_0046dac0[pCtrl->mFree0].m0 != 0xffff) {
            if (DAT_0046dac0[pCtrl->mFree0].m0 >= DAT_0053e30f)
                break;
            pCtrl->mFree0++;
        }
    }
    if (pCtrl->mFree[0] != DAT_0053e326) {
        pCtrl->mFree0 += Set_flower_shower_tbl(&DAT_0046dac0[pCtrl->mFree0]);
        switch (DAT_0053e30f) {
        case 1:
            if (DAT_0053e326 == 1) {
                Set_single_package_effect(&DAT_0046d5f0, 0x04000002);
                Set_single_package_effect(&DAT_0046d660, 0x04000002);
            }
            if (DAT_0053e326 == 11) {
                Set_single_package_effect(&DAT_0046ce80, 0x01000002);
            }
            if (DAT_0053e326 == 51) {
                Set_single_package_effect(&DAT_0046cef0, 0x01000002);
            }
            if (DAT_0053e326 == 73) {
                Set_single_package_effect(&DAT_0046d4a0, 0x02000002);
                Set_single_package_effect(&DAT_0046d510, 0x02000002);
                Set_single_package_effect(&DAT_0046d580, 0x04000002);
            }
            if (DAT_0053e326 == 98) {
                Set_single_package_effect(&DAT_0046cf60, 0x01000002);
            }
            if (DAT_0053e326 == 105) {
                DAT_004e7490.quit(0x02000000, -1);
            }
            if (DAT_0053e326 == 109) {
                Set_single_package_effect(&DAT_0046d6d0, 0x04000002);
                Set_single_package_effect(&DAT_0046d740, 0x04000002);
                Set_single_package_effect(&DAT_0046d7b0, 0x04000002);
                Set_single_package_effect(&DAT_0046d820, 0x04000002);
            }
            break;
        case 2:
            if (DAT_0053e326 == 1) {
                DAT_004e7490.quit(0x04000000, -1);
            }
            if (DAT_0053e326 == 37) {
                Set_single_package_effect(&DAT_0046d3c0, 0x01000002);
            }
            if (DAT_0053e326 == 64) {
                Set_single_package_effect(&DAT_0046d430, 0x01000002);
            }
            break;
        case 4:
            if (DAT_0053e326 == 11) {
                Set_single_package_effect(&DAT_0046d890, 0x01000002);
                Set_single_package_effect(&DAT_0046d900, 0x01000002);
                Set_single_package_effect(&DAT_0046d970, 0x01000002);
                Set_single_package_effect(&DAT_0046d9e0, 0x01000002);
                Set_single_package_effect(&DAT_0046da50, 0x01000002);
            }
            break;
        case 10:
            if (DAT_0053e326 == 10) {
                Set_single_package_effect(&DAT_0046cd30, 0x01000002);
                Set_single_package_effect(&DAT_0046cfd0, 0x01000002);
                Set_single_package_effect(&DAT_0046d040, 0x01000002);
                Set_single_package_effect(&DAT_0046d0b0, 0x01000002);
            }
            break;
        case 11:
            if (DAT_0053e326 == 1) {
                Set_single_package_effect(&DAT_0046d350, 0x01000002);
            }
            break;
        case 18:
            if (DAT_0053e326 == 1) {
                scrfc_flag_set(0);
            }
            break;
        case 19:
            if (DAT_0053e326 == 1) {
                scrfc_flag_set(1);
            }
            break;
        case 21:
            if (DAT_0053e326 == 1) {
                scrfc_flag_set(0);
            }
            break;
        case 22:
            if (DAT_0053e326 == 1) {
                scrfc_flag_set(1);
            }
            break;
        case 23:
            if (DAT_0053e326 == 1) {
                scrfc_flag_set(0);
            }
            break;
        case 24:
            if (DAT_0053e326 == 1) {
                scrfc_flag_set(1);
            }
            break;
        case 30:
            if (DAT_0053e326 == 9) {
                Set_single_package_effect(&DAT_0046d120, 0x01000002);
                Set_single_package_effect(&DAT_0046d190, 0x01000002);
                Set_single_package_effect(&DAT_0046d200, 0x01000002);
            }
            break;
        case 31:
            if (DAT_0053e326 == 1) {
                Set_single_package_effect(&DAT_0046d270, 0x01000002);
                Set_single_package_effect(&DAT_0046d2e0, 0x01000002);
                scrfc_flag_set(0);
            }
            break;
        case 32:
            if (DAT_0053e326 == 1) {
                scrfc_flag_set(1);
            }
            break;
        case 33:
            if (DAT_0053e326 == 1) {
                scrfc_flag_set(0);
            }
            if (DAT_0053e326 == 10) {
                DAT_0053e34c->mFlag |= 1;
            }
            if (DAT_0053e326 == 39) {
                Set_single_package_effect(&DAT_0046cda0, 0x01000002);
                Set_single_package_effect(&DAT_0046ce10, 0x01000002);
            }
            if (DAT_0053e326 == 35) {
                DAT_0053e34c->mFlag &= ~1;
            }
            break;
        case 34:
            if (DAT_0053e326 == 1) {
                scrfc_flag_set(1);
            }
            if (DAT_0053e326 == 5) {
                DAT_004e7490.quit(0x01000000, -1);
            }
            break;
        }
    }
    pCtrl->mFree[0] = DAT_0053e326;
}

#endif
