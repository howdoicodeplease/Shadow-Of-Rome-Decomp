#ifndef RECOVERED_C_LIGHT_AREA_INIT_CPP
#define RECOVERED_C_LIGHT_AREA_INIT_CPP

// Recovered from c_light.cpp: classLIGHT::area_init at 0x226ad0, 56 bytes.

extern "C" void* memset(void* dst, int value, unsigned int size);

class classLIGHT {
public:
    void area_init();
};

void classLIGHT::area_init()
{
    memset(this, 0, 0xc00);
    *(unsigned int*)((char*)this + 0xc00) = 0;
    *(unsigned int*)((char*)this + 0xc88) = 0;
    *(unsigned int*)((char*)this + 0xc84) = 0;
}

#endif
