// Recovered from ctrl0c.cpp: ctrl0c_move_main at 0x328c20, 504 bytes.
// ctrl0c_move_main: cut effects, Set_obj_blur on the player at cut 1 frame 38

#ifndef RECOVERED_CTRL0C_MOVE_MAIN_CPP
#define RECOVERED_CTRL0C_MOVE_MAIN_CPP

class EFC_SET_DATA;
class classOBJ_MODEL;
struct WEP_BLUR_INIT_TBL { int m[2]; };

class classCHARACTER {
public:
    char pad0[9];
    unsigned char m9;
    char pada[800 - 10];
    unsigned int mFlag;
};

class classCTRL {
public:
    char pad0[944];
    int mFree[32];
};

class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern classCHARACTER *DAT_0053e348;
extern classEFC_SYS_COMMON DAT_004e7490;
extern WEP_BLUR_INIT_TBL DAT_00433410[];

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);
unsigned int Set_obj_blur(classOBJ_MODEL *, WEP_BLUR_INIT_TBL *, unsigned char);

extern EFC_SET_DATA DAT_0046c530;
extern EFC_SET_DATA DAT_0046c5a0;
extern EFC_SET_DATA DAT_0046c610;
extern EFC_SET_DATA DAT_0046c680;
extern EFC_SET_DATA DAT_0046c6f0;
extern EFC_SET_DATA DAT_0046c760;
extern EFC_SET_DATA DAT_0046c7d0;
extern EFC_SET_DATA DAT_0046c840;

void ctrl0c_move_main(classCTRL *pCtrl)
{
    classCHARACTER *pChar;

    if (pCtrl->mFree[0] != DAT_0053e326) {
        switch (DAT_0053e30f) {
        case 1:
            if (DAT_0053e326 == 38) {
                pChar = DAT_0053e348;
                Set_obj_blur((classOBJ_MODEL *)pChar, &DAT_00433410[pChar->m9], 0);
                pChar->mFlag &= ~1;
                Set_single_package_effect(&DAT_0046c610, 0x01000002);
                Set_single_package_effect(&DAT_0046c680, 0x01000002);
            }
            break;
        case 11:
            if (DAT_0053e326 == 113) {
                Set_single_package_effect(&DAT_0046c530, 0x02000002);
                Set_single_package_effect(&DAT_0046c5a0, 0x02000002);
            }
            break;
        case 12:
            if (DAT_0053e326 == 22) {
                Set_single_package_effect(&DAT_0046c6f0, 0x01000002);
                Set_single_package_effect(&DAT_0046c760, 0x01000002);
            }
            if (DAT_0053e326 == 76) {
                DAT_004e7490.quit(0x02000000, -1);
            }
            if (DAT_0053e326 == 168) {
                Set_single_package_effect(&DAT_0046c7d0, 0x01000002);
            }
            if (DAT_0053e326 == 171) {
                Set_single_package_effect(&DAT_0046c840, 0x01000002);
            }
            break;
        case 14:
            if (DAT_0053e326 == 1) {
                DAT_0053e348->mFlag &= ~1;
            }
            break;
        }
    }
    pCtrl->mFree[0] = DAT_0053e326;
}

#endif
