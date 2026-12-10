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

extern EFC_SET_DATA DAT_0046fe60;
extern EFC_SET_DATA DAT_0046fed0;
extern EFC_SET_DATA DAT_0046ff40;
extern EFC_SET_DATA DAT_0046ffb0;
extern EFC_SET_DATA DAT_00470020;
extern EFC_SET_DATA DAT_00470090;
void ctrl11_move_main(classCTRL *p)
{
    if (p->m3b0 > DAT_0053e326) {
        DAT_004e7490.quit(0x02000000, -1);
    }
    if (p->m3b0 != DAT_0053e326) {
        switch (DAT_0053e30f) {
        case 11:
          if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_0046fe60, 0x02000002);
            Set_single_package_effect(&DAT_0046fed0, 0x02000002);
            }
          if (DAT_0053e326 == 1) {
            Set_single_package_effect(&DAT_0046ff40, 0x02000003);
            Set_single_package_effect(&DAT_0046ffb0, 0x02000003);
            }
          if (DAT_0053e326 == 61) {
            Set_single_package_effect(&DAT_00470020, 0x02000002);
            Set_single_package_effect(&DAT_00470090, 0x02000002);
            }
                break;
        case 12:
          if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(0x02000000, -1);
            }
                break;
        default:
        break;
                break;
        }
    }
    p->m3b0 = DAT_0053e326;
}
