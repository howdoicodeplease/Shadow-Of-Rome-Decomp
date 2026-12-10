class classCTRL;

class EFC_SET_DATA;

class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern unsigned char DAT_004e74a5;
extern classEFC_SYS_COMMON DAT_004e7490;

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);
void Set_hit_particle(float *);

extern EFC_SET_DATA DAT_0047e040;
extern EFC_SET_DATA DAT_0047e0b0;
extern EFC_SET_DATA DAT_0047e190;
extern EFC_SET_DATA DAT_0047e120;
extern EFC_SET_DATA DAT_0047e200;
extern float DAT_00484a20;
extern float DAT_00484a30;
extern float DAT_00484a40;
extern float DAT_00484a50;

void ctrl1f00_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 21:
        if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_0047e040, 0x02000002u);
        }
        break;
    case 23:
        if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_0047e0b0, 0x01000002u);
            Set_single_package_effect(&DAT_0047e190, 0x01000002u);
            DAT_004e7490.quit(0x02000000, -1);
        }
        break;
    case 24:
        if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_0047e120, 0x01000002u);
            Set_single_package_effect(&DAT_0047e200, 0x01000002u);
        }
        break;
    }
}
