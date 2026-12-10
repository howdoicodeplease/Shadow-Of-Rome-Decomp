class classADJ_OBJ {
public:
    void size_ratio_set(float x, float y, float z, int no);
    signed char count;
    unsigned char pad[3];
    int* base;
};

void classADJ_OBJ::size_ratio_set(float x, float y, float z, int no)
{
    int iVar1;

    iVar1 = *(int *)(((char*)this + 4)) + no * 0xa0;
    if ((*(int *)(((char*)this + 4)) != 0) && (no < *(signed char *)((char*)this))) {
        *(float *)(iVar1 + 0x30) = x;
        *(float *)(iVar1 + 0x34) = y;
        *(float *)(iVar1 + 0x38) = z;
    }
    return;
}
