extern "C" void retail_light_init__15classMODEL_BASEFv(void*);

class classMODEL_BASE {
public:
    void swap_wb();
};

void classMODEL_BASE::swap_wb()
{
    unsigned int* self = (unsigned int*)this;
    unsigned char index = *(unsigned char*)0x4ea14a;

    *(unsigned int *)((char *)self + 0x15c) = ((unsigned int *)((char *)self + 0x188))[index];
    *(unsigned int *)((char *)self + 0x160) = ((unsigned int *)((char *)self + 0x190))[index];
    *(unsigned int *)((char *)self + 0x164) = ((unsigned int *)((char *)self + 0x198))[index];
    *(unsigned int *)((char *)self + 0x154) = ((unsigned int *)((char *)self + 0x178))[index];
    *(unsigned int *)((char *)self + 0x158) = ((unsigned int *)((char *)self + 0x180))[index];
    *(unsigned int *)((char *)self + 0x148) = ((unsigned int *)((char *)self + 0x168))[index];
    *(unsigned int *)((char *)self + 0x14c) = ((unsigned int *)((char *)self + 0x170))[index];
    *(unsigned int *)((char *)self + 0x150) = ((unsigned int *)((char *)self + 0x170))[index];
    if ((*(unsigned int*)0x4ea168 & 0x10000000) == 0) {
        retail_light_init__15classMODEL_BASEFv((void*)(self));
    }
    return;
}
