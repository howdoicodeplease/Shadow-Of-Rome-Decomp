class classEMNPC_CORE {
public:
    unsigned char pad0[0x294];
    unsigned short m294;
    unsigned short m296;
    unsigned char pad1[0x29c - 0x298];
    void* m29c;
    void* m2a0;
    void* m2a4;
    void* pushed_work_get();
};

void* classEMNPC_CORE::pushed_work_get()
{
    unsigned int f = m294 | m296;
    if (f & 1) return m29c;
    if (f & 4) return m2a4;
    if (f & 2) return m2a0;
    return 0;
}
