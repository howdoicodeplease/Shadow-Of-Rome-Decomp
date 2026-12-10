class classADJ_OBJ {
public:
    void offset_set(float x, float y, float z, int no);
    signed char count;
    unsigned char pad[3];
    int* base;
};

void classADJ_OBJ::offset_set(float x, float y, float z, int no)
{
    int iVar1;

    iVar1 = *(int *)(((char*)this + 4)) + no * 0xa0;
    if ((*(int *)(((char*)this + 4)) != 0) && (no < *(signed char *)((char*)this))) {
        *(float *)(iVar1 + 0x60) = x;
        *(float *)(iVar1 + 0x64) = y;
        *(float *)(iVar1 + 0x68) = z;
    }
    return;
}
