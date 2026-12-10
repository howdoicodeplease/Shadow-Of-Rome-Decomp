// Recovered from c_salvo_check.cpp: salvo_stack_check at 0x3b0c10, 16 bytes.

#ifndef RECOVERED_SALVO_STACK_CHECK_CPP
#define RECOVERED_SALVO_STACK_CHECK_CPP

class classSALVO_CHECK {
public:
    int salvo_stack_check();
};

int classSALVO_CHECK::salvo_stack_check()
{
    int z = 0; z += *reinterpret_cast<const short*>(reinterpret_cast<const char*>(this) + 0xc5c); return z != 0;
}

#endif
