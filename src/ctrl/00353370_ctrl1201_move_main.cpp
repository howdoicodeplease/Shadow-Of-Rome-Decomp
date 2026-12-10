class classCTRL;
class EFC_SET_DATA;
class classOBJ_MODEL;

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

extern EFC_SET_DATA DAT_00471c20;
extern EFC_SET_DATA DAT_00471670;
extern EFC_SET_DATA DAT_004716e0;
extern EFC_SET_DATA DAT_00471750;
extern EFC_SET_DATA DAT_004717c0;
extern EFC_SET_DATA DAT_00471830;
extern EFC_SET_DATA DAT_004718a0;
extern EFC_SET_DATA DAT_00471910;
extern EFC_SET_DATA DAT_00471980;
extern EFC_SET_DATA DAT_004719f0;
extern EFC_SET_DATA DAT_00471a60;
extern EFC_SET_DATA DAT_00471ad0;
extern EFC_SET_DATA DAT_00471b40;
extern EFC_SET_DATA DAT_00471bb0;
extern EFC_SET_DATA DAT_00471c90;
extern EFC_SET_DATA DAT_00471d00;
extern EFC_SET_DATA DAT_00471d70;
extern EFC_SET_DATA DAT_00471de0;
extern EFC_SET_DATA DAT_00471e50;
extern EFC_SET_DATA DAT_00471ec0;
extern EFC_SET_DATA DAT_00471f30;
extern EFC_SET_DATA DAT_00471fa0;
extern EFC_SET_DATA DAT_00472010;
extern EFC_SET_DATA DAT_00472080;
extern EFC_SET_DATA DAT_004720f0;
extern EFC_SET_DATA DAT_00472160;
extern EFC_SET_DATA DAT_004721d0;
extern EFC_SET_DATA DAT_00472240;
extern EFC_SET_DATA DAT_004722b0;
extern EFC_SET_DATA DAT_00472320;
extern EFC_SET_DATA DAT_00472390;
void ctrl1201_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 1:
      if (DAT_0053e326 == 18) {
        Set_single_package_effect(&DAT_00471c20, 0x02000001);
        }
      if (DAT_0053e326 == 1) {
        Set_single_package_effect(&DAT_00471670, 0x02000001);
        Set_single_package_effect(&DAT_004716e0, 0x02000001);
        Set_single_package_effect(&DAT_00471750, 0x02000001);
        Set_single_package_effect(&DAT_004717c0, 0x02000001);
        Set_single_package_effect(&DAT_00471830, 0x02000001);
        Set_single_package_effect(&DAT_004718a0, 0x02000001);
        Set_single_package_effect(&DAT_00471910, 0x02000001);
        Set_single_package_effect(&DAT_00471980, 0x02000001);
        Set_single_package_effect(&DAT_004719f0, 0x02000001);
        Set_single_package_effect(&DAT_00471a60, 0x02000001);
        Set_single_package_effect(&DAT_00471ad0, 0x02000001);
        Set_single_package_effect(&DAT_00471b40, 0x02000001);
        Set_single_package_effect(&DAT_00471bb0, 0x02000001);
        Set_single_package_effect(&DAT_00471c90, 0x02000001);
        Set_single_package_effect(&DAT_00471d00, 0x02000001);
        Set_single_package_effect(&DAT_00471d70, 0x02000001);
        Set_single_package_effect(&DAT_00471de0, 0x02000001);
        Set_single_package_effect(&DAT_00471e50, 0x02000001);
        Set_single_package_effect(&DAT_00471ec0, 0x02000001);
        Set_single_package_effect(&DAT_00471f30, 0x02000001);
        Set_single_package_effect(&DAT_00471fa0, 0x02000001);
        Set_single_package_effect(&DAT_00472010, 0x02000001);
        Set_single_package_effect(&DAT_00472080, 0x02000001);
        Set_single_package_effect(&DAT_004720f0, 0x02000001);
        Set_single_package_effect(&DAT_00472160, 0x02000001);
        Set_single_package_effect(&DAT_004721d0, 0x02000001);
        Set_single_package_effect(&DAT_00472240, 0x02000001);
        Set_single_package_effect(&DAT_004722b0, 0x02000001);
        Set_single_package_effect(&DAT_00472320, 0x02000001);
        Set_single_package_effect(&DAT_00472390, 0x02000001);
        }
    break;
    default:
    break;
    break;
    }
}
