extern "C" void* retail_memset(void* p, int c, unsigned int n);

class classPAD {
public:
    void custom_init(int port);
};

void classPAD::custom_init(int port)
{
    unsigned char* p = (unsigned char*)this + port * 508 + 0x5f8;
    *(int *)(p + 0x100) = 0;
    retail_memset(p, 0, 128);
    retail_memset(p + 128, 0, 128);
}
