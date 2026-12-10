class classCTRL {
public:
    char pad0[0x15];
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
};

class EFC_SET_DATA;

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);

extern EFC_SET_DATA DAT_0046ed80;
extern EFC_SET_DATA DAT_0046eca0;
extern EFC_SET_DATA DAT_0046ed10;
extern EFC_SET_DATA DAT_004701e0;
extern EFC_SET_DATA DAT_00470250;
extern EFC_SET_DATA DAT_004702c0;
extern EFC_SET_DATA DAT_00470330;
extern EFC_SET_DATA DAT_004703a0;
extern EFC_SET_DATA DAT_00470410;
extern EFC_SET_DATA DAT_00481e70;
extern EFC_SET_DATA DAT_00481ee0;
extern EFC_SET_DATA DAT_00481f50;

void ctrl1200_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 1:
        if (DAT_0053e326 == 73) {
            Set_single_package_effect(&DAT_004701e0, 2);
            Set_single_package_effect(&DAT_00470250, 2);
            Set_single_package_effect(&DAT_004702c0, 2);
        }
        if (DAT_0053e326 == 113) {
            Set_single_package_effect(&DAT_00470330, 2);
            Set_single_package_effect(&DAT_004703a0, 2);
            Set_single_package_effect(&DAT_00470410, 2);
        }
        break;
    }
}
