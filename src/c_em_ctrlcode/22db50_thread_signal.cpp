typedef struct thread_no thread_no;
class classEM_CTRLCODE {
public:
    void thread_signal(int thread_no);
};

void classEM_CTRLCODE::thread_signal(int thread_no)
{
    unsigned char* base = (unsigned char*)this + thread_no * 0xb4;
    unsigned char* p = base + 0x24;
    if (*(signed char *)(p + 4) == '\x02') {
        *(unsigned char *)(p + 4) = 3;
        *(unsigned char *)(p + 1) = 1;
        *(unsigned char *)(p + 2) = 0;
    }
    return;
}
