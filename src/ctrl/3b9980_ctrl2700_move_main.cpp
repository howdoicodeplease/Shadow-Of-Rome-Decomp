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

void ctrl2700_move_main(classCTRL *p)
{
    DAT_004e74a5 = 1;
    switch (DAT_0053e30f) {
    case 1:
        DAT_004e74a5 = 0;
        if (DAT_0053e326 == 282) {
            Set_hit_particle(&DAT_00484a20);
        }
        break;
    case 3:
        if (DAT_0053e326 == 15) {
            Set_hit_particle(&DAT_00484a30);
        }
        if (DAT_0053e326 == 37) {
            Set_hit_particle(&DAT_00484a40);
        }
        break;
    case 22:
        DAT_004e74a5 = 0;
        if (DAT_0053e326 == 36) {
            Set_hit_particle(&DAT_00484a50);
        }
        break;
    }
}
