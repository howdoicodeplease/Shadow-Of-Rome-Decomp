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

extern EFC_SET_DATA DAT_00470480;
extern EFC_SET_DATA DAT_004704f0;
extern EFC_SET_DATA DAT_00470560;
extern EFC_SET_DATA DAT_004705d0;
extern EFC_SET_DATA DAT_00470640;
extern EFC_SET_DATA DAT_004706b0;
extern EFC_SET_DATA DAT_00470720;
extern EFC_SET_DATA DAT_00470e90;
extern EFC_SET_DATA DAT_00470f00;
extern EFC_SET_DATA DAT_00471050;
extern EFC_SET_DATA DAT_004710c0;
extern EFC_SET_DATA DAT_00470790;
extern EFC_SET_DATA DAT_00470800;
extern EFC_SET_DATA DAT_00470870;
extern EFC_SET_DATA DAT_004708e0;
extern EFC_SET_DATA DAT_00470950;
extern EFC_SET_DATA DAT_004709c0;
extern EFC_SET_DATA DAT_00470a30;
extern EFC_SET_DATA DAT_00470aa0;
extern EFC_SET_DATA DAT_00470b10;
extern EFC_SET_DATA DAT_00470b80;
extern EFC_SET_DATA DAT_00470bf0;
extern EFC_SET_DATA DAT_00470fe0;
extern EFC_SET_DATA DAT_00470c60;
extern EFC_SET_DATA DAT_00470cd0;
extern EFC_SET_DATA DAT_00470d40;
extern EFC_SET_DATA DAT_00470db0;
extern EFC_SET_DATA DAT_00470e20;
extern EFC_SET_DATA DAT_00470f70;
extern EFC_SET_DATA DAT_00471440;
extern EFC_SET_DATA DAT_004714b0;
extern EFC_SET_DATA DAT_00471520;
extern EFC_SET_DATA DAT_00471590;
extern EFC_SET_DATA DAT_00471600;
extern EFC_SET_DATA DAT_00471130;
extern EFC_SET_DATA DAT_004711a0;
extern EFC_SET_DATA DAT_00471210;
extern EFC_SET_DATA DAT_00471280;
extern EFC_SET_DATA DAT_004712f0;
extern EFC_SET_DATA DAT_00471360;
extern EFC_SET_DATA DAT_004713d0;
void ctrl1202_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 4:
      if (DAT_0053e326 == 14) {
        Set_single_package_effect(&DAT_00470480, 0x00000002);
        Set_single_package_effect(&DAT_004704f0, 0x00000002);
        Set_single_package_effect(&DAT_00470560, 0x00000002);
        Set_single_package_effect(&DAT_004705d0, 0x00000002);
        Set_single_package_effect(&DAT_00470640, 0x00000002);
        Set_single_package_effect(&DAT_004706b0, 0x00000002);
        Set_single_package_effect(&DAT_00470720, 0x00000002);
        Set_single_package_effect(&DAT_00470e90, 0x00000002);
        Set_single_package_effect(&DAT_00470f00, 0x00000002);
        }
      if (DAT_0053e326 == 26) {
        Set_single_package_effect(&DAT_00471050, 0x00000002);
        Set_single_package_effect(&DAT_004710c0, 0x00000002);
        }
      if (DAT_0053e326 == 48) {
        Set_single_package_effect(&DAT_00470790, 0x00000002);
        Set_single_package_effect(&DAT_00470800, 0x00000002);
        Set_single_package_effect(&DAT_00470870, 0x00000002);
        Set_single_package_effect(&DAT_004708e0, 0x00000002);
        Set_single_package_effect(&DAT_00470950, 0x00000002);
        Set_single_package_effect(&DAT_004709c0, 0x00000002);
        }
      if (DAT_0053e326 == 62) {
        Set_single_package_effect(&DAT_00470a30, 0x00000002);
        Set_single_package_effect(&DAT_00470aa0, 0x00000002);
        Set_single_package_effect(&DAT_00470b10, 0x00000002);
        Set_single_package_effect(&DAT_00470b80, 0x00000002);
        Set_single_package_effect(&DAT_00470bf0, 0x00000002);
        Set_single_package_effect(&DAT_00470fe0, 0x00000002);
        }
      if (DAT_0053e326 == 78) {
        Set_single_package_effect(&DAT_00470c60, 0x00000002);
        Set_single_package_effect(&DAT_00470cd0, 0x00000002);
        Set_single_package_effect(&DAT_00470d40, 0x00000002);
        }
      if (DAT_0053e326 == 107) {
        Set_single_package_effect(&DAT_00470db0, 0x00000002);
        Set_single_package_effect(&DAT_00470e20, 0x00000002);
        Set_single_package_effect(&DAT_00470f70, 0x00000002);
        }
    break;
    case 6:
      if (DAT_0053e326 == 21) {
        Set_single_package_effect(&DAT_00471440, 0x00000002);
        }
      if (DAT_0053e326 == 67) {
        Set_single_package_effect(&DAT_004714b0, 0x00000002);
        }
      if (DAT_0053e326 == 111) {
        Set_single_package_effect(&DAT_00471520, 0x00000002);
        }
      if (DAT_0053e326 == 155) {
        Set_single_package_effect(&DAT_00471590, 0x00000002);
        }
      if (DAT_0053e326 == 202) {
        Set_single_package_effect(&DAT_00471600, 0x00000002);
        }
    break;
    case 14:
      if (DAT_0053e326 == 50) {
        Set_single_package_effect(&DAT_00471130, 0x00000002);
        }
    break;
    case 15:
      if (DAT_0053e326 == 14) {
        Set_single_package_effect(&DAT_004711a0, 0x00000002);
        Set_single_package_effect(&DAT_00471210, 0x00000002);
        }
      if (DAT_0053e326 == 25) {
        Set_single_package_effect(&DAT_00471280, 0x00000002);
        Set_single_package_effect(&DAT_004712f0, 0x00000002);
        Set_single_package_effect(&DAT_00471360, 0x00000002);
        Set_single_package_effect(&DAT_004713d0, 0x00000002);
        }
    break;
    case 99:
    break;
    break;
    default:
    break;
    break;
    }
}
