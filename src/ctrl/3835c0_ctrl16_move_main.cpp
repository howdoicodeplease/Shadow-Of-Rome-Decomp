class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

class EFC_SET_DATA;

class classCTRL {
public:
    char pad[0x3b0];
    int m3b0;
};

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern classEFC_SYS_COMMON DAT_004e7490;

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);
void Set_hit_particle(float *);

extern EFC_SET_DATA DAT_00474cc0;
extern EFC_SET_DATA DAT_00474d30;
extern EFC_SET_DATA DAT_00474da0;
extern EFC_SET_DATA DAT_00474e10;
extern EFC_SET_DATA DAT_00474e80;
extern EFC_SET_DATA DAT_00474ef0;
extern EFC_SET_DATA DAT_00474f60;
extern EFC_SET_DATA DAT_00474fd0;
extern EFC_SET_DATA DAT_00475040;
extern EFC_SET_DATA DAT_004750b0;
extern EFC_SET_DATA DAT_00475120;
extern EFC_SET_DATA DAT_00475190;
void ctrl16_move_main(classCTRL *p)
{
    if (p->m3b0 > DAT_0053e326) {
        DAT_004e7490.quit(0x02000000, -1);
    }
    if (p->m3b0 != DAT_0053e326) {
        switch (DAT_0053e30f) {
        case 6:
          if (DAT_0053e326 == 95) {
            Set_single_package_effect(&DAT_00474cc0, 0x02000002);
            }
          if (DAT_0053e326 == 109) {
            Set_single_package_effect(&DAT_00474d30, 0x02000002);
            }
                break;
        case 7:
          if (DAT_0053e326 == 16) {
            Set_single_package_effect(&DAT_00474da0, 0x02000002);
            }
          if (DAT_0053e326 == 19) {
            Set_single_package_effect(&DAT_00474e10, 0x02000002);
            }
          if (DAT_0053e326 == 68) {
            Set_single_package_effect(&DAT_00474e80, 0x02000002);
            }
          if (DAT_0053e326 == 80) {
            Set_single_package_effect(&DAT_00474ef0, 0x02000002);
            }
          if (DAT_0053e326 == 83) {
            Set_single_package_effect(&DAT_00474f60, 0x02000002);
            }
          if (DAT_0053e326 == 92) {
            Set_single_package_effect(&DAT_00474fd0, 0x02000002);
            }
          if (DAT_0053e326 == 94) {
            Set_single_package_effect(&DAT_00475040, 0x02000002);
            }
          if (DAT_0053e326 == 100) {
            Set_single_package_effect(&DAT_004750b0, 0x02000002);
            }
          if (DAT_0053e326 == 102) {
            Set_single_package_effect(&DAT_00475120, 0x02000002);
            }
                break;
        case 15:
          if (DAT_0053e326 == 38) {
            Set_single_package_effect(&DAT_00475190, 0x02000002);
            }
                break;
        default:
        break;
                break;
        }
    }
    p->m3b0 = DAT_0053e326;
}
