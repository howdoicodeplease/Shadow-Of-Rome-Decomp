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

extern EFC_SET_DATA DAT_00472b70;
extern EFC_SET_DATA DAT_00472be0;
extern EFC_SET_DATA DAT_00472c50;
extern EFC_SET_DATA DAT_00472cc0;

void ctrl14_move_main(classCTRL *p)
{
    if (p->m3b0 > DAT_0053e326) {
        DAT_004e7490.quit(0x02000000, -1);
    }
    if (p->m3b0 != DAT_0053e326) {
        switch (DAT_0053e30f) {
        case 7:
            if (DAT_0053e326 == 14) {
                Set_single_package_effect(&DAT_00472b70, 2);
                Set_single_package_effect(&DAT_00472be0, 2);
            }
            if (DAT_0053e326 == 16) {
                Set_single_package_effect(&DAT_00472c50, 2);
                Set_single_package_effect(&DAT_00472cc0, 2);
            }
            break;
        }
    }
    p->m3b0 = DAT_0053e326;
}
