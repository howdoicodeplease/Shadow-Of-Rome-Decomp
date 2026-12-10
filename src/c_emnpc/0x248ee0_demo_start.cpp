class classEMNPC_CORE {
public:
    int demo_start();
};

int classEMNPC_CORE::demo_start()
{
    unsigned int* self = (unsigned int*)this;
    if (*(int *)(((char*)self + 0x6b0)) != 0) {
        if (*(char *)(((char*)self + 0x4c8)) == 0) {
            *(unsigned char *)(((char*)self + 0x15)) = 7;
            *(unsigned char *)(((char*)self + 0x16)) = 0;
            *(unsigned char *)(((char*)self + 0x17)) = 0;
            *(signed char *)(((char*)self + 0x4cd)) = -1;
            return 1;
        }
    }
    return 0;
}
