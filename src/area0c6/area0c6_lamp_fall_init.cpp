#ifndef RECOVERED_AREA0C6_LAMP_FALL_INIT_CPP
#define RECOVERED_AREA0C6_LAMP_FALL_INIT_CPP

// Recovered from area0c6.cpp: area0c6_lamp_fall_init at 0x3e5000,
// 120 bytes.

int area0c6_lamp_fall_init()
{
    *(unsigned int*)0x55223c &= 0xfffbffff;
    *(unsigned int*)0x55223c &= 0xfff7ffff;
    *(unsigned int*)0x55223c &= 0xffefffff;
    *(unsigned int*)0x55223c &= 0xffdfffff;
    return 1;
}

#endif
