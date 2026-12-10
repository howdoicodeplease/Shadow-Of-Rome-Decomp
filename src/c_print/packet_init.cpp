#ifndef RECOVERED_C_PRINT_PACKET_INIT_CPP
#define RECOVERED_C_PRINT_PACKET_INIT_CPP

// Recovered from c_print.cpp: classPRINT::packet_init at 0x13d000, 52 bytes.

class classSYSTEM {
public:
    void* packet_malloc(unsigned int Size);
};

class classPRINT {
public:
    void packet_init();
};

extern unsigned char g_packet_heap[];

void classPRINT::packet_init()
{
    *(void**)((char*)this + 0x1004) =
        ((classSYSTEM*)g_packet_heap)->packet_malloc(0x30000);
}

#endif
