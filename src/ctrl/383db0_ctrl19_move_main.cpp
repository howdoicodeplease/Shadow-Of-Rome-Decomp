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

extern EFC_SET_DATA DAT_00475b50;
extern EFC_SET_DATA DAT_00475bc0;
extern EFC_SET_DATA DAT_00475c30;
extern EFC_SET_DATA DAT_00475ca0;
extern EFC_SET_DATA DAT_00475d10;
extern EFC_SET_DATA DAT_00475d80;
void ctrl19_move_main(classCTRL *p)
{
    if (p->m3b0 > DAT_0053e326) {
        DAT_004e7490.quit(0x01000000, -1);
    }
    if (p->m3b0 != DAT_0053e326) {
        switch (DAT_0053e30f) {
        case 7:
          if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_00475b50, 0x01000002);
            Set_single_package_effect(&DAT_00475bc0, 0x01000002);
            Set_single_package_effect(&DAT_00475c30, 0x01000002);
            }
                break;
        case 4:
        case 8:
        case 12:
        case 15:
        case 17:
          if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_00475ca0, 0x01000002);
            Set_single_package_effect(&DAT_00475d10, 0x01000002);
            Set_single_package_effect(&DAT_00475d80, 0x01000002);
            }
                break;
        default:
        break;
                break;
        }
    }
    p->m3b0 = DAT_0053e326;
}
