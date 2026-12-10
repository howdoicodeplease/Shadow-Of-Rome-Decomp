class EFC_SET_DATA;

class CTRL_FB {
public:
    char pad0[0x4f9];
    unsigned char m4f9;
    unsigned char m4fa;
};

class classCTRL {
public:
    char pad0[0x16];
    unsigned char m16;
    char pad1[0x3b0 - 0x17];
    int m3b0;
};

extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;
extern CTRL_FB *DAT_0053e364;
extern CTRL_FB *DAT_0053e368;
extern CTRL_FB *DAT_0053e36c;
extern CTRL_FB *DAT_0053e370;
extern CTRL_FB *DAT_0053e374;
extern CTRL_FB *DAT_0053e378;

void Set_single_package_effect(EFC_SET_DATA *, unsigned int);

extern EFC_SET_DATA DAT_0046ee00;
extern EFC_SET_DATA DAT_0046ee70;
extern EFC_SET_DATA DAT_0046eee0;
extern EFC_SET_DATA DAT_0046ef50;

void ctrl0f_move_main(classCTRL *p)
{
    if (p->m16 == 0) {
        CTRL_FB *fb;
        fb = DAT_0053e364;
        fb->m4f9 = 1;
        fb->m4fa |= 1;
        fb = DAT_0053e368;
        fb->m4f9 = 1;
        fb->m4fa |= 1;
        fb = DAT_0053e36c;
        fb->m4f9 = 1;
        fb->m4fa &= ~1;
        fb = DAT_0053e370;
        fb->m4f9 = 1;
        fb->m4fa &= ~1;
        fb = DAT_0053e374;
        fb->m4f9 = 1;
        fb->m4fa &= ~1;
        fb = DAT_0053e378;
        fb->m4f9 = 1;
        fb->m4fa &= ~1;
        p->m16++;
    }
    switch (DAT_0053e30f) {
    case 1:
        if (DAT_0053e326 == 633) {
            Set_single_package_effect(&DAT_0046ee00, 0x01000002);
            Set_single_package_effect(&DAT_0046ee70, 0x01000002);
        }
        if (DAT_0053e326 == 640) {
            DAT_0053e364->m4fa &= ~1;
            DAT_0053e368->m4fa &= ~1;
        }
        if (DAT_0053e326 == 884) {
            Set_single_package_effect(&DAT_0046eee0, 0x01000002);
        }
        if (DAT_0053e326 == 900) {
            Set_single_package_effect(&DAT_0046ef50, 0x01000002);
        }
        break;
    case 4:
    case 5:
    case 6:
        break;
    }
}
