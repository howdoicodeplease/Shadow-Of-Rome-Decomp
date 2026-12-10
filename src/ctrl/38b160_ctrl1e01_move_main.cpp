class classCTRL;

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern unsigned char DAT_004e74a5;

void ctrl1e01_move_main(classCTRL *p)
{
    switch (DAT_0053e30f) {
    case 1:
        if (DAT_0053e326 == 1) {
            DAT_004e74a5 = 2;
        }
        break;
    case 2:
        if (DAT_0053e326 == 1) {
            DAT_004e74a5 = 9;
        }
        break;
    case 5:
        if (DAT_0053e326 == 1) {
            DAT_004e74a5 = 12;
        }
        break;
    case 6:
        if (DAT_0053e326 == 1) {
            DAT_004e74a5 = 5;
        }
        break;
    default:
        DAT_004e74a5 = 0;
        break;
    }
}
