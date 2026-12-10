extern "C" int retail_Check_Round_Item_Num__Fv();

class classPLAYER;
unsigned int Pl_search_ck(classPLAYER* pPl)
{
    int bVar1;
    unsigned int uVar2;

    *(unsigned long *)(((char*)pPl + 0x20)) = *(unsigned long *)(((char*)pPl + 0x20)) | 0x8000000000000;
    if (((*(unsigned int *)(((char*)pPl + 0x7f4)) & 0x200000) != 0) &&
        (bVar1 = retail_Check_Round_Item_Num__Fv(), bVar1 != 0)) {
        uVar2 = 1;
    }
    else {
        uVar2 = 0;
    }
    return uVar2;
}
