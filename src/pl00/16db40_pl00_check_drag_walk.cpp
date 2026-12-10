extern "C" int retail_Pl_attack_ck__FP11classPLAYERUi(void*, int);
extern "C" int retail_Pl_drag_walk_ck__FP11classPLAYER(void*);

class classPLAYER;
unsigned int pl00_check_drag_walk(classPLAYER* pPl)
{
    unsigned int uVar1;

    uVar1 = retail_Pl_attack_ck__FP11classPLAYERUi((void*)(pPl), (int)(8));
    if (uVar1 != 0) {
        return 1;
    }
    uVar1 = retail_Pl_drag_walk_ck__FP11classPLAYER((void*)(pPl));
    if (uVar1 == 0) {
        *(unsigned int *)(((char*)pPl + 0x14)) = *(unsigned char *)(((char*)pPl + 0x14)) + 0x900;
        return 1;
    }
    return 0;
}
