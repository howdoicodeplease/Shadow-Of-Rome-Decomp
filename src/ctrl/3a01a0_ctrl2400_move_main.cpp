class EFC_SET_DATA;

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern EFC_SET_DATA DAT_00482030;

class classCTRL;

void ctrl2400_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 1:
        if (DAT_0053e326 == 24) {
            Set_single_package_effect(&DAT_00482030, 0x01000002u);
        }
        break;
    }
}
