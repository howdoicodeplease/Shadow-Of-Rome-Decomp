extern "C" int retail_spr_gp_disp__12classANM_SPRFUiUiiiiiUiiiUs(void*, int, int, int, int, int, int, int, int, int, int);
extern unsigned char DAT_004ffb00;

void throw_cursor_disp(unsigned char type, unsigned char lock)
{
    unsigned int uVar1;
    if ((*(unsigned int*)0x4ea16c & 0x8000000) == 0) {
        if ((type == 0) && lock) {
            uVar1 = 0xff;
        }
        else {
            uVar1 = 0x7f7f7f;
        }
        retail_spr_gp_disp__12classANM_SPRFUiUiiiiiUiiiUs((void*)(&DAT_004ffb00), (int)(type + 0x3d), (int)(0x14), (int)(0x1000), (int)(0xe00), (int)(0xfffff9), (int)(2), (int)(uVar1 | 0x80000000), (int)(0x100), (int)(0x100), (int)(0));
    }
    return;
}
