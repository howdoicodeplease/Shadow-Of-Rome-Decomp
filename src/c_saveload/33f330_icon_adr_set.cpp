class classSAVELOAD {
public:
    void icon_adr_set(unsigned char* ptr, int size);
};

void classSAVELOAD::icon_adr_set(unsigned char* ptr, int size)
{
    unsigned int* self = (unsigned int*)this;

    ((int *)((char *)self + 0x30))[((unsigned char *)self)[0x4a]] = (int)ptr;
    ((int *)((char *)self + 0x3c))[((unsigned char *)self)[0x4a]] = size;
    ((unsigned char *)self)[0x4a] = ((unsigned char *)self)[0x4a] + 1;
    return;
}
