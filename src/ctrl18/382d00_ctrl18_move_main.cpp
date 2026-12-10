// Recovered from ctrl18.cpp: ctrl18_move_main at 0x382d00, 1612 bytes.
// ctrl18_move_main: cut effect table with Set_hit_particle, generated (3a1560/gen.py + mkctrl.py)

#ifndef RECOVERED_CTRL18_MOVE_MAIN_CPP
#define RECOVERED_CTRL18_MOVE_MAIN_CPP

class EFC_SET_DATA;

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
extern classEFC_SYS_COMMON DAT_004e7490;

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);
void Set_hit_particle(float *);

extern EFC_SET_DATA DAT_00473b60;
extern EFC_SET_DATA DAT_00473bd0;
extern EFC_SET_DATA DAT_00473c40;
extern EFC_SET_DATA DAT_00473cb0;
extern EFC_SET_DATA DAT_00473d20;
extern EFC_SET_DATA DAT_00473d90;
extern EFC_SET_DATA DAT_00473e00;
extern EFC_SET_DATA DAT_00473e70;
extern EFC_SET_DATA DAT_00473ee0;
extern EFC_SET_DATA DAT_00473f50;
extern EFC_SET_DATA DAT_00473fc0;
extern EFC_SET_DATA DAT_00474030;
extern EFC_SET_DATA DAT_004740a0;
extern EFC_SET_DATA DAT_00474110;
extern EFC_SET_DATA DAT_00474180;
extern EFC_SET_DATA DAT_004741f0;
extern EFC_SET_DATA DAT_00474260;
extern EFC_SET_DATA DAT_004742d0;
extern EFC_SET_DATA DAT_00474340;
extern EFC_SET_DATA DAT_004743b0;
extern EFC_SET_DATA DAT_00474420;
extern EFC_SET_DATA DAT_00474490;
extern EFC_SET_DATA DAT_00474500;
extern EFC_SET_DATA DAT_00474570;
extern EFC_SET_DATA DAT_004745e0;
extern EFC_SET_DATA DAT_00474650;
extern EFC_SET_DATA DAT_004746c0;
extern EFC_SET_DATA DAT_00474730;
extern EFC_SET_DATA DAT_004747a0;
extern EFC_SET_DATA DAT_00474810;
extern EFC_SET_DATA DAT_00474880;
extern EFC_SET_DATA DAT_004748f0;
extern EFC_SET_DATA DAT_00474960;
extern EFC_SET_DATA DAT_004749d0;
extern EFC_SET_DATA DAT_00474a40;
extern EFC_SET_DATA DAT_00474ab0;
extern float DAT_00474b20;
extern float DAT_00474b30;
extern float DAT_00474b40;
extern float DAT_00474b50;
extern float DAT_00474b60;
extern float DAT_00474b70;
extern float DAT_00474b80;
extern float DAT_00474b90;
extern float DAT_00474ba0;
extern float DAT_00474bb0;

void ctrl18_move_main(classCTRL *pCtrl)
{
    if (pCtrl->mFree[0] > DAT_0053e326)
        DAT_004e7490.quit(0x01000000, -1);
    if (pCtrl->mFree[0] != DAT_0053e326) {
        switch (DAT_0053e30f) {
        case 1:
            if (DAT_0053e326 == 1) {
                Set_single_package_effect(&DAT_00473b60, 0x01000002);
                Set_single_package_effect(&DAT_00473bd0, 0x02000002);
            }
            break;
        case 2:
            if (DAT_0053e326 == 15) {
                Set_hit_particle(&DAT_00474b20);
            }
            break;
        case 3:
            if (DAT_0053e326 == 1) {
                DAT_004e7490.quit(0x02000000, -1);
                Set_single_package_effect(&DAT_00473c40, 0x04000002);
                Set_single_package_effect(&DAT_00473cb0, 0x04000002);
            }
            break;
        case 5:
            if (DAT_0053e326 == 1) {
                DAT_004e7490.quit(0x04000000, -1);
                Set_single_package_effect(&DAT_00473d20, 0x01000002);
                Set_single_package_effect(&DAT_00473d90, 0x02000002);
                Set_single_package_effect(&DAT_00473e00, 0x02000002);
                Set_single_package_effect(&DAT_00473e70, 0x02000002);
                Set_single_package_effect(&DAT_00473ee0, 0x02000002);
                Set_single_package_effect(&DAT_00473f50, 0x02000002);
                Set_single_package_effect(&DAT_00473fc0, 0x02000002);
                Set_single_package_effect(&DAT_00474030, 0x02000002);
                Set_single_package_effect(&DAT_004740a0, 0x02000002);
            }
            if (DAT_0053e326 == 4) {
                Set_hit_particle(&DAT_00474b30);
            }
            break;
        case 6:
            if (DAT_0053e326 == 1) {
                Set_single_package_effect(&DAT_00474180, 0x04000002);
            }
            if (DAT_0053e326 == 67) {
                Set_hit_particle(&DAT_00474b40);
            }
            if (DAT_0053e326 == 123) {
                Set_hit_particle(&DAT_00474bb0);
            }
            break;
        case 7:
            if (DAT_0053e326 == 1) {
                DAT_004e7490.quit(0x02000000, -1);
                Set_single_package_effect(&DAT_00474110, 0x01000002);
                Set_single_package_effect(&DAT_004741f0, 0x01000002);
                Set_single_package_effect(&DAT_00474260, 0x01000002);
            }
            if (DAT_0053e326 == 217) {
                Set_single_package_effect(&DAT_004742d0, 0x01000002);
                Set_single_package_effect(&DAT_00474340, 0x01000002);
            }
            if (DAT_0053e326 == 231) {
                Set_single_package_effect(&DAT_004743b0, 0x01000002);
            }
            if (DAT_0053e326 == 100) {
                Set_hit_particle(&DAT_00474b50);
            }
            if (DAT_0053e326 == 213) {
                Set_hit_particle(&DAT_00474b60);
            }
            if (DAT_0053e326 == 267) {
                Set_hit_particle(&DAT_00474b70);
            }
            break;
        case 8:
            if (DAT_0053e326 == 1) {
                DAT_004e7490.quit(0x04000000, -1);
                Set_single_package_effect(&DAT_00474420, 0x01000002);
                Set_single_package_effect(&DAT_004746c0, 0x02000002);
                Set_single_package_effect(&DAT_00474730, 0x02000002);
                Set_single_package_effect(&DAT_004747a0, 0x02000002);
                Set_single_package_effect(&DAT_00474810, 0x02000002);
                Set_single_package_effect(&DAT_00474880, 0x02000002);
            }
            if (DAT_0053e326 == 11) {
                Set_single_package_effect(&DAT_00474490, 0x01000002);
                Set_single_package_effect(&DAT_00474500, 0x01000002);
                Set_single_package_effect(&DAT_004745e0, 0x01000002);
            }
            if (DAT_0053e326 == 25) {
                Set_single_package_effect(&DAT_00474570, 0x01000002);
            }
            if (DAT_0053e326 == 30) {
                Set_single_package_effect(&DAT_00474650, 0x01000002);
            }
            break;
        case 9:
            if (DAT_0053e326 == 1) {
                Set_single_package_effect(&DAT_004748f0, 0x04000002);
                Set_single_package_effect(&DAT_00474960, 0x04000002);
                Set_single_package_effect(&DAT_004749d0, 0x04000002);
            }
            if (DAT_0053e326 == 43) {
                Set_hit_particle(&DAT_00474b80);
            }
            if (DAT_0053e326 == 422) {
                Set_hit_particle(&DAT_00474b90);
            }
            break;
        case 10:
            if (DAT_0053e326 == 1) {
                DAT_004e7490.quit(0x02000000, -1);
                Set_single_package_effect(&DAT_00474a40, 0x02000002);
                Set_single_package_effect(&DAT_00474ab0, 0x02000002);
            }
            break;
        case 11:
            if (DAT_0053e326 == 1) {
                DAT_004e7490.quit(0x04000000, -1);
            }
            break;
        case 12:
            if (DAT_0053e326 == 15) {
                Set_hit_particle(&DAT_00474ba0);
            }
            break;
        case 14:
            if (DAT_0053e326 == 1) {
                DAT_004e7490.quit(0x02000000, -1);
            }
            break;
        }
    }
    pCtrl->mFree[0] = DAT_0053e326;
}

#endif
