#ifndef RECOVERED_C_RESOURCE_INIT_CPP
#define RECOVERED_C_RESOURCE_INIT_CPP

// Recovered from c_resource.cpp: classRESOURCE::init at 0x13c830, 44 bytes.
// Initialises the resource manager and then the area tables.

class classRESOURCE {
public:
    void init(unsigned char flag);
    void res_man_init(unsigned char flag);
    void area_init();
};

void classRESOURCE::init(unsigned char flag)
{
    res_man_init(flag);
    area_init();
}

#endif
