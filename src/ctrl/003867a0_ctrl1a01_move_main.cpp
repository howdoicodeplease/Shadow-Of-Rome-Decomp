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

extern EFC_SET_DATA DAT_00477910;
extern EFC_SET_DATA DAT_00477980;
extern EFC_SET_DATA DAT_004779f0;
extern EFC_SET_DATA DAT_00477a60;
extern EFC_SET_DATA DAT_00477ad0;
extern EFC_SET_DATA DAT_00477b40;
extern EFC_SET_DATA DAT_00477bb0;
extern EFC_SET_DATA DAT_00477c20;
extern EFC_SET_DATA DAT_00477c90;
extern EFC_SET_DATA DAT_00477d00;
extern EFC_SET_DATA DAT_00477d70;
extern EFC_SET_DATA DAT_00477de0;
extern EFC_SET_DATA DAT_00477e50;
extern EFC_SET_DATA DAT_00477ec0;
extern EFC_SET_DATA DAT_00477f30;
extern EFC_SET_DATA DAT_00477fa0;
extern EFC_SET_DATA DAT_00478010;
extern EFC_SET_DATA DAT_00478080;
extern EFC_SET_DATA DAT_004780f0;
extern EFC_SET_DATA DAT_00478160;
extern EFC_SET_DATA DAT_004781d0;
extern EFC_SET_DATA DAT_00478240;
extern EFC_SET_DATA DAT_004782b0;
extern EFC_SET_DATA DAT_00478320;
extern EFC_SET_DATA DAT_00478400;
extern EFC_SET_DATA DAT_00478390;
extern EFC_SET_DATA DAT_00478470;
extern EFC_SET_DATA DAT_004784e0;
extern EFC_SET_DATA DAT_00478550;
extern EFC_SET_DATA DAT_004785c0;
void ctrl1a01_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 4:
      if (DAT_0053e326 == 1) {
        Set_single_package_effect(&DAT_00477910, 0x01000002);
        Set_single_package_effect(&DAT_00477980, 0x01000002);
        }
      if (DAT_0053e326 == 50) {
        Set_single_package_effect(&DAT_004779f0, 0x01000002);
        }
      if (DAT_0053e326 == 84) {
        Set_single_package_effect(&DAT_00477a60, 0x01000002);
        Set_single_package_effect(&DAT_00477ad0, 0x01000002);
        }
      if (DAT_0053e326 == 93) {
        Set_single_package_effect(&DAT_00477b40, 0x01000002);
        Set_single_package_effect(&DAT_00477bb0, 0x01000002);
        }
      if (DAT_0053e326 == 94) {
        Set_single_package_effect(&DAT_00477c20, 0x01000002);
        }
    break;
    case 7:
      if (DAT_0053e326 == 8) {
        Set_single_package_effect(&DAT_00477c90, 0x02000002);
        }
    break;
    case 8:
    break;
    break;
    case 9:
      if (DAT_0053e326 == 1) {
        Set_single_package_effect(&DAT_00477d00, 0x01000002);
        Set_single_package_effect(&DAT_00477d70, 0x01000002);
        Set_single_package_effect(&DAT_00477de0, 0x01000002);
        Set_single_package_effect(&DAT_00477e50, 0x01000002);
        DAT_004e7490.quit(0x02000000, -1);
        }
      if (DAT_0053e326 == 21) {
        Set_single_package_effect(&DAT_00477ec0, 0x01000002);
        Set_single_package_effect(&DAT_00477f30, 0x01000002);
        Set_single_package_effect(&DAT_00477fa0, 0x01000002);
        }
    break;
    case 10:
      if (DAT_0053e326 == 1) {
        Set_single_package_effect(&DAT_00478010, 0x01000002);
        Set_single_package_effect(&DAT_00478080, 0x01000002);
        Set_single_package_effect(&DAT_004780f0, 0x01000002);
        Set_single_package_effect(&DAT_00478160, 0x01000002);
        }
    break;
    case 11:
      if (DAT_0053e326 == 59) {
        Set_single_package_effect(&DAT_004781d0, 0x01000002);
        Set_single_package_effect(&DAT_00478240, 0x01000002);
        Set_single_package_effect(&DAT_004782b0, 0x01000002);
        }
      if (DAT_0053e326 == 186) {
        Set_single_package_effect(&DAT_00478320, 0x04000002);
        Set_single_package_effect(&DAT_00478400, 0x04000002);
        Set_single_package_effect(&DAT_00478390, 0x02000002);
        }
    break;
    case 12:
    break;
    break;
    case 13:
      if (DAT_0053e326 == 1) {
        DAT_004e7490.quit(0x04000000, -1);
        }
    break;
    case 14:
      if (DAT_0053e326 == 1) {
        DAT_004e7490.quit(0x02000000, -1);
        }
    break;
    case 19:
      if (DAT_0053e326 == 116) {
        Set_single_package_effect(&DAT_00478470, 0x01000002);
        Set_single_package_effect(&DAT_004784e0, 0x01000002);
        Set_single_package_effect(&DAT_00478550, 0x01000002);
        Set_single_package_effect(&DAT_004785c0, 0x01000002);
        }
    break;
    default:
    break;
    break;
    }
}
