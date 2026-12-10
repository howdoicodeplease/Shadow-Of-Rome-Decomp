extern "C" void call_88658(void*, int, unsigned long, unsigned int);

class classMODEL_BASE {
public:
    void set_parts_all_semi(unsigned long a, unsigned int b);
};

void classMODEL_BASE::set_parts_all_semi(unsigned long a, unsigned int b)
{
    int i = *(unsigned short *)((char*)this + 0x68) - 1;
    do {
        call_88658(this, i, a, b);
        i--;
    } while (i >= 0);
}
