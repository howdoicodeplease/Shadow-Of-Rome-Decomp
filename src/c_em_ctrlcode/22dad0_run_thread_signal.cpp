class classEM_CTRLCODE {
public:
    void run_thread_signal();
};

void classEM_CTRLCODE::run_thread_signal()
{
    unsigned char* base;
    unsigned char* p;

    base = (unsigned char*)this;
    p = base + 0x24;
    if (*(signed char *)(p + 4) == 2) {
        *(unsigned char *)(p + 4) = 3;
        *(unsigned char *)(p + 1) = 1;
        *(unsigned char *)(p + 2) = 0;
    }
    base = (unsigned char*)this + *(short *)((char*)this + 0x5c8) * 0xb4;
    p = base + 0x24;
    if (*(signed char *)(p + 4) == 2) {
        *(unsigned char *)(p + 4) = 3;
        *(unsigned char *)(p + 1) = 1;
        *(unsigned char *)(p + 2) = 0;
    }
    return;
}
