class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

class EFC_SET_DATA;
class classOBJ_MODEL;

class classCTRL;

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern classEFC_SYS_COMMON DAT_004e7490;

void Set_obj_package_effect(EFC_SET_DATA **, classOBJ_MODEL *, float *,
                            unsigned char, unsigned char, unsigned int);

extern EFC_SET_DATA *DAT_0047dff0;
extern float DAT_0047e000;
extern classOBJ_MODEL *DAT_0053e34c;

void ctrl1e02_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 1:
        if (DAT_0053e326 == 1) {
            Set_obj_package_effect(&DAT_0047dff0, DAT_0053e34c, &DAT_0047e000,
                                   0, 1, 0x02000002u);
        }
        break;
    case 5:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
            Set_obj_package_effect(&DAT_0047dff0, DAT_0053e34c, &DAT_0047e000,
                                   0, 1, 0x02000002u);
        }
        break;
    case 7:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
        }
        break;
    case 9:
        if (DAT_0053e326 == 1) {
            Set_obj_package_effect(&DAT_0047dff0, DAT_0053e34c, &DAT_0047e000,
                                   0, 1, 0x02000002u);
        }
        break;
    }
}
