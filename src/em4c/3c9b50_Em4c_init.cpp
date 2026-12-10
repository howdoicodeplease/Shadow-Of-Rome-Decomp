// Recovered from em4c.cpp: Em4c_init at 0x3c9b50, 240 bytes.
// Em4c init: installs callbacks 0x3c9a10/0x3c99e0/0x3c9990/0x3c94c0/0x3c94b0 and handlers 0x3c92d0/0x3c9310/0x3c91f0, a24=5, m710|=0x10, m714|=0x0c, copies m664 to m666, writes 300.0 into the m43c node and runs func_256490 last.

#ifndef RECOVERED_EM4C_INIT_CPP
#define RECOVERED_EM4C_INIT_CPP

class classEMNPC_CORE;
extern char S_3c9a10[], S_3c99e0[], S_3c9990[], S_3c94c0[], S_3c94b0[], S_3c92d0[], S_3c9310[], S_3c91f0[];
extern "C" void func_2565b0(void *);
extern "C" void func_24fac0(void *, void *);
extern "C" void func_24fa70(void *, void *);
extern "C" void func_24faa0(void *, void *);
extern "C" void func_24fa90(void *, void *);
extern "C" void func_2318a0(void *, void *);
extern "C" void func_256490(void *);
extern "C" void *func_173660(void *, int);

void Em4c_init(classEMNPC_CORE *pEm)
{
    unsigned char *p = (unsigned char *)pEm;
    func_2565b0(pEm);
    func_24fac0(pEm, (void *)S_3c9a10);
    func_24fa70(pEm, (void *)S_3c99e0);
    func_24faa0(pEm, (void *)S_3c9990);
    func_24fa90(pEm, (void *)S_3c94c0);
    func_2318a0((void *)*(unsigned int *)(p + 0xa00), (void *)S_3c94b0);
    *(unsigned int *)(p + 0x69c) = (unsigned int)S_3c92d0;
    *(unsigned int *)(p + 0x6c8) = (unsigned int)S_3c9310;
    *(unsigned int *)(p + 0x6ac) = (unsigned int)S_3c91f0;
    *(unsigned int *)(p + 0xa24) = 5;
    *(unsigned int *)(p + 0x710) |= 0x10;
    *(unsigned int *)(p + 0x714) |= 0x0c;
    {
        unsigned char *t = (unsigned char *)*(unsigned int *)(p + 0xa00);
        if (t != 0)
            *(short *)(t + 0x666) = *(short *)(t + 0x664);
    }
    {
        unsigned char *r = (unsigned char *)func_173660(p + 0x43c, 0);
        if (r != 0)
            *(float *)(r + 0x30) = 300.0f;
    }
    func_256490(pEm);
}

#endif
