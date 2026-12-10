class classCTRL;

class classEFC_SYS_COMMON {
public:
    void quit(unsigned int, int);
};

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern unsigned char DAT_004e74a5;
extern classEFC_SYS_COMMON DAT_004e7490;

void ctrl2c00_move_main(classCTRL *p)
{
    DAT_004e74a5 = 1;
    switch (DAT_0053e30f) {
    case 2:
        if (DAT_0053e326 == 1) {
            DAT_004e7490.quit(1, -1);
        }
        break;
    }
}
