class classHEAP {
public:
    void init(void* pMem_adr, unsigned int heap_size);
    int mSize;
};

void classHEAP::init(void* pMem_adr, unsigned int heap_size)
{
    int* h = (int*)this;
    h[0] = (int)heap_size;
    h[1] = (int)pMem_adr;
    *(int*)(h[1] + 0x0) = 0;
    *(int*)(h[1] + 0x4) = 0;
    *(int*)(h[1] + 0x8) = 0;
    *(int*)(h[1] + 0xc) = 0;
    *(int*)(h[1] + 0x18) = 0;
    *(int*)(h[1] + 0x10) = 2;
    *(unsigned int*)(h[1] + 0x14) = (heap_size - 0x20) >> 4;
    h[4] = h[1];
}
