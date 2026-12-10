class classMOTION_SPLINE {
public:
    unsigned int seq_off(unsigned int attr, unsigned int work_attr);
};

unsigned int classMOTION_SPLINE::seq_off(unsigned int attr, unsigned int work_attr)
{
    char cVar1;
    unsigned int uVar2;
    int iVar3;

    unsigned int idx = work_attr & 3;
    cVar1 = *(char *)(idx + (unsigned int)this + 0x1f8);
    if (cVar1 < '\0') {
        iVar3 = 0;
    }
    else {
        iVar3 = *(int *)(((char*)this + 0x1d0)) + cVar1 * 0x330;
    }
    if (iVar3 != 0) {
        *(unsigned int *)(iVar3 + 0x30c) = *(unsigned int *)(iVar3 + 0x30c) & ~attr;
        uVar2 = *(unsigned int *)(iVar3 + 0x30c);
    }
    else {
        uVar2 = 0;
    }
    return uVar2;
}
