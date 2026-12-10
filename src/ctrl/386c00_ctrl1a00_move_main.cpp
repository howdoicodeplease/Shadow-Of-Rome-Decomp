class classCTRL;
class EFC_SET_DATA;

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern EFC_SET_DATA DAT_004777c0;
extern EFC_SET_DATA DAT_00477830;
extern EFC_SET_DATA DAT_004778a0;
extern EFC_SET_DATA DAT_0047e280;
extern EFC_SET_DATA DAT_0047e2f0;
extern EFC_SET_DATA DAT_0047e360;

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);

void ctrl1a00_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 9:
        if (DAT_0053e326 == 51) {
            Set_single_package_effect(&DAT_004777c0, 0x01000002u);
            Set_single_package_effect(&DAT_00477830, 0x01000002u);
        }
        if (DAT_0053e326 == 420) {
            Set_single_package_effect(&DAT_004778a0, 0x01000002u);
        }
        break;
    }
}
