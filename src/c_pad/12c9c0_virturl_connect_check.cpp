class classPAD {
public:
    int virturl_connect_check();
};

int classPAD::virturl_connect_check()
{
    unsigned int* self = (unsigned int*)this;
    unsigned int uVar1 = 0;
    int iVar2 = 0;
    do {
        unsigned char* base = (unsigned char*)self + 0x500;
        if ((*(unsigned char *)(((char*)self + 0x500)) != 0) && (*(unsigned char *)(base + 3) == 4)) {
            uVar1 = uVar1 | 1 << (int)*(signed char *)(base + 7);
        }
        iVar2 = iVar2 + 1;
        self = (unsigned int*)((void *)(((char*)self + 0x1fc)));
    } while (iVar2 < 5);
    return uVar1;
}
