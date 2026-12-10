class classCTRL;
class EFC_SET_DATA;
class classOBJ_MODEL;

class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern classEFC_SYS_COMMON DAT_004e7490;

void Set_obj_package_effect(EFC_SET_DATA **, classOBJ_MODEL *, float *,
                            unsigned char, unsigned char, unsigned int);

extern EFC_SET_DATA *DAT_0047dff0;
extern float DAT_0047e000;
extern classOBJ_MODEL *DAT_0053e34c;

void ctrl1e00_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 3:
        if (DAT_0053e326 == 1) {
            Set_obj_package_effect(&DAT_0047dff0, DAT_0053e34c, &DAT_0047e000,
                                   0, 1, 0x02000002u);
        }
        break;
    case 8:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
            Set_obj_package_effect(&DAT_0047dff0, DAT_0053e34c, &DAT_0047e000,
                                   0, 1, 0x02000002u);
        }
        break;
    }
}
