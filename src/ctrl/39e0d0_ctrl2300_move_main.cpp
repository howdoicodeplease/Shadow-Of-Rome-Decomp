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

extern EFC_SET_DATA DAT_00481e70;
extern EFC_SET_DATA DAT_00481ee0;
extern EFC_SET_DATA DAT_00481f50;

void ctrl2300_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 6:
        if (DAT_0053e326 == 25) {
            Set_single_package_effect(&DAT_00481e70, 0x01000002u);
            Set_single_package_effect(&DAT_00481ee0, 0x02000002u);
            Set_single_package_effect(&DAT_00481f50, 0x02000002u);
        }
        break;
    case 8:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
        }
        break;
    }
}
