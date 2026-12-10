// Recovered from ctrl25.cpp: ctrl2500_move_main at 0x3a1560, 2340 bytes.
// ctrl2500_move_main: jump-table switch of cut effects, generated from retail disassembly (build/group2/3a1560/gen.py)

#ifndef RECOVERED_CTRL2500_MOVE_MAIN_CPP
#define RECOVERED_CTRL2500_MOVE_MAIN_CPP

class classCTRL;
class EFC_SET_DATA;

class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern classEFC_SYS_COMMON DAT_004e7490;

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);

extern EFC_SET_DATA DAT_00482200;
extern EFC_SET_DATA DAT_00482270;
extern EFC_SET_DATA DAT_004822e0;
extern EFC_SET_DATA DAT_00482350;
extern EFC_SET_DATA DAT_004823c0;
extern EFC_SET_DATA DAT_00482430;
extern EFC_SET_DATA DAT_004824a0;
extern EFC_SET_DATA DAT_00482510;
extern EFC_SET_DATA DAT_00482580;
extern EFC_SET_DATA DAT_004825f0;
extern EFC_SET_DATA DAT_00482660;
extern EFC_SET_DATA DAT_004826d0;
extern EFC_SET_DATA DAT_00482740;
extern EFC_SET_DATA DAT_004827b0;
extern EFC_SET_DATA DAT_00482820;
extern EFC_SET_DATA DAT_00482890;
extern EFC_SET_DATA DAT_00482900;
extern EFC_SET_DATA DAT_00482970;
extern EFC_SET_DATA DAT_004829e0;
extern EFC_SET_DATA DAT_00482a50;
extern EFC_SET_DATA DAT_00482ac0;
extern EFC_SET_DATA DAT_00482b30;
extern EFC_SET_DATA DAT_00482ba0;
extern EFC_SET_DATA DAT_00482c10;
extern EFC_SET_DATA DAT_00482c80;

void ctrl2500_move_main(classCTRL *pCtrl)
{
    switch (DAT_0053e30f) {
    case 1:
        if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_00482200, 0x01000002);
            Set_single_package_effect(&DAT_00482270, 0x01000002);
        }
        break;
    case 2:
        if (DAT_0053e326 == 83) {
            Set_single_package_effect(&DAT_004822e0, 0x02000002);
            Set_single_package_effect(&DAT_00482350, 0x02000002);
            Set_single_package_effect(&DAT_004823c0, 0x02000002);
            Set_single_package_effect(&DAT_00482430, 0x02000002);
        }
        break;
    case 3:
        if (DAT_0053e326 == 113) {
            Set_single_package_effect(&DAT_004824a0, 0x02000002);
        }
        break;
    case 6:
        if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_00482510, 0x04000002);
        }
        break;
    case 12:
        if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_00482580, 0x08000002);
        }
        break;
    case 13:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
        }
        if (DAT_0053e326 == 101) {
            Set_single_package_effect(&DAT_004825f0, 0x08000002);
            Set_single_package_effect(&DAT_00482660, 0x08000002);
            Set_single_package_effect(&DAT_004826d0, 0x08000002);
        }
        break;
    case 14:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x04000000, -1);
        }
        if (DAT_0053e326 == 351) {
            Set_single_package_effect(&DAT_00482350, 0x02000002);
        }
        break;
    case 15:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x08000000, -1);
            Set_single_package_effect(&DAT_00482510, 0x02000002);
            Set_single_package_effect(&DAT_00482740, 0x02000002);
        }
        if (DAT_0053e326 == 191) {
            Set_single_package_effect(&DAT_00482580, 0x04000002);
        }
        break;
    case 17:
        if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_00482430, 0x04000002);
            Set_single_package_effect(&DAT_004827b0, 0x08000002);
        }
        break;
    case 18:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
            Set_single_package_effect(&DAT_00482820, 0x02000002);
            Set_single_package_effect(&DAT_00482890, 0x02000002);
        }
        if (DAT_0053e326 == 41) {
            Set_single_package_effect(&DAT_00482c10, 0x01000002);
            Set_single_package_effect(&DAT_00482c80, 0x01000002);
        }
        break;
    case 19:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x04000000, -1);
        }
        if (DAT_0053e326 == 101) {
            Set_single_package_effect(&DAT_00482510, 0x08000002);
        }
        break;
    case 20:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
        }
        if (DAT_0053e326 == 51) {
            Set_single_package_effect(&DAT_00482900, 0x02000002);
            Set_single_package_effect(&DAT_00482970, 0x02000002);
        }
        break;
    case 21:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x08000000, -1);
            Set_single_package_effect(&DAT_00482890, 0x04000002);
        }
        break;
    case 22:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
            Set_single_package_effect(&DAT_00482350, 0x02000002);
            Set_single_package_effect(&DAT_004829e0, 0x08000002);
        }
        break;
    case 23:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x04000000, -1);
        }
        break;
    case 24:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
            Set_single_package_effect(&DAT_00482a50, 0x02000002);
        }
        break;
    case 25:
        if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_00482430, 0x02000002);
            Set_single_package_effect(&DAT_004824a0, 0x02000002);
            Set_single_package_effect(&DAT_00482ac0, 0x02000002);
        }
        break;
    case 26:
        if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_00482580, 0x04000002);
            Set_single_package_effect(&DAT_00482890, 0x04000002);
            Set_single_package_effect(&DAT_00482970, 0x04000002);
            Set_single_package_effect(&DAT_004829e0, 0x04000002);
        }
        break;
    case 27:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
        }
        break;
    case 28:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x08000000, -1);
        }
        break;
    case 29:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x04000000, -1);
            Set_single_package_effect(&DAT_00482580, 0x02000002);
            Set_single_package_effect(&DAT_00482820, 0x02000002);
            Set_single_package_effect(&DAT_00482890, 0x02000002);
            Set_single_package_effect(&DAT_004829e0, 0x02000002);
            Set_single_package_effect(&DAT_00482a50, 0x02000002);
        }
        break;
    case 30:
        if (DAT_0053e326 == 278) {
            Set_single_package_effect(&DAT_00482350, 0x04000002);
            Set_single_package_effect(&DAT_004823c0, 0x04000002);
            Set_single_package_effect(&DAT_00482820, 0x04000002);
            Set_single_package_effect(&DAT_004829e0, 0x04000002);
            Set_single_package_effect(&DAT_00482a50, 0x04000002);
            Set_single_package_effect(&DAT_00482b30, 0x04000002);
        }
        break;
    case 31:
        if (DAT_0053e326 == 121) {
            DAT_004e7490.quit(0x02000000, -1);
            Set_single_package_effect(&DAT_00482580, 0x02000002);
            Set_single_package_effect(&DAT_004827b0, 0x02000002);
            Set_single_package_effect(&DAT_00482890, 0x02000002);
            Set_single_package_effect(&DAT_00482970, 0x02000002);
        }
        break;
    case 32:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x04000000, -1);
            Set_single_package_effect(&DAT_00482350, 0x04000002);
            Set_single_package_effect(&DAT_004823c0, 0x04000002);
            Set_single_package_effect(&DAT_004824a0, 0x04000002);
            Set_single_package_effect(&DAT_004829e0, 0x04000002);
            Set_single_package_effect(&DAT_00482a50, 0x04000002);
        }
        break;
    case 33:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
        }
        break;
    case 34:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x04000000, -1);
            Set_single_package_effect(&DAT_00482ba0, 0x01000002);
        }
        break;
    }
}

#endif
