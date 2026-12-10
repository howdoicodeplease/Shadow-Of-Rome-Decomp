class classVRAM {
public:
    int frame_create(unsigned char Frame, unsigned int Adr, unsigned short Size, unsigned short cf_no);
};

int classVRAM::frame_create(unsigned char Frame, unsigned int Adr, unsigned short Size, unsigned short cf_no)
{
    unsigned int* self = (unsigned int*)this;
    unsigned char cVar1;

    cVar1 = *(unsigned char *)self;
    while (cVar1 != '\0') {
        self = (unsigned int*)((void *)(((char*)self + 0x70)));
        cVar1 = *(unsigned char *)self;
    }
    *(unsigned char *)self = '\x01';
    *(unsigned char *)(((char*)self + 1)) = Frame;
    *(unsigned short *)(((char*)self + 2)) = Size;
    *(unsigned int *)(((char*)self + 8)) = Adr;
    *(unsigned int *)(((char*)self + 4)) = Adr;
    *(unsigned int *)(((char*)self + 0x14)) = (unsigned int)cf_no;
    *(unsigned int *)(((char*)self + 0x2c)) = 0;
    *(char **)(((char*)self + 0x30)) = (char*)((char *)(((char*)self + 0x18)));
    *(unsigned int *)(((char*)self + 0x34)) = 0;
    *(unsigned int *)(((char*)self + 0x10)) = 0;
    return 0;
}
