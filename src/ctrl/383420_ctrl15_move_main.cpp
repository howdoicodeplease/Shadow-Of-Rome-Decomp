class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

class EFC_SET_DATA;

class classCTRL {
public:
    char pad[0x3b0];
    int m3b0;
};

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern classEFC_SYS_COMMON DAT_004e7490;

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);
void Set_hit_particle(float *);

extern EFC_SET_DATA DAT_00474bd0;
extern EFC_SET_DATA DAT_00474c40;
void ctrl15_move_main(classCTRL *p)
{
    if (p->m3b0 > DAT_0053e326) {
        DAT_004e7490.quit(0x02000000, -1);
    }
    if (p->m3b0 != DAT_0053e326) {
        switch (DAT_0053e30f) {
        case 2:
          if (DAT_0053e326 == 419) {
            Set_single_package_effect(&DAT_00474bd0, 0x00000002);
            }
                break;
        case 6:
          if (DAT_0053e326 == 68) {
            Set_single_package_effect(&DAT_00474c40, 0x00000002);
            }
                break;
        default:
        break;
                break;
        }
    }
    p->m3b0 = DAT_0053e326;
}
