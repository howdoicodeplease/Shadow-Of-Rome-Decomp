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

extern EFC_SET_DATA DAT_004812a0;
extern EFC_SET_DATA DAT_00481310;
extern EFC_SET_DATA DAT_00481380;
extern EFC_SET_DATA DAT_004813f0;
extern EFC_SET_DATA DAT_00481460;
extern EFC_SET_DATA DAT_004814d0;
extern EFC_SET_DATA DAT_00481540;
extern EFC_SET_DATA DAT_004815b0;
extern EFC_SET_DATA DAT_00481620;
extern EFC_SET_DATA DAT_00481690;
extern EFC_SET_DATA DAT_00481700;
extern EFC_SET_DATA DAT_00481770;
extern EFC_SET_DATA DAT_004817e0;
extern EFC_SET_DATA DAT_00481850;
extern EFC_SET_DATA DAT_004818c0;
extern EFC_SET_DATA DAT_00481930;
extern EFC_SET_DATA DAT_004819a0;
void ctrl2200_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 2:
      if (DAT_0053e326 == 54) {
        Set_single_package_effect(&DAT_004812a0, 0x01000002);
        }
    break;
    case 3:
      if (DAT_0053e326 == 46) {
        Set_single_package_effect(&DAT_00481310, 0x01000002);
        Set_single_package_effect(&DAT_00481380, 0x02000002);
        }
    break;
    case 5:
      if (DAT_0053e326 == 1) {
        DAT_004e7490.quit(0x02000000, -1);
        }
      if (DAT_0053e326 == 16) {
        Set_single_package_effect(&DAT_004813f0, 0x01000002);
        }
      if (DAT_0053e326 == 29) {
        Set_single_package_effect(&DAT_00481460, 0x01000002);
        Set_single_package_effect(&DAT_004814d0, 0x01000002);
        Set_single_package_effect(&DAT_00481540, 0x01000002);
        }
    break;
    case 7:
      if (DAT_0053e326 == 14) {
        Set_single_package_effect(&DAT_004815b0, 0x01000002);
        }
      if (DAT_0053e326 == 59) {
        Set_single_package_effect(&DAT_004815b0, 0x01000002);
        }
    break;
    case 8:
      if (DAT_0053e326 == 10) {
        Set_single_package_effect(&DAT_00481620, 0x01000002);
        }
    break;
    case 9:
      if (DAT_0053e326 == 43) {
        Set_single_package_effect(&DAT_00481690, 0x01000002);
        }
      if (DAT_0053e326 == 74) {
        Set_single_package_effect(&DAT_00481700, 0x01000002);
        }
      if (DAT_0053e326 == 108) {
        Set_single_package_effect(&DAT_00481770, 0x01000002);
        }
    break;
    case 11:
      if (DAT_0053e326 == 30) {
        Set_single_package_effect(&DAT_004817e0, 0x01000002);
        Set_single_package_effect(&DAT_00481850, 0x01000002);
        Set_single_package_effect(&DAT_004818c0, 0x01000002);
        Set_single_package_effect(&DAT_00481930, 0x01000002);
        Set_single_package_effect(&DAT_004819a0, 0x01000002);
        }
    break;
    default:
    break;
    break;
    }
}
