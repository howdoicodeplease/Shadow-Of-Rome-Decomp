class classWORLD_ROUTE {
public:
    void all_area_resume();
};

void classWORLD_ROUTE::all_area_resume()
{
    int *piVar2;
    int iVar1;
    if ((*(int **)0x526f24 != (int *)0x0) && (iVar1 = 0, piVar2 = *(int **)0x526f24, 0 < *(int*)0x526f20)) {
        do {
            iVar1 = iVar1 + 1;
            *(unsigned char *)(*piVar2 + 6) = 0;
            piVar2 = piVar2 + 1;
        } while (iVar1 < *(int*)0x526f20);
    }
    return;
}
