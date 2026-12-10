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

extern EFC_SET_DATA DAT_00482cf0;
extern EFC_SET_DATA DAT_00482d60;
extern EFC_SET_DATA DAT_00482dd0;
extern EFC_SET_DATA DAT_00482e40;
extern EFC_SET_DATA DAT_00482eb0;
extern EFC_SET_DATA DAT_00482f20;
extern EFC_SET_DATA DAT_00482f90;
extern EFC_SET_DATA DAT_00483000;
extern EFC_SET_DATA DAT_00483070;
extern EFC_SET_DATA DAT_004830e0;
extern float DAT_00483150;
extern float DAT_00483160;
extern float DAT_00483170;
extern float DAT_00483180;
extern float DAT_00483190;
extern float DAT_004831a0;
extern float DAT_004831b0;
void ctrl2501_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 31:
      if (DAT_0053e326 == 201) {
        Set_single_package_effect(&DAT_00482cf0, 0x01000002);
        Set_single_package_effect(&DAT_00482d60, 0x02000002);
        Set_single_package_effect(&DAT_00482dd0, 0x01000002);
        Set_single_package_effect(&DAT_00482e40, 0x01000002);
        Set_single_package_effect(&DAT_00482eb0, 0x02000002);
        Set_single_package_effect(&DAT_00482f20, 0x01000002);
        Set_single_package_effect(&DAT_00482f90, 0x02000002);
        Set_single_package_effect(&DAT_00483000, 0x02000002);
        Set_single_package_effect(&DAT_00483070, 0x01000002);
        Set_single_package_effect(&DAT_004830e0, 0x02000002);
        }
    break;
    case 33:
      if (DAT_0053e326 == 192) {
        DAT_004e7490.quit(0x02000000, -1);
        }
    break;
    case 34:
      if (DAT_0053e326 == 32) {
        Set_hit_particle(&DAT_00483150);
        }
    break;
    case 36:
      if (DAT_0053e326 == 11) {
        Set_hit_particle(&DAT_00483160);
        }
      if (DAT_0053e326 == 42) {
        Set_hit_particle(&DAT_00483170);
        }
      if (DAT_0053e326 == 68) {
        Set_hit_particle(&DAT_00483180);
        }
      if (DAT_0053e326 == 96) {
        Set_hit_particle(&DAT_00483190);
        }
    break;
    case 38:
      if (DAT_0053e326 == 74) {
        Set_hit_particle(&DAT_004831a0);
        }
      if (DAT_0053e326 == 138) {
        Set_hit_particle(&DAT_004831b0);
        }
    break;
    default:
    break;
    break;
    }
}
