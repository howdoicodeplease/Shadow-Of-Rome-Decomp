extern "C" int retail_pl_hide_ck_common01__FP11classPLAYER(void*);
extern "C" int retail_pl_hide_ck_common00__FP11classPLAYERiUi(void*, int, int);

class classPLAYER;
unsigned int Pl_hide_ck(classPLAYER* pPl, unsigned int mode)
{
    unsigned int uVar1;

    uVar1 = retail_pl_hide_ck_common00__FP11classPLAYERiUi((void*)(pPl), (int)(0x800), (int)(mode));
    if (uVar1 == 0) {
        uVar1 = 0;
    }
    else {
        uVar1 = retail_pl_hide_ck_common01__FP11classPLAYER((void*)(pPl));
        uVar1 = ((int)uVar1 < 0) ? 0xffffffff : uVar1;
    }
    return uVar1;
}
