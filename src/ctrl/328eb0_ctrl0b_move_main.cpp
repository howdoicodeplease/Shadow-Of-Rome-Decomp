class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

class EFC_SET_DATA;

class classCTRL {
public:
    char pad0[0x16];
    unsigned char m16;
    char pad1[0x3b0 - 0x17];
    int m3b0;
};

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern classEFC_SYS_COMMON DAT_004e7490;

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);

extern EFC_SET_DATA DAT_0046c8c0;
extern EFC_SET_DATA DAT_0046c930;
extern EFC_SET_DATA DAT_0046c9a0;
extern EFC_SET_DATA DAT_0046ca10;
extern EFC_SET_DATA DAT_0046ca80;
extern EFC_SET_DATA DAT_0046caf0;
extern EFC_SET_DATA DAT_0046cb60;
extern EFC_SET_DATA DAT_0046cbd0;
extern EFC_SET_DATA DAT_0046cc40;
extern EFC_SET_DATA DAT_0046ccb0;

void ctrl0b_move_main(classCTRL *p)
{
    if (p->m3b0 > DAT_0053e326) {
        DAT_004e7490.quit(0x02000000, -1);
    }
    if (p->m3b0 != DAT_0053e326) {
        switch (DAT_0053e30f) {
        case 3:
            if (DAT_0053e326 == 90) {
                Set_single_package_effect(&DAT_0046ccb0, 0x01000002);
                Set_single_package_effect(&DAT_0046ca10, 0x01000002);
            }
            if (DAT_0053e326 == 100) {
                Set_single_package_effect(&DAT_0046c8c0, 0x02000002);
                Set_single_package_effect(&DAT_0046c930, 0x02000002);
                Set_single_package_effect(&DAT_0046c9a0, 0x02000002);
            }
            break;
        case 4:
            if (DAT_0053e326 == 12) {
                DAT_004e7490.quit(0x02000000, -1);
                p->m16++;
            }
            break;
        case 6:
            if (DAT_0053e326 == 25) {
                Set_single_package_effect(&DAT_0046ca10, 0x02000002);
                Set_single_package_effect(&DAT_0046ca80, 0x02000002);
            }
            if (DAT_0053e326 == 89) {
                Set_single_package_effect(&DAT_0046caf0, 0x02000002);
                Set_single_package_effect(&DAT_0046cb60, 0x02000002);
            }
            if (DAT_0053e326 == 134) {
                Set_single_package_effect(&DAT_0046cbd0, 0x02000002);
                Set_single_package_effect(&DAT_0046cc40, 0x02000002);
            }
            break;
        case 7:
            if (DAT_0053e326 == 62) {
                DAT_004e7490.quit(0x02000000, -1);
                p->m16++;
            }
            break;
        }
    }
    p->m3b0 = DAT_0053e326;
}
